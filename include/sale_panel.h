/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "wx/wx.h"
#include <wx/panel.h>

#include "tables/item_codes.h"
#include "tmplsql/tmplsql.h"


class item_lookup_panel;

class sale_panel : public wxPanel {
public:
	sale_panel( sale_frame *parent );
private:


	item_lookup_panel *item_lookup_panel_;
	sale_frame *parent_;
	//	DECLARE_EVENT_TABLE();
};
