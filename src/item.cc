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

#include "item.h"
#include "tmplsql/rdms.h"
#include <iomanip>
#include <sstream>
#include <iostream>
#include "wx/wx.h"
item::item( int id ) :
	id_ ( id ),
	qty( 0 ),
	is_set_(false)
{
	this->set_id( id );
}



item::item() :
	qty( 0 ),
	is_set_(false)
{ }

bool
item::is_set() const{
	return is_set_;
}

int
item::get_id(){
	return id_;
}
bool
item::set_id( int id ){
	tmplsql::handle h;
	*h << "select code,descrip,onhand,um,price from items where id=" << id;
	bool ret_val = false;
	tmplsql::rdms::result_set rs = (*h).select();
	tmplsql::rdms::result_set::rows_iterator row = rs.begin();
	if ( row != rs.end() ){
		code = row[0];
		descrip = row[1];
		onhand = row[2];
		um=row[3];
		// 		char *temp;
	
// 		std::stringstream ss;
// 		ss.setf( std::ios::fixed, std::ios::floatfield);
// 		ss << std::setprecision(2) << strtod(row[4],&temp);

		price = strtod(row[4],NULL);

		is_set_ = ret_val = true;
	} else {
		wxString msg;
		msg << "Unable to find item id # " << id << " with qty greater than 0\n";
		wxMessageBox(msg, "Bad Database ID!", wxICON_ERROR | wxOK);
	}
	return ret_val;
}
