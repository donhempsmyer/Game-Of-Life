#include "wx/wx.h"
#include "DrawingPanel.h"

#pragma once

class MainWindow :  public wxFrame
{
public:

	static int const _GridSize = 15;

	MainWindow();
	~MainWindow();
	void OnSizeChanged(wxSizeEvent& event);
	void InitializeGrid();

	wxDECLARE_EVENT_TABLE();


private:
	DrawingPanel* _drawPanel = nullptr;
	wxBoxSizer* _sizer = nullptr;
	std::vector<std::vector<bool>> _gameBoard;
	
};

