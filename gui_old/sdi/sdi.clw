; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=CPrgDialog
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "sdi.h"
LastPage=0

ClassCount=8
Class1=CSdiApp
Class2=CSdiDoc
Class3=CSdiView
Class4=CMainFrame

ResourceCount=5
Resource1=IDD_Page_1
Class5=CAboutDlg
Resource2=IDD_Page_2
Resource3=IDD_ABOUTBOX
Class6=Page_2
Class7=Page_1
Resource4=IDD_DIALOG1
Class8=CPrgDialog
Resource5=IDR_MAINFRAME

[CLS:CSdiApp]
Type=0
HeaderFile=sdi.h
ImplementationFile=sdi.cpp
Filter=N

[CLS:CSdiDoc]
Type=0
HeaderFile=sdiDoc.h
ImplementationFile=sdiDoc.cpp
Filter=N
BaseClass=CDocument
VirtualFilter=DC
LastObject=CSdiDoc

[CLS:CSdiView]
Type=0
HeaderFile=sdiView.h
ImplementationFile=sdiView.cpp
Filter=C
LastObject=CSdiView
BaseClass=CEditView
VirtualFilter=VWC


[CLS:CMainFrame]
Type=0
HeaderFile=MainFrm.h
ImplementationFile=MainFrm.cpp
Filter=T
LastObject=ID_FILE_MRU_FILE1
BaseClass=CFrameWnd
VirtualFilter=fWC




[CLS:CAboutDlg]
Type=0
HeaderFile=sdi.cpp
ImplementationFile=sdi.cpp
Filter=D
LastObject=CAboutDlg

[DLG:IDD_ABOUTBOX]
Type=1
Class=CAboutDlg
ControlCount=4
Control1=IDC_STATIC,static,1342177283
Control2=IDC_STATIC,static,1342308480
Control3=IDC_STATIC,static,1342308352
Control4=IDOK,button,1342373889

[MNU:IDR_MAINFRAME]
Type=1
Class=CMainFrame
Command1=ID_FILE_NEW
Command2=ID_FILE_OPEN
Command3=ID_Menu32779
Command4=ID_FILE_SAVE
Command5=ID_FILE_SAVE_AS
Command6=ID_FILE_MRU_FILE1
Command7=ID_EDIT_UNDO
Command8=ID_EDIT_CUT
Command9=ID_EDIT_COPY
Command10=ID_EDIT_PASTE
Command11=ID_VIEW_TOOLBAR
Command12=ID_VIEW_STATUS_BAR
Command13=ID_APP_ABOUT
Command14=ID_RUN
CommandCount=14

[ACL:IDR_MAINFRAME]
Type=1
Class=CMainFrame
Command1=ID_FILE_NEW
Command2=ID_FILE_OPEN
Command3=ID_FILE_SAVE
Command4=ID_FILE_PRINT
Command5=ID_EDIT_UNDO
Command6=ID_EDIT_CUT
Command7=ID_EDIT_COPY
Command8=ID_EDIT_PASTE
Command9=ID_EDIT_UNDO
Command10=ID_EDIT_CUT
Command11=ID_EDIT_COPY
Command12=ID_EDIT_PASTE
Command13=ID_NEXT_PANE
Command14=ID_PREV_PANE
CommandCount=14

[TB:IDR_MAINFRAME]
Type=1
Class=?
Command1=ID_FILE_NEW
Command2=ID_FILE_OPEN
Command3=ID_FILE_SAVE
Command4=ID_EDIT_CUT
Command5=ID_EDIT_COPY
Command6=ID_EDIT_PASTE
Command7=ID_FILE_PRINT
Command8=ID_APP_ABOUT
CommandCount=8

[DLG:IDD_Page_1]
Type=1
Class=Page_1
ControlCount=5
Control1=IDC_FILEOPEN,edit,1350631552
Control2=IDC_FILESAVE,edit,1350631552
Control3=IDC_INPUTFILE,button,1342242816
Control4=IDC_SAVEFILE,button,1342242816
Control5=IDC_STATIC,button,1342177287

[DLG:IDD_Page_2]
Type=1
Class=Page_2
ControlCount=7
Control1=IDC_STATIC,button,1342177287
Control2=IDC_CYCLE,edit,1350631552
Control3=IDC_ALGOL,button,1342177287
Control4=IDC_GILLESPIE,button,1342308361
Control5=IDC_GIBSON,button,1342177289
Control6=IDC_STATIC,button,1342177287
Control7=IDC_SEED,edit,1350631552

[CLS:Page_2]
Type=0
HeaderFile=Page_2.h
ImplementationFile=Page_2.cpp
BaseClass=CPropertyPage
Filter=D
LastObject=IDC_SEED
VirtualFilter=idWC

[CLS:Page_1]
Type=0
HeaderFile=page_1b.h
ImplementationFile=page_1b.cpp
BaseClass=CPropertyPage
LastObject=IDC_SAVEFILE
Filter=D
VirtualFilter=idWC

[DLG:IDD_DIALOG1]
Type=1
Class=CPrgDialog
ControlCount=2
Control1=IDCANCEL,button,1342242816
Control2=IDC_PROGRESS2,msctls_progress32,1350565888

[CLS:CPrgDialog]
Type=0
HeaderFile=PrgDialog.h
ImplementationFile=PrgDialog.cpp
BaseClass=CDialog
Filter=D
LastObject=IDC_PROGRESS2
VirtualFilter=dWC

