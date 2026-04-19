
#include "MainWindow.h"
#include "play.xpm"
#include "pause.xpm"
#include "next.xpm"
#include "trash.xpm"
#include "SettingsDialog.h"
#include "wx/numdlg.h"
#include "wx/filedlg.h"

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
EVT_MENU(30008, MainWindow::OnSettingsResetClick)
EVT_MENU(30009, MainWindow::OnImportClick)
EVT_MENU(wxID_SAVE, MainWindow::OnSaveClick)
EVT_MENU(wxID_OPEN, MainWindow::OnOpenClick)
EVT_MENU(wxID_SAVEAS, MainWindow::OnSaveAsClick)
EVT_MENU(wxID_NEW, MainWindow::OnNewClick)
EVT_MENU(wxID_EXIT, MainWindow::OnExitClick)
EVT_MENU(30003, MainWindow::OnFiniteClick)
EVT_MENU(30004, MainWindow::OnToroidalClick)
EVT_MENU(30010, MainWindow::OnShowGridClick)
EVT_MENU(30011, MainWindow::OnShowTenByTenClick)
EVT_MENU(30012, MainWindow::OnShowHUDClick)
EVT_MENU(30005, MainWindow::OnShowNeighborClick)
EVT_MENU(30006, MainWindow::OnRandomizeClick)
EVT_MENU(30007, MainWindow::OnSeededRandomClick)


EVT_SIZE(MainWindow::OnSizeChanged)

wxEND_EVENT_TABLE()

//Game of Life

MainWindow::MainWindow() : wxFrame(_drawPanel, wxID_ANY, "Game Of Life", wxPoint(0, 0), wxSize(700, 700)) 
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
	_fileMenu->Append(wxID_NEW);
	_fileMenu->Append(wxID_OPEN);
	_fileMenu->Append(wxID_SAVE);
	_fileMenu->Append(wxID_SAVEAS);
	_fileMenu->Append(30009, "Import");
	_fileMenu->Append(30001, "Settings");
	_fileMenu->Append(30008, "Reset Settings");
	_fileMenu->Append(wxID_EXIT);
	_menu->Append(_fileMenu, "File");

	wxMenu* _viewMenu = new wxMenu();
	wxMenu* _optionMenu = new wxMenu();
	_finite = new wxMenuItem(_viewMenu, 30003, "Finite", "", wxITEM_CHECK);
	_finite->SetCheckable(true);
	_viewMenu->Append(_finite);
	_toroidal = new wxMenuItem(_viewMenu, 30004, "Toroidal", "", wxITEM_CHECK);
	_toroidal->SetCheckable(true);
	_viewMenu->Append(_toroidal);
	_hideGrid = new wxMenuItem(_viewMenu, 30010, "Hide Grid Lines", "", wxITEM_CHECK);
	_hideGrid->SetCheckable(true);
	_viewMenu->Append(_hideGrid);
	_showTenByTen = new wxMenuItem(_viewMenu, 30011, "Show Thickened 10x10 Grid", "", wxITEM_CHECK);
	_showTenByTen->SetCheckable(true);
	_viewMenu->Append(_showTenByTen);
	_showHUD = new wxMenuItem(_viewMenu, 30012, "Show HUD", "", wxITEM_CHECK);
	_showHUD->SetCheckable(true);
	_viewMenu->Append(_showHUD);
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

	RefreshMenuItems();
	_gameSettings.LoadData();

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
	SetStatusText("Generations: " + std::to_string(_gameSettings.generationCount), 1);
	SetStatusText("Living Cells: " + std::to_string(_gameSettings.livingCellCount), 2);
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
	_timer->Stop();
	NextGeneration();
}

void MainWindow::OnTrashButtonClick(wxCommandEvent& event)
{
	_timer->Stop();
	ClearBoard();
}

int MainWindow::LivingNeighborCount(int _column, int _row)
{
	int livingCount = 0;

	if (_gameSettings.isFinite == true)
	{
		for (int i = (_row - 1); (i < (_row + 2)); i++)
		{
			if (i < 0 || i >= _gameSettings.gridSize)
			{
				continue;
			}
			for (int j = (_column - 1); j < (_column + 2); j++)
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
	else if (_gameSettings.isFinite == false)
	{
		bool rowTor = false;
		bool colTor = false;
		int rowToroid = -1;
		int colToroid = -1;
		for (int i = (_row - 1); (i < (_row + 2)); i++)
		{
			if (i == -1)
			{
				rowTor = true;
				rowToroid = _gameSettings.gridSize-1;
				continue;
			}
			if (i == _gameSettings.gridSize)
			{
				rowTor = true;
				rowToroid = 0;
			}
			for (int j = (_column - 1); j < (_column + 2); j++)
			{
				if (j == -1)
				{
					colTor = true;
					colToroid = _gameSettings.gridSize - 1;
					continue;
				}
				if (j == _gameSettings.gridSize)
				{
					colTor = true;
					colToroid = 0;
					
				}
				if ((j == _column) && (i == _row))
				{
					continue;
				}
				if ((i <= _gameSettings.gridSize -1) && (j <= _gameSettings.gridSize -1))
				{
					if (_gameBoard[j][i] == true)
					{
						livingCount++;
					}
					continue;
				}
				else if (colTor == true && rowTor == true)
				{
					if (_gameBoard[colToroid][rowToroid] == true)
					{
						livingCount++;
					}
					continue;
				}
				else if (rowTor == true) 
				{
					if (_gameBoard[j][rowToroid] == true)
					{
						livingCount++;
					}
					continue;
				}
				else if (colTor == true)
				{
					if (_gameBoard[colToroid][i] == true)
					{
						livingCount++;
					}
					continue;
				}
			
			}

		}
		return livingCount;
	}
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

	_gameSettings.livingCellCount = 0;

	for (int rows = 0; rows < _gameBoard.size(); rows++)
	{
		for (int columns = 0; columns < _gameBoard.size(); columns++)
		{
			if (_sandBox[columns][rows] == true)
			{
				_gameSettings.livingCellCount++;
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

	_gameSettings.generationCount++;
	UpdateStatusBar();
	_drawPanel->Refresh();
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

	for (int i = 0; i < _neighborCountVector.size(); i++)
	{
		for (int j = 0; j < _neighborCountVector[i].size(); j++)
		{
			_neighborCountVector[j][i] = 0;
		}
	}

	_gameSettings.livingCellCount = 0;
	_gameSettings.generationCount = 0;
	UpdateStatusBar();
	_drawPanel->Refresh();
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

void MainWindow::OnSettingsResetClick(wxCommandEvent& event)
{
	_gameSettings.ResetSettings();
	Refresh();
}

void MainWindow::OnImportClick(wxCommandEvent& event)
{
	wxFileDialog fileDialog(this, "Import a Game of Life Board", wxEmptyString, wxEmptyString, "Game of Life Files (*.cells) | *.cells", wxFD_OPEN);
	if (fileDialog.ShowModal() == wxID_CANCEL)
	{
		return;
	}

	for (int i = 0; i < _randomMatrix.size(); i++)
	{
		_randomMatrix[i].clear();
		_randomMatrix.resize(0);
	}
	_randomMatrix.clear();
	_randomMatrix.resize(0);

	std::ifstream _importFile;
	int index = 0;
	_importFile.open((std::string)fileDialog.GetFilename());
	if (_importFile.is_open())
	{

		while (!_importFile.eof())
		{
			std::getline(_importFile, _buffer);
			if (_buffer.size() == 0)
			{
				break;
			}
			if (_randomMatrix.size() == 0)
			{
				_randomMatrix.resize(_buffer.size());
			}
			_randomMatrix[index].resize(_buffer.size());
			for (int i = 0; i < _buffer.size(); i++)
			{
				if (_buffer[i] == '*')
				{
					_randomMatrix[index][i] = true;
				}
				else
				{
					_randomMatrix[index][i] = false;
				}
			}
			index++;
		}

		_importFile.close();
	}


	InitializeGrid();

	for (int i = 0; i < _randomMatrix.size(); i++)
	{
		for (int j = 0; j < _randomMatrix[i].size(); j++)
		{
			_gameBoard[i][j] = _randomMatrix[i][j];
		}
	}
	_drawPanel->Refresh();
	_gameSettings.SaveData();
	Refresh();


	event.Skip();
}

void MainWindow::OnSaveClick(wxCommandEvent& event)
{
	if (_loadedFileName.empty())
	{
		wxFileDialog fileDialog(this, "Save Game of Life File", wxEmptyString, wxEmptyString, "Game of Life Files (*.cells) | *.cells", wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
		if (fileDialog.ShowModal() == wxID_CANCEL)
		{
			return;
		}

		std::ofstream fileStream;
		fileStream.open((std::string)fileDialog.GetFilename());
		if (fileStream.is_open())
		{
			for (int i = 0; i < _randomMatrix.size(); i++)
			{
				for (int j = 0; j < _randomMatrix[i].size(); j++)
				{
					if (_randomMatrix[i][j])
					{
						fileStream << '*';
					}
					else
					{
						fileStream << '.';
					}
				}
				fileStream << '\n';
			}

			fileStream.close();
		}
	}
	else
	{
		std::ofstream _loadedFile;
		_loadedFile.open(_loadedFileName);

		if (_loadedFile.is_open())
		{
			for (int i = 0; i < _randomMatrix.size(); i++)
			{
				for (int j = 0; j < _randomMatrix[i].size(); j++)
				{
					if (_randomMatrix[i][j])
					{
						_loadedFile << '*';
					}
					else
					{
						_loadedFile << '.';
					}
				}
				_loadedFile << '\n';
			}

			_loadedFile.close();
		}
	}

	event.Skip();
}

void MainWindow::OnOpenClick(wxCommandEvent& event)
{
	wxFileDialog fileDialog(this, "Open Game of Life File", wxEmptyString, wxEmptyString, "Game of Life Files (*.cells) | *.cells", wxFD_OPEN);
	if (fileDialog.ShowModal() == wxID_CANCEL)
	{
		return;
	}

	for (int i = 0; i < _randomMatrix.size(); i++)
	{
		_randomMatrix[i].clear();
		_randomMatrix.resize(0);
	}
	_randomMatrix.clear();
	_randomMatrix.resize(0);

	std::ifstream _loadedFile;
	int index = 0;
	_loadedFileName = (std::string)fileDialog.GetFilename();
	_loadedFile.open(_loadedFileName);
	if (_loadedFile.is_open())
	{
		
		while (!_loadedFile.eof())
		{
			std::getline(_loadedFile, _buffer);
			if (_buffer.size() == 0)
			{
				break;
			}
			if (_randomMatrix.size() == 0)
			{
				_randomMatrix.resize(_buffer.size());
			}
			_randomMatrix[index].resize(_buffer.size());
			for (int i = 0; i < _buffer.size(); i++)
			{
				if (_buffer[i] == '*')
				{
					_randomMatrix[index][i] = true;
				}
				else
				{
					_randomMatrix[index][i] = false;
				}
			}
			index++;
		} 

		_loadedFile.close();
	}

	_gameSettings.SetGridSize(_randomMatrix.size());

	InitializeGrid();

	for (int i = 0; i < _randomMatrix.size(); i++)
	{
		for (int j = 0; j < _randomMatrix[i].size(); j++)
		{
			_gameBoard[i][j] = _randomMatrix[i][j];
		}
	}
	_drawPanel->Refresh();
	_gameSettings.SaveData();
	Refresh();


	event.Skip();
}

void MainWindow::OnNewClick(wxCommandEvent& event)
{
	ClearBoard();
	_loadedFileName = "";
	_drawPanel->Refresh();
	Refresh();
}

void MainWindow::OnSaveAsClick(wxCommandEvent& event)
{
	wxFileDialog fileDialog(this, "Save Game of Life File", wxEmptyString, wxEmptyString, "Game of Life Files (*.cells) | *.cells", wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
	if (fileDialog.ShowModal() == wxID_CANCEL)
	{
		return;
	}

	std::ofstream fileStream;
	fileStream.open((std::string)fileDialog.GetFilename());
	if (fileStream.is_open())
	{
		for (int i = 0; i < _randomMatrix.size(); i++)
		{
			for (int j = 0; j < _randomMatrix[i].size(); j++)
			{
				if (_randomMatrix[i][j])
				{
					fileStream << '*';
				}
				else
				{
					fileStream << '.';
				}
			}
			fileStream << '\n';
		}

		fileStream.close();
	}

	event.Skip();
}

void MainWindow::OnExitClick(wxCommandEvent& event)
{
	MainWindow::Close();
}

void MainWindow::OnFiniteClick(wxCommandEvent& event)
{
	_gameSettings.isFinite = true;
	RefreshMenuItems();
	Refresh();
	event.Skip();
}

void MainWindow::OnToroidalClick(wxCommandEvent& event)
{
	_gameSettings.isFinite = false;
	RefreshMenuItems();
	Refresh();
	event.Skip();
}

void MainWindow::OnShowGridClick(wxCommandEvent& event)
{
	if (_gameSettings.hideGrid == false)
	{
		_gameSettings.hideGrid = true;
	}
	else if (_gameSettings.hideGrid == true)
	{
		_gameSettings.hideGrid = false;
	}

	RefreshMenuItems();
	Refresh();
	event.Skip();

}

void MainWindow::OnShowTenByTenClick(wxCommandEvent& event)
{
	if (_gameSettings.tenByTen == false)
	{
		_gameSettings.tenByTen = true;
	}
	else if (_gameSettings.tenByTen == true)
	{
		_gameSettings.tenByTen = false;
	}

	RefreshMenuItems();
	Refresh();
	event.Skip();
}

void MainWindow::OnShowHUDClick(wxCommandEvent& event)
{
	if (_gameSettings.showHUD == false)
	{
		_gameSettings.showHUD = true;
	}
	else if (_gameSettings.showHUD == true)
	{
		_gameSettings.showHUD = false;
	}

	RefreshMenuItems();
	Refresh();
	event.Skip();
}

void MainWindow::OnShowNeighborClick(wxCommandEvent& event)
{
	if (_gameSettings.showNeighbors == true)
	{
		_gameSettings.showNeighbors == false;
	}
	else if (_gameSettings.showNeighbors == false)
	{
		_gameSettings.showNeighbors = true;
		_neighborCountVector.resize(_gameSettings.GetGridSize());
		for (int i = 0; i < _neighborCountVector.size(); i++)
		{
			_neighborCountVector[i].resize(_gameSettings.GetGridSize());
		}

		for (int i = 0; i < _neighborCountVector.size(); i++)
		{
			for (int j = 0; j < _neighborCountVector[i].size(); j++)
			{
				_neighborCountVector[j][i] = LivingNeighborCount(j, i);

			}
		}
	}
	

	_drawPanel->Refresh();

	RefreshMenuItems();
	_gameSettings.SaveData();
	event.Skip();
}

void MainWindow::OnRandomizeClick(wxCommandEvent& event)
{
	_gameSettings.isSeeded = false;
	_randomMatrix.resize(_gameSettings.GetGridSize());
	for (int i = 0; i < _randomMatrix.size(); i++)
	{
		_randomMatrix[i].resize(_gameSettings.GetGridSize());
	}

	PopulateMatrix();
	RefreshMenuItems();
	_drawPanel->Refresh();
	Refresh();
}

void MainWindow::OnSeededRandomClick(wxCommandEvent& event)
{
	_gameSettings.isSeeded = true;
	_randomMatrix.resize(_gameSettings.GetGridSize());
	for (int i = 0; i < _randomMatrix.size(); i++)
	{
		_randomMatrix[i].resize(_gameSettings.GetGridSize());
	}

	PopulateSeededMatrix();
	RefreshMenuItems();
	_drawPanel->Refresh();
	Refresh();

}

void MainWindow::RefreshMenuItems()
{

	_finite->Check(_gameSettings.isFinite);
	_toroidal->Check(!_gameSettings.isFinite);
	_showNeighborCount->Check(_gameSettings.showNeighbors);
	_showTenByTen->Check(_gameSettings.tenByTen);
	_showHUD->Check(_gameSettings.showHUD);
	_hideGrid->Check(_gameSettings.hideGrid);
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

			if (_gameSettings.showNeighbors == true)
			{
				RefreshNeighbors();
			}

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

			if (_gameSettings.showNeighbors == true)
			{
				RefreshNeighbors();
			}
		}
	}

}

void MainWindow::RefreshNeighbors()
{


	_neighborCountVector.resize(_gameSettings.GetGridSize());
	for (int i = 0; i < _neighborCountVector.size(); i++)
	{
		_neighborCountVector[i].resize(_gameSettings.GetGridSize());
	}

	for (int i = 0; i < _neighborCountVector.size(); i++)
	{
		for (int j = 0; j < _neighborCountVector[i].size(); j++)
		{
			_neighborCountVector[j][i] = LivingNeighborCount(j, i);

		}
	}
	_drawPanel->Refresh();
	Refresh();
}





