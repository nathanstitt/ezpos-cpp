/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _SALE_FRAME_H_
#define _SALE_FRAME_H_

#include "wx/wx.h"
#include "wx/frame.h"
#include "control_frame.h"

// Define a new frame type: this is going to be our sale frame
class sale_frame : public wxFrame {
public:
	// ctor(s)
	sale_frame( control_frame *parent );

	// event handlers (these functions should _not_ be virtual)
	void on_about(wxCommandEvent& event);
	void on_abort(wxCommandEvent& event);
	void on_close(wxCommandEvent& event);
private:
	control_frame *parent_;

	enum {
	// menu items
		Help_About = 100,
		File_Ring_Sale,
		File_Quit,
	};

	// any class wishing to process wxWindows events must use this macro
	DECLARE_EVENT_TABLE();
};





#endif // _SALE_FRAME_H_
