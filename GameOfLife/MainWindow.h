#include "wx/wx.h"
#include "DrawingPanel.h"
#include "Settings.h"

#pragma once

class MainWindow :  public wxFrame
{
public:


	wxStatusBar* _windowStatusBar = nullptr;
	wxToolBar* _windowToolBar = nullptr;
	wxTimer* _timer = nullptr;
	settingsStruct _gameSettings;
	wxMenuBar* _menu = nullptr;
	wxMenu* _fileMenu = nullptr;
	wxMenu* _viewMenu = nullptr;
	wxMenu* _optionMenu = nullptr;
	wxMenuItem* _finite = nullptr;
	wxMenuItem* _toroidal = nullptr;
	wxMenuItem* _hideGrid = nullptr;
	wxMenuItem* _showTenByTen = nullptr;
	wxMenuItem* _showHUD = nullptr;
	wxMenuItem* _showNeighborCount = nullptr;
	wxMenuItem* _randomize = nullptr;
	wxMenuItem* _withSeedRandomize = nullptr;

	

	MainWindow();
	~MainWindow();
	void OnSizeChanged(wxSizeEvent& event);
	void OnTimerStart(wxTimerEvent& event);

	void InitializeGrid();
	void UpdateStatusBar();

	void OnPlayButtonClick(wxCommandEvent& event);
	void OnPauseButtonClick(wxCommandEvent& event);
	void OnNextButtonClick(wxCommandEvent& event);
	void OnTrashButtonClick(wxCommandEvent& event);


	int LivingNeighborCount(int _row, int _column);
	void NextGeneration();
	void ClearBoard();

	void OnSettingsClick(wxCommandEvent& event);
	void OnSettingsResetClick(wxCommandEvent& event);
	void OnImportClick(wxCommandEvent& event);
	void OnSaveClick(wxCommandEvent& event);
	void OnOpenClick(wxCommandEvent& event);
	void OnNewClick(wxCommandEvent& event);
	void OnSaveAsClick(wxCommandEvent& event);
	void OnExitClick(wxCommandEvent& event);

	void OnFiniteClick(wxCommandEvent& event);
	void OnToroidalClick(wxCommandEvent& event);
	void OnShowGridClick(wxCommandEvent& event);
	void OnShowTenByTenClick(wxCommandEvent& event);
	void OnShowHUDClick(wxCommandEvent& event);
	void OnShowNeighborClick(wxCommandEvent& event);
	void OnRandomizeClick(wxCommandEvent& event);
	void OnSeededRandomClick(wxCommandEvent& event);

	void RefreshMenuItems();

	void PopulateMatrix();
	void PopulateSeededMatrix();

	void RefreshNeighbors();


	wxDECLARE_EVENT_TABLE();


private:
	DrawingPanel* _drawPanel = nullptr;
	wxBoxSizer* _sizer = nullptr;
	std::vector<std::vector<bool>> _gameBoard;
	std::vector<std::vector<bool>> _sandBox;
	
	int _msFireRate = 50;
	std::vector<std::vector<int>> _neighborCountVector;
	std::vector<std::vector<bool>> _randomMatrix;
	std::string _buffer;
	std::string _loadedFileName;
	
};

