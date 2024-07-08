#include "wx/wx.h"
#include "DrawingPanel.h"

#pragma once

class MainWindow :  public wxFrame
{
public:
	MainWindow();
	~MainWindow();
	void OnSizeChanged(wxSizeEvent& event);


private:
	DrawingPanel* _drawPanel = nullptr;
	wxBoxSizer* _sizer = nullptr;
};

