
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

	if (ptrGameSettings->showNeighbors == true)
	{
		MainWindow::OnShowNeighborClick;
	}

	Refresh();
}

void DrawingPanel::OnPaint(wxPaintEvent& paintEvent)
{
	wxAutoBufferedPaintDC dc(this);
	dc.Clear();
	wxGraphicsContext* drawSurface = wxGraphicsContext::Create(dc);
	if (!drawSurface) { return; }
	drawSurface->SetPen(wxColor(0,0,0,20));
	drawSurface->SetBrush(*wxWHITE);
	
	int panelWidth;
	int panelHeight;
	GetClientSize(&panelWidth, &panelHeight);

	SetGridSize();

	mCellWidth = panelWidth / ptrGameSettings->gridSize;
	mCellHeight = panelHeight / ptrGameSettings->gridSize;
	int xColumnStart = 0;
	int yColumnStart = 0;

	int xTenByTen = 0;
	int yTenByTen = 0;

	int neighborPosX = 0;
	int neighborPosY = 0;
	drawSurface->SetFont(wxFontInfo(8), *wxRED);
	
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
				if (ptrGameSettings->hideGrid == true)
				{
					drawSurface->SetPen(wxTransparentColor);
					drawSurface->DrawRectangle(xColumnStart, yColumnStart, mCellWidth, mCellHeight);
				}
				else
				{
					drawSurface->DrawRectangle(xColumnStart, yColumnStart, mCellWidth, mCellHeight);
				}
			}




			if (ptrGameSettings->tenByTen == true)
			{
				dc.SetPen(*wxBLACK);
				if (xTenByTen % 10 == 0)
				{
					wxPoint vStart(xColumnStart, yColumnStart);
					wxPoint vEnd(xColumnStart, yColumnStart + mCellHeight);

					dc.DrawLine(vStart, vEnd);
				}
				if (yTenByTen % 10 == 0)
				{
					wxPoint hStart(xColumnStart, yColumnStart);
					wxPoint hEnd(xColumnStart + mCellWidth, yColumnStart);

					dc.DrawLine(hStart, hEnd);
				}
			}





			if (ptrGameSettings->showNeighbors == true)
			{
				if (ptrGameSettings->hideGrid == true)
				{
					drawSurface->SetPen(wxTransparentColor);
					drawSurface->DrawRectangle(xColumnStart, yColumnStart, mCellWidth, mCellHeight);
				}
				else
				{
					drawSurface->DrawRectangle(xColumnStart, yColumnStart, mCellWidth, mCellHeight);
				}

				wxString displayNeighbors = std::to_string(rNeighborCountVect[columnNum][rowNum]);
				neighborPosX = (xColumnStart + (mCellWidth / 2.2));
				neighborPosY = (yColumnStart + (mCellHeight / 3));

				if (rNeighborCountVect[columnNum][rowNum] >= 1)
				{
					drawSurface->DrawText(displayNeighbors, neighborPosX, neighborPosY);
				}
			}




			xColumnStart = xColumnStart + mCellWidth;
			xTenByTen++;
		}
		yColumnStart = yColumnStart + mCellHeight;
		xColumnStart = 0;
		xTenByTen = 0;
		yTenByTen++;
	}

	if (ptrGameSettings->showHUD == true)
	{
		drawSurface->SetFont(wxFontInfo(16), *wxRED);
		wxString hudHeader = "HUD INFO:";
		wxString genInfo = "Generations: " + std::to_string(ptrGameSettings->generationCount);
		wxString cellInfo = "Living Cells: " + std::to_string(ptrGameSettings->livingCellCount);
		wxString boundaryInfo;
		if (ptrGameSettings->isFinite == true)
		{
			boundaryInfo = "Boundary Mode: Finite";
		}
		else if (ptrGameSettings->isFinite == false)
		{
			boundaryInfo = "Boundary Mode: Toroidal";
		}
		wxString universeSize = "Universe Size: " + std::to_string(ptrGameSettings->gridSize) + "x" + std::to_string(ptrGameSettings->gridSize);
		double xTextStart = 10;
		double yTextStart = panelHeight;
		drawSurface->DrawText(hudHeader, xTextStart, yTextStart - 100);
		drawSurface->DrawText(genInfo, xTextStart, yTextStart - 80);
		drawSurface->DrawText(cellInfo, xTextStart, yTextStart - 60);
		drawSurface->DrawText(boundaryInfo, xTextStart, yTextStart - 40);
		drawSurface->DrawText(universeSize, xTextStart, yTextStart - 20);



	}



}


