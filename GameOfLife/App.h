#include "wx/wx.h"

#pragma once

class App : public wxApp
{
private:

public:
	App();
	~App();
	virtual bool OnInit();
};

