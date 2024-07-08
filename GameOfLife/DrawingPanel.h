#pragma once
#include "wx/wx.h"
class DrawingPanel :  public wxPanel
{
public:
	DrawingPanel(wxFrame* parent, wxSize size);
	~DrawingPanel();
	void OnPaint(wxPaintEvent& paintEvent);

private:
	int mGridSize = 15;
	int mCellWidth = 0;
	int mCellHeight = 0;
};

