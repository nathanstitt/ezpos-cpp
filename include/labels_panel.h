/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _LOAD_INVENTORY_PANEL_H_
#define _LOAD_INVENTORY_PANEL_H_

#include "wx/wx.h"
#include <list>
#include "item.h"

class load_inventory_frame;
class item_ctrl;
class load_inventory_panel : public wxPanel {
	friend class item_ctrl;
public:
	load_inventory_panel( load_inventory_frame *parent );

private:
	void process();
	void on_add_print( wxCommandEvent& event );
	void on_force_print( wxCommandEvent& event );
	void print();
	void update_display();
	void print_header( FILE *f );
	void print_footer( FILE *f );
	load_inventory_frame *parent_;
	item_ctrl *item_input_;
	wxButton *add_print_;
	wxButton *force_print_;
	wxStaticText *label_count_;

	std::list< item > items_awaiting_print_;
	enum {
		Button_Add_Print,
		Button_Force_Print,

	};
	DECLARE_EVENT_TABLE();

};

#endif // _LOAD_INVENTORY_PANEL_H_
