/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "sale_frame.h"



class sp_ctrl_panel : public wxPanel {
public:
	sp_ctrl_panel( sale_frame *parent,int id );


private:
	void new_sale(wxCommandEvent& WXUNUSED(event));
	void add_item(wxCommandEvent& WXUNUSED(event));
	void finalize_sale(wxCommandEvent& WXUNUSED(event));
	void open_drawer(wxCommandEvent& WXUNUSED(event));
	void on_key(wxKeyEvent& event);
	sale_frame *parent_;
	wxButton *add_item_;
	wxButton *new_sale_;
	wxButton *finalize_sale_;
	wxButton *open_drawer_;
	enum {
		NEW_SALE,
		ADD_ITEM,
		FINALIZE_SALE,
		OPEN_DRAWER,
	};
	DECLARE_EVENT_TABLE();
};
