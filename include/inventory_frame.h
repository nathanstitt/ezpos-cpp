/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Alliance Medical. Created by Nathan Stitt  
 */

#ifndef _INVENTORY_FRAME_H_
#define _INVENTORY_FRAME_H_

#include "wx/wx.h"
#include "wx/frame.h"

class control_frame;
class inventory_panel;

// Define a new frame type: this is going to be our main frame
class inventory_frame : public wxFrame {
public:
	// ctor(s)
	inventory_frame( control_frame *parent );
	void on_quit(wxCommandEvent& event);
	void on_close(wxCloseEvent& event);
	void on_find(wxCommandEvent& event);
private:
	control_frame *parent_;
	inventory_panel *panel_;
	enum {
		File_Quit,
		Edit_Find,
	};
	// any class wishing to process wxWindows events must use this macro
	DECLARE_EVENT_TABLE();
};





#endif // _INVENTORY_FRAME_H_
