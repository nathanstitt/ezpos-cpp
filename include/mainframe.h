/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Alliance Medical. Created by Nathan Stitt  
 */

#ifndef _MAINFRAME_H_
#define _MAINFRAME_H_

#include "wx/wx.h"
#include "wx/frame.h"

// Define a new frame type: this is going to be our main frame
class mainframe : public wxFrame {
public:
	// ctor(s)
	mainframe(const wxString& title);

	// event handlers (these functions should _not_ be virtual)
	void OnQuit(wxCommandEvent& event);
	void OnAbout(wxCommandEvent& event);

private:
	

	// any class wishing to process wxWindows events must use this macro
	DECLARE_EVENT_TABLE();
};





#endif // _MAINFRAME_H_
