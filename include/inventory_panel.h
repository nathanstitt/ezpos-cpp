/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _INVENTORY_PANEL_H_
#define _INVENTORY_PANEL_H_


#include <list>
#include "item.h"

#include <wx/wx.h>
#include <wx/grid.h>
#include <wx/thread.h>

class inventory_frame;
class inv_item_grid;
class inventory_panel : public wxPanel {

public:
	inventory_panel( inventory_frame *parent );
	void sync_row( int row );
	int find( const wxString& item );
	int find();
private:
	int add_item( const wxString& qty, const wxString& code, const wxString& descrip, const wxString& um, const wxString& price );
	void fillself();
	inv_item_grid *grid_;
	inventory_frame *parent_;
	wxMutex mutex_;

};

#endif // _INVENTORY_PANEL_H_
