#include "PluginInterface.h"
#include "resource.h"

#include <string.h>


// XSLT3TransformDlg-Dialog

class XSLT3TransformDlg : public CDialog
{
	DECLARE_DYNAMIC(XSLT3TransformDlg)

public:
	XSLT3TransformDlg(CWnd* pParent = nullptr);   // Standardkonstruktor
	virtual ~XSLT3TransformDlg();

// Dialogfelddaten
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_XSLT3DLG };
#endif

	CStringW ShowOpenFileDlg(CStringW filetypes);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	HWND getCurrentHScintilla(int which);

	DECLARE_MESSAGE_MAP()
public:
	CString m_xslt30file_selected;
	virtual BOOL OnInitDialog();

	afx_msg void OnBnClickedBtnXslt3fileselect();
	int m_input_type;
	afx_msg void OnBnClickedRadioInputXml();
	afx_msg void OnBnClickedRadioInputJson();
	afx_msg void OnBnClickedRadioInputNone();
	afx_msg void OnBnClickedBtnXslt3Transform();
};
