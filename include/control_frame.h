/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _CONTROL_FRAME_H_
#define _CONTROL_FRAME_H_

#include "wx/wx.h"
#include "wx/frame.h"
#include "control_panel.h"

class control_panel;
// Define a new frame type: this is going to be our control frame
class control_frame : public wxFrame {
public:
	control_frame();

	// event handlers (these functions should _not_ be virtual)
	void on_quit(wxCommandEvent& event); 
	void on_about(wxCommandEvent& event);
	void on_ring_sale(wxCommandEvent& event);
private:
	control_panel *panel;
	enum {
	// menu items
		Help_About = 100,
		File_Ring_Sale,
		File_Quit,
	};
	// any class wishing to process wxWindows events must use this macro
	DECLARE_EVENT_TABLE();
};





#endif // _CONTROL_FRAME_H_
