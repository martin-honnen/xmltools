// XSLT3TransformDlg.cpp: Implementierungsdatei
//
#include "StdAfx.h"
#include "Scintilla.h"
#include "XMLTools.h"
#include "XSLT3TransformDlg.h"
#include "Report.h"
#include "menuCmdID.h"

// XSLT3TransformDlg-Dialog

IMPLEMENT_DYNAMIC(XSLT3TransformDlg, CDialog)

XSLT3TransformDlg::XSLT3TransformDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_XSLT3DLG, pParent)
	, m_xslt30file_selected(_T(""))
	, m_input_type(0)
{

}

XSLT3TransformDlg::~XSLT3TransformDlg()
{
}

void XSLT3TransformDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_XSLT3FILE_EDIT, m_xslt30file_selected);
	DDX_Text(pDX, IDC_GROUP_XSLT3_INPUTTYPE, m_input_type);
}


BEGIN_MESSAGE_MAP(XSLT3TransformDlg, CDialog)
	ON_BN_CLICKED(IDC_BTN_XSLT3FILESELECT, &XSLT3TransformDlg::OnBnClickedBtnXslt3fileselect)
	ON_BN_CLICKED(IDC_RADIO_INPUT_XML, &XSLT3TransformDlg::OnBnClickedRadioInputXml)
	ON_BN_CLICKED(IDC_RADIO_INPUT_JSON, &XSLT3TransformDlg::OnBnClickedRadioInputJson)
	ON_BN_CLICKED(IDC_RADIO_INPUT_NONE, &XSLT3TransformDlg::OnBnClickedRadioInputNone)
	ON_BN_CLICKED(IDC_BTN_XSLT3_TRANSFORM, &XSLT3TransformDlg::OnBnClickedBtnXslt3Transform)
END_MESSAGE_MAP()


// XSLT3TransformDlg-Meldungshandler

HWND XSLT3TransformDlg::getCurrentHScintilla(int which) {
	return (which == 0) ? nppData._scintillaMainHandle : nppData._scintillaSecondHandle;
}

BOOL XSLT3TransformDlg::OnInitDialog() {
	CDialog::OnInitDialog();

	CRect myRect;
	GetWindowRect(&myRect);

	MoveWindow(myRect.left + 100, myRect.top + 100, myRect.Width(), myRect.Height());

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void XSLT3TransformDlg::OnBnClickedBtnXslt3fileselect()
{
	CStringW ret = ShowOpenFileDlg("XML/XSL Files|*.xml;*.xsl|JSON Files|*.json|All files|*.*|");
	if (ret.GetLength()) GetDlgItem(IDC_XSLT3FILE_EDIT)->SetWindowText(ret);
}


void XSLT3TransformDlg::OnBnClickedRadioInputXml()
{
	m_input_type = 0;
}


void XSLT3TransformDlg::OnBnClickedRadioInputJson()
{
	m_input_type = 1;
}


void XSLT3TransformDlg::OnBnClickedRadioInputNone()
{
	m_input_type = 2;
}


void XSLT3TransformDlg::OnBnClickedBtnXslt3Transform()
{
	this->UpdateData();

	if (this->m_xslt30file_selected.GetLength() <= 0) {
		Report::_printf_err(L"Cannot continue, missing parameters. Please select a file.");
		return;
	}

	int currentEdit;
	::SendMessage(nppData._nppHandle, NPPM_GETCURRENTSCINTILLA, 0, (LPARAM)&currentEdit);
	HWND hCurrentEditView = getCurrentHScintilla(currentEdit);

	size_t currentLength = (size_t) ::SendMessage(hCurrentEditView, SCI_GETLENGTH, 0, 0);

	char* data = new char[currentLength + sizeof(char)];
	if (!data) return;  // allocation error, abort check
	memset(data, '\0', currentLength + sizeof(char));

	::SendMessage(hCurrentEditView, SCI_GETTEXT, currentLength + sizeof(char), reinterpret_cast<LPARAM>(data));
}

CStringW XSLT3TransformDlg::ShowOpenFileDlg(CStringW filetypes) {
	CFileDialog dlg(TRUE, NULL, NULL, NULL, filetypes);
	INT_PTR ret = dlg.DoModal();
	if (ret == IDOK) {
		return dlg.GetPathName();
	}
	return "";
}

