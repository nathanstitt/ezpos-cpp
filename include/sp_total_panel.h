/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "sale_frame.h"



class sp_total_panel : public wxPanel {
public:
	sp_total_panel( sale_frame *parent,int id );
	void set_value( double value );
private:
	void on_key(wxKeyEvent& event);
	sale_frame *parent_;
	wxStaticText *total_;
	DECLARE_EVENT_TABLE();

};
