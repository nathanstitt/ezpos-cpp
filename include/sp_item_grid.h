/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "sale_frame.h"
#include "item.h"
#include "wx/grid.h"
#include <boost/shared_ptr.hpp>
#include <list>

class pv_item_grid;
class cell_editor;
class sp_item_grid : public wxPanel {
	friend class cell_editor;
public:
	sp_item_grid( sale_frame *parent,int id );

	void add_item( boost::shared_ptr<item> item );
	void clear();

private:
	void increment(double dif );
	sale_frame *parent_;
	pv_item_grid *grid_;
	typedef std::list< boost::shared_ptr<item> > items_t;
	items_t items_;

};
