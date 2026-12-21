#pragma once


// CDialogParse dialog

//class CDialogParse : public CDialog
	class CDialogParse : public CDialog
{
	DECLARE_DYNCREATE(CDialogParse)

public:
	CDialogParse(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDialogParse();
// Overrides
//	HRESULT OnButtonOK(IHTMLElement *pElement);
//	HRESULT OnButtonCancel(IHTMLElement *pElement);

// Dialog Data
	enum { IDD = IDD_FORMVIEW};

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();

	CString cFile1;
	CString cFile2;
	BOOL FileOpen;
	BOOL FileSave;
	afx_msg void OnBnClickedOk();
};
