#include "wx/wx.h"
#include "DrawingPanel.h"
#pragma once



struct settingsStruct
{

	int gridSize = 15;
	int msInterval = 50;


	unsigned int livingRed = 128;
	unsigned int livingBlue = 128;
	unsigned int livingGreen = 128;
	unsigned int livingAlpha = 128;

	unsigned int deadRed = 255;
	unsigned int deadBlue = 255;
	unsigned int deadGreen = 255;
	unsigned int deadAlpha = 255;
	
	void SetGridSize(int _gridSize)
	{
		gridSize = _gridSize;
	}

	int GetGridSize()
	{
		return gridSize;
	}

	void SetLivingColor(wxColor color)
	{
		livingRed = color.GetRed();
		livingGreen = color.GetGreen();
		livingBlue = color.GetBlue();
		livingAlpha = color.GetAlpha();
	}

	wxColor GetLivingColor()
	{
		wxColor color(livingRed, livingGreen, livingBlue, livingAlpha);
		return color;
	}

	void SetDeadColor(wxColor color)
	{
		deadRed = color.GetRed();
		deadGreen = color.GetGreen();
		deadBlue = color.GetBlue();
		deadAlpha = color.GetAlpha();
	}

	wxColor GetDeadColor()
	{
		wxColor color(deadRed, deadGreen, deadBlue, deadAlpha);
		return color;
	}



};