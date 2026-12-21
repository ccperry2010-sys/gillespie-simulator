"""Reaction Builder GUI.

A second, standalone front end that lets the user type in *any*
reaction sequence (species, initial counts, rate constants and
reaction strings such as ``A -> B`` or ``2A + B -> C``) without
editing an input file by hand.

The builder generates an input file in the original ``testdata.txt``
format (so the setup stays reproducible and remains compatible with
the CLI), validates it with the same parser, then runs the
Gillespie direct method or Gibson-Bruck next reaction method,
writes raw + averaged (mean +/- sigma) results and plots the
averaged curves with error bars.

Run with:  python3 build_reactions.py
(see gillespie_builder.spec for the standalone executable)
"""

from __future__ import annotations

import os
import queue
import threading
import time
import tkinter as tk
from tkinter import filedialog, messagebox, ttk

from .average import average_runs, write_average
from .gui import HAVE_MPL, TkPlot, GillespieGUI, MONO_FONT
from .parser import InputError, parse_input
from .ssa import run_simulation, write_output

if HAVE_MPL:
    import matplotlib
    matplotlib.use("TkAgg")
    from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
    from matplotlib.figure import Figure

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

DEFAULT_SPECIES = [("A", "100"), ("B", "0"), ("C", "0"), ("D", "0")]
DEFAULT_REACTIONS = "A -> B\nB -> C\nC -> D\n"
DEFAULT_RATES = "1, 2, 3"


class BuilderGUI:
    """Build a reaction network interactively and simulate it."""

    def __init__(self, root: tk.Tk) -> None:
        self.root = root
        self.root.title("Reaction Builder - Gillespie / Next Reaction")
        self.root.geometry("1060x720")
        self.root.minsize(860, 560)

        self.queue: "queue.Queue[tuple]" = queue.Queue()
        self.worker: threading.Thread | None = None
        self.cancel = False

        self._build_menu()
        self._build_controls()
        self._build_notebook()
        self._set_status("Ready - describe your species and reactions, "
                         "then click 'Write input & Run'.")
        self.root.after(100, self._poll_queue)

    # ------------------------------------------------------------------
    def _build_menu(self) -> None:
        menu = tk.Menu(self.root)
        m_file = tk.Menu(menu, tearoff=0)
        m_file.add_command(label="Write input & Run", command=self.on_run)
        m_file.add_separator()
        m_file.add_command(label="Exit", command=self.root.destroy)
        menu.add_cascade(label="File", menu=m_file)
        self.root.config(menu=menu)

    # ------------------------------------------------------------------
    def _build_controls(self) -> None:
        frm = ttk.Frame(self.root, padding=8)
        frm.pack(fill="x")
        frm.columnconfigure(0, weight=1)
        frm.columnconfigure(1, weight=1)

        # ---- left column: species -----------------------------------
        left = ttk.LabelFrame(frm, text=" Species (name, initial count) ",
                              padding=6)
        left.grid(row=0, column=0, sticky="nsew", padx=(0, 6))

        self.tree = ttk.Treeview(left, columns=("name", "count"),
                                 show="headings", height=6)
        self.tree.heading("name", text="Name")
        self.tree.heading("count", text="Initial count")
        self.tree.column("name", width=90, anchor="w")
        self.tree.column("count", width=110, anchor="e")
        self.tree.pack(fill="x")
        for name, count in DEFAULT_SPECIES:
            self.tree.insert("", "end", values=(name, count))

        row = ttk.Frame(left)
        row.pack(fill="x", pady=(6, 0))
        ttk.Label(row, text="Name:").pack(side="left")
        self.name_var = tk.StringVar()
        ttk.Entry(row, width=10, textvariable=self.name_var)\
            .pack(side="left", padx=(2, 8))
        ttk.Label(row, text="Count:").pack(side="left")
        self.count_var = tk.StringVar()
        ttk.Entry(row, width=12, textvariable=self.count_var)\
            .pack(side="left", padx=(2, 8))

        # buttons on their own row so they never get clipped
        btns = ttk.Frame(left)
        btns.pack(fill="x", pady=(4, 0))
        ttk.Button(btns, text="Add / Update",
                   command=self._add_species).pack(side="left")
        ttk.Button(btns, text="Remove selected",
                   command=self._del_species).pack(side="left", padx=(6, 0))

        # ---- right column: reactions ---------------------------------
        right = ttk.LabelFrame(frm, text=" Reactions (one per line) ",
                               padding=6)
        right.grid(row=0, column=1, sticky="nsew")

        self.rxn_text = tk.Text(right, height=6, wrap="none",
                                font=(MONO_FONT, 12))
        self.rxn_text.pack(fill="x")
        self.rxn_text.insert("1.0", DEFAULT_REACTIONS)
        self.rxn_text.bind("<KeyRelease>", lambda e: self._update_nrxn())

        rrow = ttk.Frame(right)
        rrow.pack(fill="x", pady=(6, 0))
        ttk.Label(rrow, text="Rate constants:").pack(side="left")
        self.rates_var = tk.StringVar(value=DEFAULT_RATES)
        ttk.Entry(rrow, textvariable=self.rates_var).pack(
            side="left", fill="x", expand=True, padx=(4, 8))
        self.nrxn_var = tk.StringVar(value="")
        ttk.Label(rrow, textvariable=self.nrxn_var).pack(side="left")
        self._update_nrxn()

        # ---- row 2: parameters ---------------------------------------
        pfrm = ttk.LabelFrame(frm, text=" Simulation parameters ",
                              padding=6)
        pfrm.grid(row=1, column=0, columnspan=2, sticky="we", pady=(8, 0))

        ttk.Label(pfrm, text="t_max:").grid(row=0, column=0, sticky="w")
        self.tmax_var = tk.StringVar(value="10")
        ttk.Entry(pfrm, width=9, textvariable=self.tmax_var)\
            .grid(row=0, column=1, padx=(2, 10))

        ttk.Label(pfrm, text="Output step:").grid(row=0, column=2,
                                                  sticky="w")
        self.step_var = tk.StringVar(value="0.05")
        ttk.Entry(pfrm, width=9, textvariable=self.step_var)\
            .grid(row=0, column=3, padx=(2, 10))

        ttk.Label(pfrm, text="Cycles:").grid(row=0, column=4, sticky="w")
        self.cycles_var = tk.IntVar(value=10)
        ttk.Spinbox(pfrm, from_=1, to=100000, width=7,
                    textvariable=self.cycles_var)\
            .grid(row=0, column=5, padx=(2, 10))

        ttk.Label(pfrm, text="Seed:").grid(row=0, column=6, sticky="w")
        self.seed_var = tk.IntVar(value=0)
        ttk.Entry(pfrm, width=8, textvariable=self.seed_var)\
            .grid(row=0, column=7, padx=(2, 10))

        self.method_var = tk.StringVar(value="direct")
        ttk.Radiobutton(pfrm, text="Gillespie (direct)",
                        variable=self.method_var, value="direct")\
            .grid(row=1, column=0, columnspan=2, sticky="w", pady=(6, 0))
        ttk.Radiobutton(pfrm, text="Next reaction (Gibson-Bruck)",
                        variable=self.method_var, value="nrm")\
            .grid(row=1, column=2, columnspan=2, sticky="w", pady=(6, 0))

        self.run_btn = ttk.Button(pfrm, text="  Write input & Run  ",
                                  command=self.on_run)
        self.run_btn.grid(row=1, column=4, columnspan=3, sticky="e",
                          pady=(6, 0))

        # ---- row 3: files ---------------------------------------------
        ffrm = ttk.Frame(frm)
        ffrm.grid(row=2, column=0, columnspan=2, sticky="we", pady=(8, 0))
        ffrm.columnconfigure(1, weight=1)

        ttk.Label(ffrm, text="Input file:").grid(row=0, column=0,
                                                 sticky="w")
        self.in_var = tk.StringVar(
            value=os.path.join(HERE, "my_reactions.txt"))
        ttk.Entry(ffrm, textvariable=self.in_var).grid(row=0, column=1,
                                                       sticky="we",
                                                       padx=4)
        ttk.Button(ffrm, text="Browse...",
                   command=self.pick_input).grid(row=0, column=2, padx=4)

        ttk.Label(ffrm, text="Results file:").grid(row=1, column=0,
                                                   sticky="w", pady=(4, 0))
        self.out_var = tk.StringVar(
            value=os.path.join(HERE, "builder_results.txt"))
        ttk.Entry(ffrm, textvariable=self.out_var).grid(row=1, column=1,
                                                        sticky="we",
                                                        padx=4,
                                                        pady=(4, 0))
        ttk.Button(ffrm, text="Browse...",
                   command=self.pick_output).grid(row=1, column=2,
                                                  padx=4, pady=(4, 0))

        # ---- progress + status ----------------------------------------
        self.progress = ttk.Progressbar(frm, mode="determinate")
        self.progress.grid(row=3, column=0, columnspan=2, sticky="we",
                           pady=(8, 0))
        self.status_var = tk.StringVar()
        ttk.Label(frm, textvariable=self.status_var, anchor="w")\
            .grid(row=4, column=0, columnspan=2, sticky="we", pady=(4, 0))

    def _build_notebook(self) -> None:
        self.nb = ttk.Notebook(self.root)
        self.nb.pack(fill="both", expand=True, padx=8, pady=8)

        self.plot_frame = ttk.Frame(self.nb)
        self.nb.add(self.plot_frame, text="Plot")
        if HAVE_MPL:
            self.figure = Figure(figsize=(6, 4), dpi=100)
            self.canvas = FigureCanvasTkAgg(self.figure, self.plot_frame)
            self.canvas.get_tk_widget().pack(fill="both", expand=True)
        else:
            self.tkplot = TkPlot(self.plot_frame)

        self.log_frame = ttk.Frame(self.nb)
        self.nb.add(self.log_frame, text="Log")
        self.log = tk.Text(self.log_frame, height=8, wrap="none",
                           state="disabled", font=(MONO_FONT, 11))
        ysb = ttk.Scrollbar(self.log_frame, command=self.log.yview)
        self.log.configure(yscrollcommand=ysb.set)
        self.log.pack(side="left", fill="both", expand=True)
        ysb.pack(side="right", fill="y")

    # ------------------------------------------------------------------
    def _set_status(self, text: str) -> None:
        self.status_var.set(text)

    def _log(self, text: str) -> None:
        self.log.configure(state="normal")
        self.log.insert("end", text + "\n")
        self.log.see("end")
        self.log.configure(state="disabled")

    # species table ------------------------------------------------------
    def _add_species(self) -> None:
        name = self.name_var.get().strip()
        count = self.count_var.get().strip()
        if not name or not count:
            messagebox.showerror("Error", "Enter a name and a count.")
            return
        try:
            float(count)
        except ValueError:
            messagebox.showerror("Error", f"Count must be a number, "
                                          f"got {count!r}")
            return
        # update existing row or append
        for item in self.tree.get_children():
            if self.tree.item(item, "values")[0] == name:
                self.tree.item(item, values=(name, count))
                break
        else:
            self.tree.insert("", "end", values=(name, count))

    def _del_species(self) -> None:
        sel = self.tree.selection()
        if not sel:
            messagebox.showinfo("Remove species",
                                "Select one or more species first.")
            return
        removed = {self.tree.item(i, "values")[0] for i in sel}
        for item in sel:
            self.tree.delete(item)
        # cascade: drop reactions that reference a removed species, along
        # with their rate constants, so the network stays consistent
        import re as _re
        lines = self._reaction_lines()
        rates = [t for t in _re.split(r"[,\s]+", self.rates_var.get()) if t]
        kept_lines, kept_rates = [], []
        for i, ln in enumerate(lines):
            names_in_rxn = set(_re.findall(r"[A-Za-z_]\w*", ln))
            if names_in_rxn & removed:
                continue
            kept_lines.append(ln)
            if i < len(rates):
                kept_rates.append(rates[i])
        if len(kept_lines) != len(lines):
            self.rxn_text.delete("1.0", "end")
            self.rxn_text.insert("1.0", "\n".join(kept_lines) +
                                 ("\n" if kept_lines else ""))
            self.rates_var.set(", ".join(kept_rates))
            self._update_nrxn()
            messagebox.showinfo(
                "Species removed",
                f"Removed {', '.join(sorted(removed))}; also removed "
                f"{len(lines) - len(kept_lines)} reaction(s) that "
                f"referenced them.")

    # file pickers ------------------------------------------------------
    def pick_input(self) -> None:
        """Choose where the generated input file is saved."""
        path = filedialog.asksaveasfilename(
            title="Save generated input file as",
            initialdir=HERE,
            initialfile=os.path.basename(self.in_var.get()) or
            "my_reactions.txt",
            defaultextension=".txt",
            filetypes=[("Input files", "*.txt"), ("All files", "*.*")])
        if path:
            self.in_var.set(path)

    def pick_output(self) -> None:
        """Choose where the results files are written."""
        path = filedialog.asksaveasfilename(
            title="Save results file as",
            initialdir=os.path.dirname(self.out_var.get()) or HERE,
            initialfile=os.path.basename(self.out_var.get()) or
            "builder_results.txt",
            defaultextension=".txt",
            filetypes=[("Text files", "*.txt"), ("All files", "*.*")])
        if path:
            self.out_var.set(path)

    # reactions ------------------------------------------------------------
    def _reaction_lines(self) -> list:
        return [ln.strip() for ln in
                self.rxn_text.get("1.0", "end").splitlines() if ln.strip()]

    def _update_nrxn(self) -> None:
        n = len(self._reaction_lines())
        self.nrxn_var.set(f"({n} reactions -> {n} rates expected)")

    # input file generation --------------------------------------------
    def _generate_input_text(self) -> str:
        species = [tuple(self.tree.item(i, "values"))
                   for i in self.tree.get_children()]
        if not species:
            raise ValueError("add at least one species")
        names = [str(s[0]).strip() for s in species]
        counts = [str(s[1]).strip() for s in species]
        for c in counts:
            try:
                float(c)
            except ValueError:
                raise ValueError(f"invalid initial count {c!r} for "
                                 f"species {names[counts.index(c)]!r}")
        if len(set(names)) != len(names):
            raise ValueError("species names must be unique")

        reactions = self._reaction_lines()
        if not reactions:
            raise ValueError("enter at least one reaction")

        import re as _re
        rates = [t for t in _re.split(r"[,\s]+", self.rates_var.get())
                 if t]
        for r in rates:
            try:
                float(r)
            except ValueError:
                raise ValueError(f"invalid rate constant {r!r}")
        if len(rates) != len(reactions):
            raise ValueError(f"{len(reactions)} reactions need "
                             f"{len(reactions)} rate constants, "
                             f"got {len(rates)}")

        tmax, step = self.tmax_var.get().strip(), self.step_var.get().strip()
        for v, label in ((tmax, "t_max"), (step, "output step")):
            try:
                if float(v) <= 0:
                    raise ValueError
            except ValueError:
                raise ValueError(f"{label} must be a positive number, "
                                 f"got {v!r}")

        lines = [
            "rxn_sp",
            f"{len(reactions)} {len(names)}",
            "",
            "initial_parm",
            f"{tmax} {step}",
            "end",
            "",
            "initial_conditions",
        ]
        lines += [f"{n}\t{c}" for n, c in zip(names, counts)]
        lines += ["end", "", "rate_constant"]
        lines += rates
        lines += ["end", "", "reaction"]
        lines += reactions
        lines += ["end", ""]
        return "\n".join(lines)

    # ------------------------------------------------------------------
    def on_run(self) -> None:
        if self.worker is not None and self.worker.is_alive():
            self.cancel = True
            self._set_status("Cancelling...")
            return
        try:
            text = self._generate_input_text()
        except ValueError as exc:
            messagebox.showerror("Input error", str(exc))
            return
        inp, out = self.in_var.get().strip(), self.out_var.get().strip()
        if not inp or not out:
            messagebox.showerror("Error",
                                 "Set the input and results file paths.")
            return
        try:
            with open(inp, "w", encoding="utf-8") as fh:
                fh.write(text)
            net = parse_input(text)
        except (InputError, OSError, ValueError) as exc:
            messagebox.showerror("Input error", f"{exc}\n\n"
                                 "(the reactions were not saved)")
            return

        cycles, seed = self.cycles_var.get(), self.seed_var.get()
        method = self.method_var.get()
        step = float(self.step_var.get())
        self.cancel = False
        self.progress.configure(value=0, maximum=100)
        self._set_status(f"Running {cycles} cycle(s) with the "
                         f"{method} method ...")
        self._log(f"--- wrote input file {inp}: "
                  f"{net.n_reactions} reactions, {net.n_species} species "
                  f"({', '.join(net.species)}) | method={method} "
                  f"cycles={cycles} seed={seed} step={step}")
        self.worker = threading.Thread(
            target=self._work,
            args=(net, cycles, method, seed, inp, out, step),
            daemon=True)
        self.worker.start()

    def _work(self, net, cycles, method, seed, inp, out, step) -> None:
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
            avg_path = None
            if cycles > 1:
                try:
                    avg, ncols = average_runs(
                        GillespieGUI._split_runs(rows))
                    avg_path = os.path.splitext(out)[0] + "_avg.txt"
                    write_average(avg_path, header, avg, net.n_species)
                except ValueError as exc:
                    self.queue.put(("log", f"averaging failed: {exc}"))
            self.queue.put(("done", (header, rows, out, avg_path,
                                     time.time() - started, net)))
        except Exception as exc:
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
        self.progress.configure(value=100)
        msg = (f"Finished in {seconds:.2f}s - {len(rows)} rows written "
               f"to {out}")
        if avg_path:
            msg += f"; averaged (mean +/- sigma) written to {avg_path}"
        self._set_status(msg)
        self._log(msg)
        self._plot(header, rows, net.n_species)

    # ------------------------------------------------------------------
    def _plot(self, header, rows, n_species) -> None:
        runs = GillespieGUI._split_runs(rows)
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
                avg, _ = average_runs(runs)
                t = [r[0] for r in avg]
                every = max(1, len(t) // 30)
                for k in range(len(species)):
                    mean = [r[2 + 2 * k] for r in avg]
                    sig = [r[3 + 2 * k] for r in avg]
                    ax.errorbar(t, mean, yerr=sig, fmt='-', capsize=2,
                                elinewidth=0.8, errorevery=every,
                                label=species[k])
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
        if len(runs) > 1:
            try:
                avg, _ = average_runs(runs)
                t = [r[0] for r in avg]
                series = []
                for k in range(len(species)):
                    mean = [r[2 + 2 * k] for r in avg]
                    sig = [r[3 + 2 * k] for r in avg]
                    series.append((species[k], t, mean, sig))
                self.tkplot.draw(series)
                return
            except ValueError:
                pass
        series = []
        n = min(len(species), 10)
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


# ----------------------------------------------------------------------


def run_builder() -> int:
    root = tk.Tk()
    BuilderGUI(root)
    root.mainloop()
    return 0


if __name__ == "__main__":  # pragma: no cover
    run_builder()
