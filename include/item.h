/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public  
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of   
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this software; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */


#ifndef _ITEM_H_
#define _ITEM_H_

#include "tables/items.h"
#include "tmplsql/recordset.h"

class item {
public:
	item( int id );

	std::string get_item();

	std::string get_desc();
	bool set_desc( const std::string& desc );

	int get_onhand();
	bool set_onhand( int onhand );

	std::string get_um();
	bool set_um( const std::string& um );

	bool get_inactive();
	bool set_inactive( bool status );

	double get_price();
		
private:
	
	// various database fields used
	typedef boost::tuple<
		tmplsql::tables::items::description<>,
		tmplsql::tables::items::onhand<>,
		tmplsql::tables::items::um<>,
		tmplsql::tables::items::inactive<>,
		tmplsql::tables::items::price<>,
	        tmplsql::tables::items::item<>
	> tuple_type;
	tmplsql::tables::items::id<> where_;
	tmplsql::recordset<tuple_type> rs;

	int id_;
};



#endif // _ITEM_H_



