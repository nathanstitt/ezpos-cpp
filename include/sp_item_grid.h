/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "sale_frame.h"
#include "item.h"
#include "wx/grid.h"

#include <vector>
#include <list>

class pv_item_grid;
class cell_editor;
class sp_item_grid : public wxPanel {
	friend class cell_editor;
public:
	typedef std::list< item > items_t;
	double total();
	sp_item_grid( sale_frame *parent,int id );
	void add_item( const item& item );
	void add_item();
	void clear();
	int num_items();
	items_t get_items();
	void update_total();
private:

	sale_frame *parent_;
	pv_item_grid *grid_;



};
