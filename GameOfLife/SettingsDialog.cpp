#include "SettingsDialog.h"
#include "MainWindow.h"


#define wxID_OK 20001
#define wxID_CANCEL 20002

wxBEGIN_EVENT_TABLE(SettingsDialog, wxDialog)

EVT_BUTTON(wxID_OK, SettingsDialog::OnButtonOK)
EVT_BUTTON(wxID_CANCEL, SettingsDialog::OnButtonCancel)


wxEND_EVENT_TABLE()


SettingsDialog::SettingsDialog(wxWindow* parent, settingsStruct& _gameSettings) 
	: wxDialog(parent, wxID_ANY, "Settings", wxPoint(100, 100), wxSize(250, 270)), ptrGameSetting(&_gameSettings)
{
	wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
	SetSizer(sizer);

	wxBoxSizer* gridSizeSpinnerSizer = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* intervalSpinnerSizer = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* livingColorSizer = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* deadColorSizer = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* buttonSizer = new wxBoxSizer(wxHORIZONTAL);

	_gridSizeSpinner = new wxSpinCtrl(this, wxID_ANY);
	_gridSizeSpinner->SetRange(4, 200);
	_gridSizeSpinner->SetValue(ptrGameSetting->gridSize);

	_intervalSpinner = new wxSpinCtrl(this, wxID_ANY);
	_intervalSpinner->SetRange(50, 1000);
	_intervalSpinner->SetValue(ptrGameSetting->msInterval);



	_livingColorPicker = new wxColourPickerCtrl(this, wxID_ANY);
	_livingColorPicker->SetColour(ptrGameSetting->GetLivingColor());
	_deadColorPicker = new wxColourPickerCtrl(this, wxID_ANY);
	_deadColorPicker->SetColour(ptrGameSetting->GetDeadColor());
	_okButton = new wxButton(this, wxID_OK, "OK", wxPoint(30, 180), wxSize(50, 30));
	_cancelButton = new wxButton(this, wxID_CANCEL, "CANCEL", wxPoint(120, 180), wxSize(80, 30));

	wxStaticText* gridSizeSpinnerLabel = new wxStaticText(this, wxID_ANY, "Size of Grid:");
	gridSizeSpinnerLabel->SetMinSize(wxSize(160, 35));

	wxStaticText* intervalSpinnerLabel = new wxStaticText(this, wxID_ANY, "Generation Interval (milliseconds):");
	intervalSpinnerLabel->SetMinSize(wxSize(150, 55));
	
	wxStaticText* livingColorLabel = new wxStaticText(this, wxID_ANY, "Living Cell Color");
	livingColorLabel->SetMinSize(wxSize(120, 40));

	wxStaticText* deadColorLabel = new wxStaticText(this, wxID_ANY, "Dead Cell Color");
	deadColorLabel->SetMinSize(wxSize(120, 40));

	gridSizeSpinnerSizer->Add(gridSizeSpinnerLabel);
	gridSizeSpinnerSizer->Add(_gridSizeSpinner);

	intervalSpinnerSizer->Add(intervalSpinnerLabel);
	intervalSpinnerSizer->Add(_intervalSpinner);

	livingColorSizer->Add(livingColorLabel);
	livingColorSizer->Add(_livingColorPicker);

	deadColorSizer->Add(deadColorLabel);
	deadColorSizer->Add(_deadColorPicker);

	sizer->Add(gridSizeSpinnerSizer);
	sizer->Add(intervalSpinnerSizer);
	sizer->Add(livingColorSizer);
	sizer->Add(deadColorSizer);

	buttonSizer->Add(_okButton);
	buttonSizer->Add(_cancelButton);

}

void SettingsDialog::OnButtonOK(wxCommandEvent& event)
{
	ptrGameSetting->SetGridSize(_gridSizeSpinner->GetValue());

	ptrGameSetting->msInterval = (_intervalSpinner->GetValue());

	wxColor livingColor = _livingColorPicker->GetColour();
	ptrGameSetting->SetLivingColor(livingColor);

	wxColor deadColor = _deadColorPicker->GetColour();
	ptrGameSetting->SetDeadColor(deadColor);

	EndModal(wxID_OK);

}

void SettingsDialog::OnButtonCancel(wxCommandEvent& event)
{
	EndModal(wxID_CANCEL);
}


