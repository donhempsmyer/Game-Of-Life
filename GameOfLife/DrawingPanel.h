#include "wx/wx.h"
#pragma once
#include <vector>
#include "Settings.h"


class DrawingPanel :  public wxPanel
{
public:

	settingsStruct* ptrGameSettings = nullptr;

	DrawingPanel(wxFrame* parent, wxSize size, std::vector < std::vector<bool>>& _gameBoard, 
		settingsStruct& _gameSettings, std::vector<std::vector<int>>& _neighborCountVect);
	~DrawingPanel();
	void OnPaint(wxPaintEvent& paintEvent);
	void SetGridSize();
	void OnMouseUp(wxMouseEvent& event);


private:
	
	std::vector < std::vector<bool>>& rGameBoard;
	std::vector < std::vector <int>>& rNeighborCountVect;
	int mCellWidth = 0;
	int mCellHeight = 0;
	wxPoint _point;
};

