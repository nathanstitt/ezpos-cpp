/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _ITEM_LOOKUP_PANEL_H_
#define _ITEM_LOOKUP_PANEL_H_

#include "item_lookup_dialog.h"
#include "wx/wx.h"
#include <wx/panel.h>
#include "tmplsql/handle.h"




class item_lookup_dialog;
class item_lookup_text_ctrl;
class item_lookup_list_ctrl;

class item_lookup_panel : public wxPanel {
public:
	item_lookup_panel( item_lookup_dialog *parent,wxString message = "" );
	void select();
	void refresh();
	void select_list();
	void select_text_entry();
	void list_selected( long index );
	int get_item_id();
	void close();
private:
	enum {
		Item_Ctrl,
	};

	item_lookup_dialog *parent_;
	item_lookup_text_ctrl *item_ctrl_;
	item_lookup_list_ctrl *list_ctrl_;
	int item_id_;


	//	DECLARE_EVENT_TABLE();
};




#endif // _ITEM_LOOKUP_PANEL_H_
