
#include "MainWindow.h"
#include "play.xpm"
#include "pause.xpm"
#include "next.xpm"
#include "trash.xpm"

#define TOOLBAR_PLAY_ICON 10001
#define TOOLBAR_PAUSE_ICON 10002
#define TOOLBAR_NEXT_ICON 10003
#define TOOLBAR_TRASH_ICON 10004


wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)

EVT_MENU(TOOLBAR_PLAY_ICON, MainWindow::OnPlayButtonClick)
EVT_MENU(TOOLBAR_PAUSE_ICON, MainWindow::OnPauseButtonClick)
EVT_MENU(TOOLBAR_NEXT_ICON, MainWindow::OnNextButtonClick)
EVT_MENU(TOOLBAR_TRASH_ICON, MainWindow::OnTrashButtonClick)

EVT_SIZE(MainWindow::OnSizeChanged)

wxEND_EVENT_TABLE()

MainWindow::MainWindow() : wxFrame(_drawPanel, wxID_ANY, "Game Of Life", wxPoint(0, 0), wxSize(200, 200)) 
{
	_windowStatusBar = CreateStatusBar(3);
	UpdateStatusBar();

	wxBitmap playIcon(play_xpm);
	wxBitmap pauseIcon(pause_xpm);
	wxBitmap nextIcon(next_xpm);
	wxBitmap trashIcon(trash_xpm);

	_windowToolBar = CreateToolBar();
	_windowToolBar->AddTool(10001, "Play", playIcon);
	_windowToolBar->AddTool(10002, "Pause", pauseIcon);
	_windowToolBar->AddTool(10003, "Next", nextIcon);
	_windowToolBar->AddTool(10004, "Trash", trashIcon);

	_windowToolBar->Realize();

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
	if (_drawPanel != nullptr)
	{
		_drawPanel->SetSize(event.GetSize());
		_drawPanel->Refresh();
		event.Skip();
	}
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
	SetStatusText("Generations: " + std::to_string(_generationCount), 1);
	SetStatusText("Living Cells: " + std::to_string(_livingCellCount), 2);
	
}

void MainWindow::OnPlayButtonClick(wxCommandEvent& event)
{

}

void MainWindow::OnPauseButtonClick(wxCommandEvent& event)
{
}

void MainWindow::OnNextButtonClick(wxCommandEvent& event)
{
}

void MainWindow::OnTrashButtonClick(wxCommandEvent& event)
{
}

int MainWindow::LivingNeighborCount(int _column, int _row)
{
	int livingCount = 0;

	for (int i = (_column - 1); i > 0 && i < (_column + 2) && i < _GridSize; i++)
	{
		for (int j = (_row  - 1); j > 0 && j < (_row + 2) && j < _GridSize; j++)
		{
			if (i == _column && j == _row)
			{
				continue;
			}
			if (_gameBoard[i][j] == true)
			{
				livingCount++;
			}
		}
	}
	return livingCount;
}





