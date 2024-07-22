
#include "DrawingPanel.h"
#include "wx/graphics.h"
#include "wx/dcbuffer.h"
#include "MainWindow.h"

DrawingPanel::DrawingPanel(wxFrame* parent, wxSize size, std::vector < std::vector<bool>>& _gameBoard, 
	settingsStruct& _gameSettings, std::vector<std::vector<int>>& _neighborCountVector) 
	: wxPanel(parent, wxID_ANY, wxPoint(0, 0), size), rGameBoard(_gameBoard), ptrGameSettings(&_gameSettings), rNeighborCountVect(_neighborCountVector)
{
	this->SetBackgroundStyle(wxBG_STYLE_PAINT);
	this->Bind(wxEVT_PAINT, &DrawingPanel::OnPaint, this);
	this->Bind(wxEVT_LEFT_UP, &DrawingPanel::OnMouseUp, this);

	_point.x = 0;
	_point.y = 0;
}

DrawingPanel::~DrawingPanel()
{
}

void DrawingPanel::SetGridSize()
{
	rGameBoard.resize(ptrGameSettings->gridSize);
	for (int ndx = 0; ndx < rGameBoard.size(); ndx++)
	{
		rGameBoard[ndx].resize(ptrGameSettings->gridSize);
	}
}

void DrawingPanel::OnMouseUp(wxMouseEvent& event)
{
	_point.x = event.GetX();
	_point.y = event.GetY();
	int panelWidth;
	int panelHeight;
	GetClientSize(&panelWidth, &panelHeight);

	mCellWidth = panelWidth / ptrGameSettings->gridSize;
	mCellHeight = panelHeight / ptrGameSettings->gridSize;

	int xNDX = _point.x / mCellWidth;
	int yNDX = _point.y / mCellHeight;

	if (rGameBoard[xNDX][yNDX] == true)
	{
		rGameBoard[xNDX][yNDX] = false;
	}
	else if (rGameBoard[xNDX][yNDX] == false)
	{
		rGameBoard[xNDX][yNDX] = true;
	}


	
	Refresh();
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

	mCellWidth = panelWidth / ptrGameSettings->gridSize;
	mCellHeight = panelHeight / ptrGameSettings->gridSize;
	int xColumnStart = 0;
	int yColumnStart = 0;

	int neighborPosX = 0;
	int neighborPosY = 0;
	drawSurface->SetFont(wxFontInfo(16), *wxRED);
	
	for (int rowNum = 0; rowNum < ptrGameSettings->gridSize; rowNum++)
	{
		for (int columnNum = 0; columnNum < ptrGameSettings->gridSize; columnNum++)
		{
			if (rGameBoard[columnNum][rowNum] == true)
			{
				drawSurface->SetBrush(ptrGameSettings->GetLivingColor());
			}
			else if (rGameBoard[columnNum][rowNum] == false)
			{
				drawSurface->SetBrush(ptrGameSettings->GetDeadColor());
			}
			if (ptrGameSettings->showNeighbors == false)
			{
				drawSurface->DrawRectangle(xColumnStart, yColumnStart, mCellWidth, mCellHeight);
			}

			if (ptrGameSettings->showNeighbors == true)
			{
				drawSurface->DrawRectangle(xColumnStart, yColumnStart, mCellWidth, mCellHeight);

				wxString displayNeighbors = std::to_string(rNeighborCountVect[columnNum][rowNum]);
				neighborPosX = (xColumnStart + (mCellWidth / 2.2));
				neighborPosY = (yColumnStart + (mCellHeight / 3));
				drawSurface->DrawText(displayNeighbors, neighborPosX, neighborPosY);
			}





			xColumnStart = xColumnStart + mCellWidth;
		}
		yColumnStart = yColumnStart + mCellHeight;
		xColumnStart = 0;
	}
}


