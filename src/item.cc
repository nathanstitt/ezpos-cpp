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

item::item( int id ) :
	rs( tmplsql::tables::items() ),
	id_ ( id )
{
	where_.set( id_ );
	rs.exec( &where_ );
	assert ( rs.size() );
}

std::string
item::get_desc(){
	return rs.front()->field<0>()->get();
}
bool
item::set_desc( const std::string& desc ){
	return rs.front()->field<0>()->set( desc );
}


int
item::get_onhand(){
	return rs.front()->field<1>()->get();
}
bool
item::set_onhand( int onhand ){
	return rs.front()->field<1>()->set( onhand );
}


std::string
item::get_um(){
	return rs.front()->field<2>()->get();
}
bool
item::set_um( const std::string& um ){
	return rs.front()->field<2>()->set( um );
}


bool
item::get_inactive(){
	return rs.front()->field<3>()->get();
}
bool
item::set_inactive( bool status ){
	return rs.front()->field<3>()->set( status );
}

double
item::get_price(){
	return rs.front()->field<4>()->get();
}


std::string
item::get_item(){
	return rs.front()->field<5>()->get();
}
