/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _CONTROL_PANEL_H_
#define _CONTROL_PANEL_H_

#include "control_frame.h"
#include "wx/wx.h"
#include <wx/panel.h>

class control_frame;

class control_panel : public wxPanel {
	friend class control_frame;
public:
	control_panel( control_frame *parent );
private:

	void on_ring_sale(wxCommandEvent& event);
	void on_item_lookup(wxCommandEvent& event);
	void on_load_items(wxCommandEvent& event);
	// IDs for the controls and the menu commands
	enum {
		Button_Ring_Sale,
		Button_Item_Lookup,
		Button_Load,		
	};

	control_frame *parent_;
	wxBitmapButton *ring_sale_;
	wxBitmapButton *box_;
	wxBitmapButton *load_;
	// any class wishing to process wxWindows events must use this macro
	DECLARE_EVENT_TABLE();
};


#endif // _CONTROL_PANEL_H_



