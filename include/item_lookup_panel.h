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

#include "tables/item_codes.h"
#include "tmplsql/tmplsql.h"


class item_lookup_dialog;
class item_lookup_text_ctrl;
class item_lookup_list_ctrl;

class item_lookup_panel : public wxPanel {
public:
	item_lookup_panel( item_lookup_dialog *parent );
	void select();
	void refresh();
	void select_list();
	void select_text_entry();
	void list_selected( long index );
	int get_item_id();
private:
	enum {
		Item_Ctrl,
	};

	// various database fields used
	typedef boost::tuple<
		tmplsql::tables::item_codes::item<>
	> tuple_type;

	tmplsql::recordset<tuple_type> rs;

	item_lookup_dialog *parent_;
	item_lookup_text_ctrl *item_ctrl_;
	item_lookup_list_ctrl *list_ctrl_;
	int item_id_;

	bool select_current();
	//	DECLARE_EVENT_TABLE();
};




#endif // _ITEM_LOOKUP_PANEL_H_
