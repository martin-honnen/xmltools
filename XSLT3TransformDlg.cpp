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


void XSLT3TransformDlg::OnBnClickedBtnXslt3fileselect()
{
	// TODO: Fügen Sie hier Ihren Handlercode für Benachrichtigungen des Steuerelements ein.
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
	// TODO: Fügen Sie hier Ihren Handlercode für Benachrichtigungen des Steuerelements ein.
}
