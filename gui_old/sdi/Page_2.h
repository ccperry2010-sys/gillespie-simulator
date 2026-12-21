/////////////////////////////////////////////////////////////////////////////
// Page_2 dialog

class Page_2 : public CPropertyPage
{
	DECLARE_DYNCREATE(Page_2)

// Construction
public:
	Page_2();
	~Page_2();

// Dialog Data
	//{{AFX_DATA(Page_2)
	enum { IDD = IDD_Page_2 };
	int		m_Gillespie;
	int		m_cycle;
	int		m_seed;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(Page_2)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(Page_2)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnEnChangeSeed();
	afx_msg void OnBnClickedGillespie();
	float sigmaSeed;
	afx_msg void OnEnChangesigma();
};
