#pragma once
#include "wx/wx.h"
class DrawingPanel :  public wxPanel
{
public:
	DrawingPanel(wxFrame* parent);
	~DrawingPanel();
	void OnPaint(wxPaintEvent& paintEvent);
};

