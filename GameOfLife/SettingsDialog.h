#include "wx/wx.h"
#include "wx/spinctrl.h"
#include "wx/clrpicker.h"
#include "DrawingPanel.h"


#pragma once

class SettingsDialog : public wxDialog
{
public:
	SettingsDialog(wxWindow* parent, settingsStruct& _gameSettings);
	void OnButtonOK(wxCommandEvent& event);
	void OnButtonCancel(wxCommandEvent& event);

	settingsStruct* ptrGameSetting = nullptr;


	wxDECLARE_EVENT_TABLE();

private:
	wxSpinCtrl* _gridSizeSpinner = nullptr;
	wxSpinCtrl* _intervalSpinner = nullptr;
	wxColourPickerCtrl* _livingColorPicker = nullptr;
	wxColourPickerCtrl* _deadColorPicker = nullptr;

	wxButton* _okButton = nullptr;
	wxButton* _cancelButton = nullptr;

};

