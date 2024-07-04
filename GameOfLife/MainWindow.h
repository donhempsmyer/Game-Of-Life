#include "wx/wx.h"
#include "DrawingPanel.h"

#pragma once

class MainWindow :  public wxFrame
{
public:
	MainWindow();
	~MainWindow();

	DrawingPanel* drawPanel;

private:

};

