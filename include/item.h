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

#include "wx/string.h"

struct item {
public:
	item( int id );
	item();
	bool set_id( int id );
	bool is_set() const;
	int get_id();
	wxString code;
	wxString descrip;
	wxString onhand;
	wxString um;
	wxString qty;
	wxString price;
private:
	int id_;
	bool is_set_;
};

#endif // _ITEM_H_



