"""Tkinter GUI.

Replaces the MFC property-sheet GUI (``ptySheet`` / ``Page_1b`` /
``Page_2`` / progress dialog / plot view) of the original program.

Features
--------
* pick an input file in the original ``testdata.txt`` format,
* choose the algorithm (Gillespie direct method or Gibson-Bruck next
  reaction method), number of Monte-Carlo cycles and random seed,
* run the simulation in a background thread with a progress bar,
* plot the trajectories (mean +/- sigma when averaging multiple
  cycles) in an embedded matplotlib canvas,
* save results and cycle-averaged results to tab-separated files.

Only the standard library is required.  matplotlib, when installed,
is used for the plot tab; otherwise a built-in Tk canvas plotter is
used, so no extra packages need to be installed.
"""

from __future__ import annotations

import os
import queue
import threading
import time
import tkinter as tk
from tkinter import filedialog, messagebox, ttk

from .average import average_runs, load_runs, write_average
from .parser import InputError, parse_input_file
from .ssa import run_simulation, write_output

try:  # plotting is optional
    import matplotlib
    matplotlib.use("TkAgg")
    from matplotlib.backends.backend_tkagg import (FigureCanvasTkAgg,
                                                   NavigationToolbar2Tk)
    from matplotlib.figure import Figure
    HAVE_MPL = True
except Exception:  # pragma: no cover
    HAVE_MPL = False

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# color cycle for the fallback Tk plotter
PALETTE = ["#1f77b4", "#d62728", "#2ca02c", "#9467bd", "#ff7f0e",
           "#17becf", "#8c564b", "#e377c2", "#7f7f7f", "#bcbd22"]

# monospace font for log/reaction text (per platform)
import sys
MONO_FONT = "Consolas" if sys.platform.startswith("win") else "Menlo"


class TkPlot:
    """Minimal pure-Tkinter line plotter (fallback when matplotlib is
    not installed).  Shows every species against time on a canvas."""

    def __init__(self, parent: tk.Widget) -> None:
        self.canvas = tk.Canvas(parent, bg="white", highlightthickness=0)
        self.canvas.pack(fill="both", expand=True)
        self.series: list = []
        self.canvas.bind("<Configure>", lambda e: self.redraw())

    def draw(self, series, xlabel: str = "time") -> None:
        """series: list of (name, [x...], [y...]) or
        (name, [x...], [y...], [sigma...]) with error bars"""
        self.series = list(series)
        self.xlabel = xlabel
        self.redraw()

    def redraw(self) -> None:
        c = self.canvas
        c.delete("all")
        w = max(c.winfo_width(), 50)
        h = max(c.winfo_height(), 50)
        if not self.series:
            c.create_text(w // 2, h // 2, text="Run a simulation to plot",
                          font=("TkDefaultFont", 12))
            return
        xs = [x for s in self.series for x in s[1]]
        ys = [y for s in self.series for y in s[2]]
        # include the error bars in the y range
        for s in self.series:
            if len(s) > 3 and s[3]:
                ys += [y + sg for y, sg in zip(s[2], s[3])]
                ys += [y - sg for y, sg in zip(s[2], s[3])]
        if not xs:
            return
        x0, x1 = min(xs), max(xs) or 1.0
        y0, y1 = min(ys), max(ys)
        if y1 == y0:
            y1 = y0 + 1.0
        pad = 10
        # tick labels
        for i in range(6):
            frac = i / 5
            xv = x0 + frac * (x1 - x0)
            c.create_line(pad + frac * (w - pad - 60), h - 30,
                          pad + frac * (w - pad - 60), 10,
                          fill="#dddddd")
            c.create_text(pad + frac * (w - pad - 60), h - 16,
                          text=f"{xv:.4g}".rstrip("0").rstrip(".") if xv
                          else "0", font=("TkSmallFont", 8))
            yv = y1 - frac * (y1 - y0)
            c.create_line(pad, 10 + frac * (h - 40), w - 60,
                          10 + frac * (h - 40), fill="#dddddd")
            c.create_text(w - 48, 10 + frac * (h - 40), anchor="w",
                          text=f"{yv:.4g}".rstrip("0").rstrip("."),
                          font=("TkSmallFont", 8))

        def px(x):
            return pad + (x - x0) / (x1 - x0) * (w - pad - 60)

        def py(y):
            return (h - 30) - (y - y0) / (y1 - y0) * (h - 40)

        for k, s in enumerate(self.series):
            name, xsv, ysv = s[0], s[1], s[2]
            sig = s[3] if len(s) > 3 else None
            color = PALETTE[k % len(PALETTE)]
            pts = []
            for x, y in zip(xsv, ysv):
                pts += [px(x), py(y)]
            if len(pts) >= 4:
                c.create_line(*pts, fill=color, width=1.6, smooth=False)
            # error bars (mean +/- sigma)
            if sig:
                for x, y, sg in zip(xsv, ysv, sig):
                    if sg <= 0:
                        continue
                    xe, yt, yb = px(x), py(y + sg), py(y - sg)
                    c.create_line(xe, yt, xe, yb, fill=color, width=1)
                    c.create_line(xe - 3, yt, xe + 3, yt, fill=color,
                                  width=1)
                    c.create_line(xe - 3, yb, xe + 3, yb, fill=color,
                                  width=1)
        # legend
        lx, ly = w - 150, 16
        c.create_rectangle(lx - 4, ly - 4, w - 20,
                           ly + 14 * len(self.series) + 4,
                           fill="white", outline="#cccccc")
        for k, s in enumerate(self.series):
            c.create_line(lx, ly + 14 * k + 6, lx + 18, ly + 14 * k + 6,
                          fill=PALETTE[k % len(PALETTE)], width=2)
            c.create_text(lx + 24, ly + 14 * k + 6, anchor="w",
                          text=s[0], font=("TkSmallFont", 9))
        c.create_text((w - 60) // 2, h - 4, text=self.xlabel,
                      font=("TkSmallFont", 9))


class GillespieGUI:
    def __init__(self, root: tk.Tk) -> None:
        self.root = root
        self.root.title("Gillespie / Next Reaction Simulator")
        self.root.geometry("1000x680")
        self.root.minsize(780, 540)

        self.queue: "queue.Queue[tuple]" = queue.Queue()
        self.worker: threading.Thread | None = None
        self.cancel = False
        self.results = None          # (header, rows) of last run

        self._build_menu()
        self._build_controls()
        self._build_notebook()
        self._set_status("Ready.")
        self.root.after(100, self._poll_queue)

    # ------------------------------------------------------------------
    def _build_menu(self) -> None:
        menu = tk.Menu(self.root)
        m_file = tk.Menu(menu, tearoff=0)
        m_file.add_command(label="Run", command=self.on_run)
        m_file.add_separator()
        m_file.add_command(label="Exit", command=self.root.destroy)
        menu.add_cascade(label="File", menu=m_file)
        self.root.config(menu=menu)

    def _build_controls(self) -> None:
        frm = ttk.Frame(self.root, padding=8)
        frm.pack(fill="x")

        # input / output files ------------------------------------------
        ttk.Label(frm, text="Input file:").grid(row=0, column=0,
                                                sticky="w")
        self.in_var = tk.StringVar(
            value=os.path.join(HERE, "testdata.txt"))
        ttk.Entry(frm, textvariable=self.in_var, width=52).grid(
            row=0, column=1, sticky="we")
        ttk.Button(frm, text="Browse...",
                   command=self.pick_input).grid(row=0, column=2, padx=4)

        ttk.Label(frm, text="Output file:").grid(row=1, column=0,
                                                 sticky="w")
        self.out_var = tk.StringVar(
            value=os.path.join(HERE, "results.txt"))
        ttk.Entry(frm, textvariable=self.out_var, width=52).grid(
            row=1, column=1, sticky="we")
        ttk.Button(frm, text="Browse...",
                   command=self.pick_output).grid(row=1, column=2, padx=4)

        frm.columnconfigure(1, weight=1)

        # row 1 of options: algorithm + Run button (always visible) ------
        opts1 = ttk.Frame(frm)
        opts1.grid(row=2, column=0, columnspan=3, pady=(8, 0), sticky="we")

        ttk.Label(opts1, text="Algorithm:").pack(side="left", padx=(0, 4))
        self.method_var = tk.StringVar(value="direct")
        ttk.Radiobutton(opts1, text="Gillespie (direct)",
                        variable=self.method_var, value="direct")\
            .pack(side="left")
        ttk.Radiobutton(opts1, text="Next reaction (Gibson-Bruck)",
                        variable=self.method_var, value="nrm")\
            .pack(side="left", padx=(4, 0))

        self.run_btn = ttk.Button(opts1, text="  Run  ",
                                  command=self.on_run)
        self.run_btn.pack(side="right")

        # row 2 of options: cycles, seed, output step --------------------
        opts2 = ttk.Frame(frm)
        opts2.grid(row=3, column=0, columnspan=3, pady=(6, 0), sticky="we")

        ttk.Label(opts2, text="Cycles:").pack(side="left")
        self.cycles_var = tk.IntVar(value=10)
        ttk.Spinbox(opts2, from_=1, to=100000, width=7,
                    textvariable=self.cycles_var).pack(side="left",
                                                       padx=(4, 12))

        ttk.Label(opts2, text="Seed:").pack(side="left")
        self.seed_var = tk.IntVar(value=0)
        ttk.Entry(opts2, width=8, textvariable=self.seed_var)\
            .pack(side="left", padx=(4, 12))

        ttk.Label(opts2, text="Output step:").pack(side="left")
        self.step_var = tk.StringVar(value="")
        ttk.Entry(opts2, width=8, textvariable=self.step_var)\
            .pack(side="left", padx=(4, 0))

        self.progress = ttk.Progressbar(frm, mode="determinate")
        self.progress.grid(row=4, column=0, columnspan=3, sticky="we",
                           pady=(8, 0))
        self.status_var = tk.StringVar()
        ttk.Label(frm, textvariable=self.status_var, anchor="w")\
            .grid(row=5, column=0, columnspan=3, sticky="we", pady=(4, 0))

    def _build_notebook(self) -> None:
        self.nb = ttk.Notebook(self.root)
        self.nb.pack(fill="both", expand=True, padx=8, pady=8)

        # plot tab --------------------------------------------------------
        self.plot_frame = ttk.Frame(self.nb)
        self.nb.add(self.plot_frame, text="Plot")
        if HAVE_MPL:
            self.figure = Figure(figsize=(6, 4), dpi=100)
            self.canvas = FigureCanvasTkAgg(self.figure, self.plot_frame)
            NavigationToolbar2Tk(self.canvas, self.plot_frame)
            self.canvas.get_tk_widget().pack(fill="both", expand=True)
        else:
            self.tkplot = TkPlot(self.plot_frame)

        # species tab -----------------------------------------------------
        self.species_frame = ttk.Frame(self.nb)
        self.nb.add(self.species_frame, text="Species")
        self._build_species_tab(self.species_frame)
        # log tab ---------------------------------------------------------
        self.log_frame = ttk.Frame(self.nb)
        self.nb.add(self.log_frame, text="Log")
        self.log = tk.Text(self.log_frame, height=10, wrap="none",
                           state="disabled", font=(MONO_FONT, 11))
        ysb = ttk.Scrollbar(self.log_frame, command=self.log.yview)
        self.log.configure(yscrollcommand=ysb.set)
        self.log.pack(side="left", fill="both", expand=True)
        ysb.pack(side="right", fill="y")

    # ------------------------------------------------------------------
    def _build_species_tab(self, parent: ttk.Frame) -> None:
        """Editable species table (add / update / remove species)."""
        top = ttk.Frame(parent, padding=8)
        top.pack(fill="x")
        ttk.Label(top, text="Species and initial counts (edits are applied when you Run; removing a species also removes the reactions that use it).").pack(anchor="w")

        mid = ttk.Frame(parent, padding=8)
        mid.pack(fill="both", expand=True)

        self.species_tree = ttk.Treeview(mid, columns=("name", "count"),
                                        show="headings", height=8)
        self.species_tree.heading("name", text="Name")
        self.species_tree.heading("count", text="Initial count")
        self.species_tree.column("name", width=120, anchor="w")
        self.species_tree.column("count", width=120, anchor="e")
        ysb = ttk.Scrollbar(mid, command=self.species_tree.yview)
        self.species_tree.configure(yscrollcommand=ysb.set)
        self.species_tree.pack(side="left", fill="both", expand=True)
        ysb.pack(side="right", fill="y")

        row = ttk.Frame(parent, padding=8)
        row.pack(fill="x")
        ttk.Label(row, text="Name:").pack(side="left")
        self.sp_name_var = tk.StringVar()
        ttk.Entry(row, width=12, textvariable=self.sp_name_var).pack(
            side="left", padx=(2, 8))
        ttk.Label(row, text="Count:").pack(side="left")
        self.sp_count_var = tk.StringVar()
        ttk.Entry(row, width=12, textvariable=self.sp_count_var).pack(
            side="left", padx=(2, 8))

        # buttons on their own row so they never get clipped
        btns = ttk.Frame(parent, padding=8)
        btns.pack(fill="x")
        ttk.Button(btns, text="Add / Update",
                   command=self._add_species_gui).pack(side="left")
        ttk.Button(btns, text="Remove selected",
                   command=self._del_species_gui).pack(side="left",
                                                      padx=(6, 0))
        ttk.Button(btns, text="Reload from file",
                   command=self._reload_species_from_file).pack(
            side="right")

    def _add_species_gui(self) -> None:
        name = self.sp_name_var.get().strip()
        count = self.sp_count_var.get().strip()
        if not name or not count:
            messagebox.showerror("Error", "Enter a name and a count.")
            return
        try:
            float(count)
        except ValueError:
            messagebox.showerror("Error", f"Count must be a number, "
                                          f"got {count!r}")
            return
        for item in self.species_tree.get_children():
            if self.species_tree.item(item, "values")[0] == name:
                self.species_tree.item(item, values=(name, count))
                return
        self.species_tree.insert("", "end", values=(name, count))

    def _del_species_gui(self) -> None:
        sel = self.species_tree.selection()
        if not sel:
            messagebox.showinfo("Remove species",
                                "Select one or more species first.")
            return
        for item in sel:
            self.species_tree.delete(item)

    def _populate_species(self, net) -> None:
        self.species_tree.delete(*self.species_tree.get_children())
        for name, count in zip(net.species, net.counts):
            self.species_tree.insert("", "end", values=(name, count))

    def _reload_species_from_file(self) -> None:
        inp = self.in_var.get().strip()
        if not os.path.isfile(inp):
            messagebox.showerror("Error", f"Input file not found:\n{inp}")
            return
        try:
            net = parse_input_file(inp)
        except (InputError, OSError, ValueError) as exc:
            messagebox.showerror("Input error", str(exc))
            return
        self._populate_species(net)

    def _apply_species_edits(self, net):
        """Apply the species table to the parsed network on Run."""
        children = self.species_tree.get_children()
        if not children:
            return net
        names, counts = [], []
        for item in children:
            v = self.species_tree.item(item, "values")
            names.append(str(v[0]).strip())
            counts.append(float(v[1]))
        if len(set(names)) != len(names):
            raise ValueError("species names must be unique")
        import dataclasses
        old_names = list(net.species)
        removed = set(old_names) - set(names)
        name_to_new = {n: i for i, n in enumerate(names)}
        new_reactions = []
        for r in net.reactions:
            refs = {old_names[sp] for sp, _ in (r.left + r.right)}
            if refs & removed:
                continue
            if any(old_names[sp] not in name_to_new
                   for sp, _ in (r.left + r.right)):
                continue
            new_left = [(name_to_new[old_names[sp]], c)
                        for sp, c in r.left]
            new_right = [(name_to_new[old_names[sp]], c)
                         for sp, c in r.right]
            nr = dataclasses.replace(r, index=len(new_reactions),
                                    left=new_left, right=new_right)
            new_reactions.append(nr)
        net.species = names
        net.counts = counts
        net.reactions = new_reactions
        return net

    def _set_status(self, text: str) -> None:
        self.status_var.set(text)

    def _log(self, text: str) -> None:
        self.log.configure(state="normal")
        self.log.insert("end", text + "\n")
        self.log.see("end")
        self.log.configure(state="disabled")

    def pick_input(self) -> None:
        path = filedialog.askopenfilename(
            title="Choose input file",
            initialdir=HERE,
            filetypes=[("Input files", "*.txt"), ("All files", "*.*")])
        if path:
            self.in_var.set(path)
            self.out_var.set(os.path.splitext(path)[0] + "_results.txt")
            # prefill the output step from the file (leave editable)
            try:
                self.step_var.set(f"{parse_input_file(path).t_step:g}")
            except Exception:
                self.step_var.set("")
            # populate species editor from the file
            try:
                self._populate_species(parse_input_file(path))
            except Exception:
                pass

    def pick_output(self) -> None:
        path = filedialog.asksaveasfilename(
            title="Choose output file", initialdir=HERE,
            defaultextension=".txt",
            filetypes=[("Text files", "*.txt"), ("All files", "*.*")])
        if path:
            self.out_var.set(path)

    # ------------------------------------------------------------------
    def on_run(self) -> None:
        if self.worker is not None and self.worker.is_alive():
            self.cancel = True
            self._set_status("Cancelling...")
            return
        inp, out = self.in_var.get().strip(), self.out_var.get().strip()
        if not os.path.isfile(inp):
            messagebox.showerror("Error", f"Input file not found:\n{inp}")
            return
        try:
            net = parse_input_file(inp)
        except (InputError, OSError, ValueError) as exc:
            messagebox.showerror("Input error", str(exc))
            return
        # apply any species-table edits (add/remove/rename/count)
        try:
            net = self._apply_species_edits(net)
        except (ValueError, KeyError) as exc:
            messagebox.showerror("Species error", str(exc))
            return
        cycles, seed = self.cycles_var.get(), self.seed_var.get()
        method = self.method_var.get()
        step_txt = self.step_var.get().strip()
        try:
            step = float(step_txt) if step_txt else None
        except ValueError:
            messagebox.showerror("Error", f"Invalid output step: {step_txt!r}")
            return
        if step is not None and step > net.t_max / 20:
            if not messagebox.askyesno(
                    "Coarse output step",
                    f"The output step ({step:g}) is large compared to "
                    f"t_max ({net.t_max:g}); only about "
                    f"{max(2, int(net.t_max / step) + 1)} points will be "
                    f"recorded and the plot will not resolve the decay.\n\n"
                    f"Use a smaller step (e.g. {net.t_max / 200:g})?\n\n"
                    f"Yes = use {net.t_max / 200:g}, No = keep {step:g}"):
                step = net.t_max / 200.0
        self.cancel = False
        self.results = None
        self.progress.configure(value=0, maximum=100)
        self._set_status(f"Running {cycles} cycle(s) with the "
                         f"{method} method ...")
        self._log(f"--- {os.path.basename(inp)} | method={method} "
                  f"cycles={cycles} seed={seed} step={step if step is not None else '(from file)'}")
        self.worker = threading.Thread(
            target=self._work,
            args=(net, cycles, method, seed, out, step),
            daemon=True)
        self.worker.start()

    def _work(self, net, cycles, method, seed, out, step) -> None:
        def progress(frac: float) -> bool:
            if self.cancel:
                return False
            self.queue.put(("progress", frac))
            return True

        try:
            started = time.time()
            header, rows = run_simulation(net, cycles=cycles,
                                          method=method, seed=seed,
                                          step=step, progress=progress)
            write_output(out, header, rows)
            # averaged results (mean +/- sigma over cycles), written
            # automatically for multi-cycle runs
            avg_path = None
            if cycles > 1:
                try:
                    avg, ncols = average_runs(self._split_runs(rows))
                    avg_path = os.path.splitext(out)[0] + "_avg.txt"
                    write_average(avg_path, header, avg, net.n_species)
                except ValueError as exc:
                    self.queue.put(("log", f"averaging failed: {exc}"))
            self.queue.put(("done", (header, rows, out, avg_path,
                                     time.time() - started, net)))
        except Exception as exc:  # report any failure in the GUI
            self.queue.put(("error", str(exc)))

    # ------------------------------------------------------------------
    def _poll_queue(self) -> None:
        try:
            while True:
                kind, payload = self.queue.get_nowait()
                if kind == "progress":
                    self.progress.configure(value=payload * 100)
                elif kind == "done":
                    self._on_done(*payload)
                elif kind == "log":
                    self._log(payload)
                elif kind == "error":
                    self._set_status("Failed.")
                    messagebox.showerror("Error", payload)
        except queue.Empty:
            pass
        self.root.after(100, self._poll_queue)

    def _on_done(self, header, rows, out, avg_path, seconds, net) -> None:
        self.results = (header, rows)
        self.progress.configure(value=100)
        msg = (f"Finished in {seconds:.2f}s - {len(rows)} rows written "
               f"to {out}")
        if avg_path:
            msg += f"; averaged (mean +/- sigma) written to {avg_path}"
        self._set_status(msg)
        self._log(msg)
        self._plot(header, rows, net.n_species)

    # ------------------------------------------------------------------
    @staticmethod
    def _split_runs(rows):
        """Split flat result rows into per-cycle runs (time restarts)."""
        runs, cur, last = [], [], None
        for row in rows:
            vals = [float(v) for v in row]
            if last is not None and vals[0] < last:
                runs.append(cur)
                cur = []
            cur.append(vals)
            last = vals[0]
        if cur:
            runs.append(cur)
        return runs

    def _plot(self, header, rows, n_species) -> None:
        runs = self._split_runs(rows)
        names = header.split() if isinstance(header, str) else header
        species = names[2:2 + n_species] if len(names) >= 2 + n_species \
            else [f"X{k + 1}" for k in range(n_species)]
        if HAVE_MPL:
            self._plot_mpl(runs, species)
        else:
            self._plot_tk(runs, species)
        self.nb.select(self.plot_frame)

    def _plot_mpl(self, runs, species) -> None:
        self.figure.clear()
        ax = self.figure.add_subplot(111)
        if len(runs) > 1:
            try:
                avg, ncols = average_runs(runs)
                t = [r[0] for r in avg]
                n_species = len(species)
                # thin the error-bar whiskers so dense grids stay readable
                every = max(1, len(t) // 30)
                for k in range(n_species):
                    mean = [r[2 + 2 * k] for r in avg]
                    sig = [r[3 + 2 * k] for r in avg]
                    ax.errorbar(t, mean, yerr=sig, fmt='-', capsize=2,
                                elinewidth=0.8, errorevery=every,
                                label=species[k])
                self._set_status(self.status_var.get() +
                                 " (plot: mean +/- sigma error bars)")
            except ValueError:
                for run in runs:
                    self._plot_run(ax, run, species)
        else:
            self._plot_run(ax, runs[0], species)
        ax.set_xlabel("time")
        ax.set_ylabel("molecule count")
        ax.legend(loc="best", fontsize=8)
        ax.grid(alpha=0.3)
        self.figure.tight_layout()
        self.canvas.draw()

    def _plot_tk(self, runs, species) -> None:
        """Fallback plotter that needs no matplotlib."""
        n_species = len(species)
        if len(runs) > 1:
            try:
                avg, ncols = average_runs(runs)
                t = [r[0] for r in avg]
                series = []
                for k in range(n_species):
                    mean = [r[2 + 2 * k] for r in avg]
                    sig = [r[3 + 2 * k] for r in avg]
                    series.append((species[k], t, mean, sig))
                self.tkplot.draw(series)
            except ValueError:
                self._plot_tk_runs(runs, species)
        else:
            self._plot_tk_runs(runs, species)

    def _plot_tk_runs(self, runs, species) -> None:
        series = []
        n = min(len(species), 10)  # keep the legend readable
        for run in runs:
            t = [r[0] for r in run]
            for k in range(n):
                series.append((species[k], t, [r[2 + k] for r in run]))
        self.tkplot.draw(series)

    @staticmethod
    def _plot_run(ax, run, species) -> None:
        t = [r[0] for r in run]
        for k in range(len(species)):
            ax.plot(t, [r[2 + k] for r in run], label=species[k]
                    if len(species) <= 6 else None, lw=1)

    # ------------------------------------------------------------------
    def save_averages(self) -> None:
        """Menu helper: average the last results file and save it."""
        if self.results is None:
            messagebox.showinfo("Nothing to average", "Run a simulation "
                                "with more than one cycle first.")
            return
        header, rows = self.results
        out = os.path.splitext(self.out_var.get().strip())[0] + "_avg.txt"
        runs = self._split_runs(rows)
        try:
            avg, ncols = average_runs(runs)
            write_average(out, header, avg, ncols - 2)
        except (OSError, ValueError) as exc:
            messagebox.showerror("Error", str(exc))
            return
        self._log(f"wrote averaged results to {out}")
        messagebox.showinfo("Saved", f"Averaged results written to:\n{out}")


def run_gui() -> int:
    root = tk.Tk()
    app = GillespieGUI(root)
    menu = root.nametowidget(root.cget("menu"))
    m_file = menu.winfo_children()[0]
    m_file.add_command(label="Save averaged results...",
                       command=app.save_averages)
    root.mainloop()
    return 0


if __name__ == "__main__":  # pragma: no cover
    run_gui()
