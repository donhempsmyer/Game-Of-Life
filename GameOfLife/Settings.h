#include <fstream>

#include "wx/wx.h"
#include "DrawingPanel.h"
#pragma once



struct settingsStruct
{

	int gridSize = 15;
	int msInterval = 50;
	int userSeed = 0;
	int generationCount = 0;
	int livingCellCount = 0;
	bool isFinite = true;
	bool showNeighbors = false;
	bool isSeeded = false;
	bool hideGrid = false;
	bool tenByTen = false;
	bool showHUD = false;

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

	void SaveData()
	{
		std::ofstream file("settings.bin", std::ios::out | std::ios::binary);
		file.write((char*)this, sizeof(settingsStruct));
		file.close();
	}
	void LoadData()
	{
		std::ifstream file("settings.bin", std::ios::binary | std::ios::in);
		file.read((char*)this, sizeof(settingsStruct));
		file.close();
	}

	void ResetSettings()
	{
		gridSize = 15;
		msInterval = 50;
		userSeed = 0;
		generationCount = 0;
		livingCellCount = 0;
		isFinite = true;
		showNeighbors = false;
		isSeeded = false;
		hideGrid = false;
		tenByTen = false;
		showHUD = false;

		SetLivingColor(*wxLIGHT_GREY);
		SetDeadColor(*wxWHITE);

		SaveData();
		

	}


};