#include "MainWindow.h"

wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
EVT_SIZE(MainWindow::OnSizeChanged)
wxEND_EVENT_TABLE()

MainWindow::MainWindow() : wxFrame(_drawPanel, wxID_ANY, "Game Of Life", wxPoint(0, 0), wxSize(200, 200)) 
{
	_windowStatusBar = CreateStatusBar(2);
	UpdateStatusBar();
	_drawPanel = new DrawingPanel(this, wxSize(100,100), _gameBoard);
	_sizer = new wxBoxSizer(wxVERTICAL);
	_sizer->Add(_drawPanel, 1, wxEXPAND | wxALL);
	Bind(wxEVT_SIZE, &MainWindow::OnSizeChanged, this);
	SetSizer(_sizer);
	InitializeGrid();
	this->Layout();
}

MainWindow::~MainWindow()
{
}

void MainWindow::OnSizeChanged(wxSizeEvent& event)
{
	_drawPanel->SetSize(event.GetSize());
	_drawPanel->Refresh();
	event.Skip();
}

void MainWindow::InitializeGrid()
{
	_drawPanel->SetGridSize();
	_gameBoard.resize(_GridSize);

	for (int ndx = 0; ndx < _gameBoard.size(); ndx++)
	{
		_gameBoard[ndx].resize(_GridSize);
	}
}

void MainWindow::UpdateStatusBar()
{	
	SetStatusText("Generations: " + std::to_string(_generationCount), 0);
	SetStatusText("Living Cells: " + std::to_string(_livingCellCount), 1);
	
}





