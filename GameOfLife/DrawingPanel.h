#pragma once
#include "wx/wx.h"
class DrawingPanel :  public wxPanel
{
public:
	DrawingPanel(wxFrame* parent);
	~DrawingPanel();
	void OnPaint(wxPaintEvent& paintEvent);

private:
	int mGridSize = 15;
	int mCellWidth = 10;
	int mCellHeight = 10;
};

