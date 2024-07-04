#include "MainWindow.h"

MainWindow::MainWindow() : wxFrame(drawPanel, wxID_ANY, "Game Of Life", wxPoint(0, 0), wxSize(200, 200)) 
{
	drawPanel = new DrawingPanel(this);
}

MainWindow::~MainWindow()
{
}

