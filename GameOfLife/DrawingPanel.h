#pragma once
#include "wx/wx.h"
class DrawingPanel :  public wxPanel
{
public:

	int mGridSize = 0;
	DrawingPanel(wxFrame* parent, wxSize size);
	~DrawingPanel();
	void OnPaint(wxPaintEvent& paintEvent);
	void SetGridSize();

private:
	int mCellWidth = 0;
	int mCellHeight = 0;
};

