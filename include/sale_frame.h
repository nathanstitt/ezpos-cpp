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
#include <vector>
#include <string>
class sp_ctrl_panel;
class sp_total_panel;
class sp_item_grid;


// Define a new frame type: this is going to be our sale frame
class sale_frame : public wxFrame {
	friend class sp_ctrl_panel;
	friend class sp_total_panel;
	friend class sp_item_grid;
public:
	// ctor(s)
	sale_frame( control_frame *parent );
	void update_total(double value);
	// event handlers (these functions should _not_ be virtual)
	void on_about(wxCommandEvent& event);
	void on_abort(wxCommandEvent& event);
	void on_close(wxCloseEvent& event);
	void open_drawer();
	void new_sale();
	void add_item();
	void finalize_sale();
	~sale_frame();
private:
	void print_recipt( const std::string& sale_id, const wxString& payment_method , double amount_rec);
	std::string save_items( const wxString& payment_method );
	int payment_id( const wxString& payment );
	void on_key(wxKeyEvent& event);
	control_frame *parent_;

	enum {
	// menu items
		Help_About = 100,
		File_Ring_Sale,
		File_Quit,
		NEW_SALE,
		ADD_ITEM,
		CTRL_PANEL,
		TOTAL_PANEL,
		ITEM_GRID,
		FINALIZE_SALE,
		OPEN_DRAWER,t
	};
	sp_ctrl_panel *ctrl_panel_;
	sp_total_panel *total_panel_;
	sp_item_grid *item_grid_;

	// any class wishing to process wxWindows events must use this macro
	DECLARE_EVENT_TABLE();
};





#endif // _SALE_FRAME_H_
