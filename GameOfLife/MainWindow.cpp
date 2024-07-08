#include "MainWindow.h"

MainWindow::MainWindow() : wxFrame(_drawPanel, wxID_ANY, "Game Of Life", wxPoint(0, 0), wxSize(200, 200)) 
{
	_drawPanel = new DrawingPanel(this, wxSize(100,100));
	_sizer = new wxBoxSizer(wxVERTICAL);
	_sizer->Add(_drawPanel, 1, wxEXPAND | wxALL);
	Bind(wxEVT_SIZE, &MainWindow::OnSizeChanged, this);
	SetSizer(_sizer);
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

