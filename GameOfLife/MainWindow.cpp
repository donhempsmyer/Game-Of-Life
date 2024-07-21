
#include "MainWindow.h"
#include "play.xpm"
#include "pause.xpm"
#include "next.xpm"
#include "trash.xpm"
#include "SettingsDialog.h"
#include "wx/numdlg.h"

#define TOOLBAR_PLAY_ICON 10001
#define TOOLBAR_PAUSE_ICON 10002
#define TOOLBAR_NEXT_ICON 10003
#define TOOLBAR_TRASH_ICON 10004
#define TIMER_ID 10005


wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)

EVT_MENU(TOOLBAR_PLAY_ICON, MainWindow::OnPlayButtonClick)
EVT_MENU(TOOLBAR_PAUSE_ICON, MainWindow::OnPauseButtonClick)
EVT_MENU(TOOLBAR_NEXT_ICON, MainWindow::OnNextButtonClick)
EVT_MENU(TOOLBAR_TRASH_ICON, MainWindow::OnTrashButtonClick)
EVT_TIMER(10005, MainWindow::OnTimerStart)
EVT_MENU(30001, MainWindow::OnSettingsClick)
EVT_MENU(30003, MainWindow::OnFiniteClick)
EVT_MENU(30004, MainWindow::OnToroidalClick)
EVT_MENU(30005, MainWindow::OnShowNeighborClick)
EVT_MENU(30006, MainWindow::OnRandomizeClick)
EVT_MENU(30007, MainWindow::OnSeededRandomClick)


EVT_SIZE(MainWindow::OnSizeChanged)

wxEND_EVENT_TABLE()

MainWindow::MainWindow() : wxFrame(_drawPanel, wxID_ANY, "Game Of Life", wxPoint(0, 0), wxSize(200, 200)) 
{
	_windowStatusBar = CreateStatusBar(3);
	UpdateStatusBar();
	_timer = new wxTimer(this, 10005);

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

	wxMenuBar* _menu = new wxMenuBar();
	SetMenuBar(_menu);

	wxMenu* _fileMenu = new wxMenu();
	_fileMenu->Append(wxID_OPEN);
	_fileMenu->Append(wxID_SAVE);
	_fileMenu->Append(30001, "Settings");
	_menu->Append(_fileMenu, "File");

	wxMenu* _viewMenu = new wxMenu();
	wxMenu* _optionMenu = new wxMenu();
	_finite = new wxMenuItem(_viewMenu, 30003, "Finite", "", wxITEM_CHECK);
	_finite->SetCheckable(true);
	_viewMenu->Append(_finite);
	_toroidal = new wxMenuItem(_viewMenu, 30004, "Toroidal", "", wxITEM_CHECK);
	_toroidal->SetCheckable(true);
	_viewMenu->Append(_toroidal);
	_showNeighborCount = new wxMenuItem(_optionMenu, 30005, "Show Neighbor Count", "", wxITEM_CHECK);
	_showNeighborCount->SetCheckable(true);
	_optionMenu->Append(_showNeighborCount);
	_randomize = new wxMenuItem(_optionMenu, 30006, "Randomize Board", "", wxITEM_CHECK);
	_randomize->SetCheckable(true);
	_optionMenu->Append(_randomize);
	_withSeedRandomize = new wxMenuItem(_optionMenu, 30007, "Randomize Board With Seed", "", wxITEM_CHECK);
	_withSeedRandomize->SetCheckable(true);
	_optionMenu->Append(_withSeedRandomize);

	_menu->Append(_viewMenu, "View");
	_menu->Append(_optionMenu, "Options");


	_drawPanel = new DrawingPanel(this, wxSize(100,100), _gameBoard, _gameSettings, _neighborCountVector);


	_sizer = new wxBoxSizer(wxVERTICAL);
	_sizer->Add(_drawPanel, 1, wxEXPAND | wxALL);
	Bind(wxEVT_SIZE, &MainWindow::OnSizeChanged, this);
	SetSizer(_sizer);

	_gameSettings.LoadData();

	InitializeGrid();
	this->Layout();
	RefreshMenuItems();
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

void MainWindow::OnTimerStart(wxTimerEvent& event)
{
	NextGeneration();
}

void MainWindow::InitializeGrid()
{
	_drawPanel->SetGridSize();
	_gameBoard.resize(_gameSettings.gridSize);

	for (int ndx = 0; ndx < _gameBoard.size(); ndx++)
	{
		_gameBoard[ndx].resize(_gameSettings.gridSize);
	}

	_neighborCountVector.resize(_gameSettings.GetGridSize());
	for (int i = 0; i < _neighborCountVector.size(); i++)
	{
		_neighborCountVector[i].resize(_gameSettings.GetGridSize());
	}	
}

void MainWindow::UpdateStatusBar()
{	
	SetStatusText("Generations: " + std::to_string(_generationCount), 1);
	SetStatusText("Living Cells: " + std::to_string(_livingCellCount), 2);
}

void MainWindow::OnPlayButtonClick(wxCommandEvent& event)
{
	_timer->Start(_msFireRate);
}

void MainWindow::OnPauseButtonClick(wxCommandEvent& event)
{
	_timer->Stop();
}

void MainWindow::OnNextButtonClick(wxCommandEvent& event)
{
	NextGeneration();
}

void MainWindow::OnTrashButtonClick(wxCommandEvent& event)
{
	ClearBoard();
}

int MainWindow::LivingNeighborCount(int _column, int _row)
{
	int livingCount = 0;

	for (int i = (_row - 1); (i < (_row + 2)); i++)
	{
		if (i < 0 || i >= _gameSettings.gridSize)
		{
			continue;
		}
		for (int j = (_column  - 1); j < (_column + 2); j++)
		{
			if (j < 0 || j >= _gameSettings.gridSize)
			{  
				continue;
			}
			if ((j == _column) && (i == _row))
			{
				continue;
			}
			if (_gameBoard[j][i] == true)
			{
				livingCount++;
			}
		}
		
	}
	return livingCount;
}

void MainWindow::NextGeneration()
{
	_neighborCountVector = {};
	_sandBox = {};
	_sandBox.resize(_gameSettings.gridSize);

	for (int ndx = 0; ndx < _sandBox.size(); ndx++)
	{
		_sandBox[ndx].resize(_gameSettings.gridSize);
	}

	_neighborCountVector.resize(_gameSettings.GetGridSize());
	for (int i = 0; i < _neighborCountVector.size(); i++)
	{
		_neighborCountVector[i].resize(_gameSettings.GetGridSize());
	}

	_sandBox = _gameBoard;

	for (int rows = 0; rows < _gameSettings.gridSize; rows++)
	{
		for (int columns = 0; columns < _gameSettings.gridSize; columns++)
		{
			int neighborCount = LivingNeighborCount(columns, rows);
			_neighborCountVector[columns][rows] = LivingNeighborCount(columns, rows);
			
			if ( _gameBoard[columns][rows] == true && ((2 == neighborCount) || (neighborCount == 3)))
			{
				continue;
			}
			else if ((_gameBoard[columns][rows] == true) && (neighborCount < 2))
			{
				_sandBox[columns][rows] = false;
				
			}
			else if ((_gameBoard[columns][rows] == true) && (neighborCount > 3))
			{
				_sandBox[columns][rows] = false;

			}

			else if ((_gameBoard[columns][rows] == false) && (neighborCount == 3))
			{
				_sandBox[columns][rows] = true;
			}
			else 
			{ 
				continue;
			}
		}
	}

	_livingCellCount = 0;

	for (int rows = 0; rows < _gameBoard.size(); rows++)
	{
		for (int columns = 0; columns < _gameBoard.size(); columns++)
		{
			if (_sandBox[columns][rows] == true)
			{
				_livingCellCount++;
			}
		}
	}

	for (int i = 0; i < _sandBox.size(); i++)
	{
		for (int j = 0; j < _sandBox.size(); j++)
		{
			swap(_gameBoard[j][i], _sandBox[j][i]);

		}
	}

	_generationCount++;
	UpdateStatusBar();
	Refresh();

}

void MainWindow::ClearBoard()
{
	for (int i = 0; i < _gameBoard.size(); i++)
	{
		for (int j = 0; j < _gameBoard.size(); j++)
		{
			_gameBoard[j][i] = false;
		}
	}
	_livingCellCount = 0;
	_generationCount = 0;
	UpdateStatusBar();
	Refresh();
}

void MainWindow::OnSettingsClick(wxCommandEvent& event)
{
	SettingsDialog* dialog = new SettingsDialog(this, _gameSettings);

	if ((dialog->ShowModal()) == 20001)
	{
		InitializeGrid();
		_drawPanel->Refresh();
		_gameSettings.SaveData();
	}

}

void MainWindow::OnFiniteClick(wxCommandEvent& event)
{
	_gameSettings.isFinite = true;
	RefreshMenuItems();
	event.Skip();
}

void MainWindow::OnToroidalClick(wxCommandEvent& event)
{
	_gameSettings.isFinite = false;
	RefreshMenuItems();
	event.Skip();
}

void MainWindow::OnShowNeighborClick(wxCommandEvent& event)
{
	_neighborCountVector.resize(_gameSettings.GetGridSize());
	for (int i = 0; i < _neighborCountVector.size(); i++)
	{
		_neighborCountVector[i].resize(_gameSettings.GetGridSize());
	}


	RefreshMenuItems();
	event.Skip();
}

void MainWindow::OnRandomizeClick(wxCommandEvent& event)
{
	_randomMatrix.resize(_gameSettings.GetGridSize());
	for (int i = 0; i < _randomMatrix.size(); i++)
	{
		_randomMatrix[i].resize(_gameSettings.GetGridSize());
	}

	PopulateMatrix();
}

void MainWindow::OnSeededRandomClick(wxCommandEvent& event)
{
	_randomMatrix.resize(_gameSettings.GetGridSize());
	for (int i = 0; i < _randomMatrix.size(); i++)
	{
		_randomMatrix[i].resize(_gameSettings.GetGridSize());
	}

	PopulateSeededMatrix();
}

void MainWindow::RefreshMenuItems()
{

	_finite->Check(_gameSettings.isFinite);
	_toroidal->Check(!_gameSettings.isFinite);
	_withSeedRandomize->Check(_gameSettings.isSeeded);
	_randomize->Check(!_gameSettings.isSeeded);
	_gameSettings.SaveData();
}

void MainWindow::PopulateMatrix()
{
	srand(time(NULL));
	
	for (int i = 0; i < _randomMatrix.size(); i++)
	{
		for (int j = 0; j < _randomMatrix[i].size(); j++)
		{
			int num = rand();
			if (num % 2 == 0)
			{
				_randomMatrix[i][j] = true;
			}
			else 
			{
				_randomMatrix[i][j] = false;
			}
			_gameBoard[i][j] = _randomMatrix[i][j];

		}
	}
}

void MainWindow::PopulateSeededMatrix()
{
	_gameSettings.userSeed = wxGetNumberFromUser("Enter a number to seed the board:", "", "Seed Value", _gameSettings.userSeed, 0, 500, this, wxPoint(20,20));
	srand(_gameSettings.userSeed);

	for (int i = 0; i < _randomMatrix.size(); i++)
	{
		for (int j = 0; j < _randomMatrix[i].size(); j++)
		{
			int num = rand();
			if (num % 2 == 0)
			{
				_randomMatrix[i][j] = true;
			}
			else
			{
				_randomMatrix[i][j] = false;
			}
			_gameBoard[i][j] = _randomMatrix[i][j];
		}
	}

}





