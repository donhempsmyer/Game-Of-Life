#include "wx/wx.h"
#pragma once
#include <vector>

class DrawingPanel :  public wxPanel
{
public:

	int mGridSize = 0;

	DrawingPanel(wxFrame* parent, wxSize size, std::vector < std::vector<bool>>& _gameBoard);
	~DrawingPanel();
	void OnPaint(wxPaintEvent& paintEvent);
	void SetGridSize();

	void OnMouseUp(wxMouseEvent& event);


private:
	
	std::vector < std::vector<bool>>& rGameBoard;
	int mCellWidth = 0;
	int mCellHeight = 0;
	wxPoint _point;
};

