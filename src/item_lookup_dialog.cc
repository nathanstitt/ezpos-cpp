/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "item_lookup_dialog.h"



item_lookup_dialog::item_lookup_dialog( wxWindow *parent , wxString message ) :
	wxDialog(parent,-1,"Enter Item #",wxDefaultPosition,wxSize(400,200) )

{
	panel_ = new item_lookup_panel( this,message );


}


item
item_lookup_dialog::get_item(){
	if ( panel_->get_item_id() ) {
		return item( panel_->get_item_id() );
	} else {
		return item();
	}
}
