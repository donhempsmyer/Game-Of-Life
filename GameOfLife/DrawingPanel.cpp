#include "DrawingPanel.h"
#include "wx/graphics.h"
#include "wx/dcbuffer.h"
#include "MainWindow.h"

DrawingPanel::DrawingPanel(wxFrame* parent, wxSize size)
	: wxPanel(parent, wxID_ANY, wxPoint(0, 0), size)
{
	this->SetBackgroundStyle(wxBG_STYLE_PAINT);
	this->Bind(wxEVT_PAINT, &DrawingPanel::OnPaint, this);
}

DrawingPanel::~DrawingPanel()
{
}

void DrawingPanel::SetGridSize()
{
	mGridSize = MainWindow::_GridSize;
}

void DrawingPanel::OnPaint(wxPaintEvent& paintEvent)
{
	wxAutoBufferedPaintDC dc(this);
	dc.Clear();
	wxGraphicsContext* drawSurface = wxGraphicsContext::Create(dc);
	if (!drawSurface) { return; }
	drawSurface->SetPen(*wxBLACK);
	drawSurface->SetBrush(*wxWHITE);
	
	int panelWidth;
	int panelHeight;
	GetClientSize(&panelWidth, &panelHeight);

	SetGridSize();

	mCellWidth = panelWidth / mGridSize;
	mCellHeight = panelHeight / mGridSize;
	int xColumnStart = 0;
	int yColumnStart = 0;

	for (int rowNum = 0; rowNum < mGridSize; rowNum++)
	{
		for (int columnNum = 0; columnNum < mGridSize; columnNum++)
		{
			drawSurface->DrawRectangle(xColumnStart, yColumnStart, mCellWidth, mCellHeight);
			xColumnStart = xColumnStart + mCellWidth;
		}
		yColumnStart = yColumnStart + mCellHeight;
		xColumnStart = 0;
	}
}


