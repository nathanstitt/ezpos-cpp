/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Alliance Medical. Created by Nathan Stitt  
 */

#ifndef _LOAD_INVENTORY_H_
#define _LOAD_INVENTORY_H_

#include "wx/wx.h"
#include "wx/frame.h"

class control_frame;
class load_inventory_panel;

// Define a new frame type: this is going to be our main frame
class load_inventory_frame : public wxFrame {
public:
	// ctor(s)
	load_inventory_frame( control_frame *parent );
	void on_quit(wxCommandEvent& event); 
	void on_import(wxCommandEvent& event); 
	void on_close(wxCloseEvent& event);
private:
	control_frame *parent_;
	load_inventory_panel *panel_;
	enum {
		Inv_File_Quit,
		Inv_File_Import,

	};
	// any class wishing to process wxWindows events must use this macro
	DECLARE_EVENT_TABLE();
};





#endif // _LOAD_INVENTORY_H_
