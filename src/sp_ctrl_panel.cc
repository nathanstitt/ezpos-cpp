/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "sp_ctrl_panel.h"



sp_ctrl_panel::sp_ctrl_panel( sale_frame *parent,int id ) :
	wxPanel( parent,id ),
	parent_(parent)
{
	wxLayoutConstraints *c = new wxLayoutConstraints;
	c->centreX.SameAs( this,wxCentreX );
	c->top.SameAs(this, wxTop,20 );
	c->width.PercentOf( this,wxWidth,65 );
	c->height.AsIs();

	new_sale_ = new wxButton(this,NEW_SALE,"New Sale ( F8 )");
	new_sale_->SetConstraints(c);

	c = new wxLayoutConstraints;
	c->centreX.SameAs( this,wxCentreX );
	c->top.SameAs(this, wxTop,60 );
	c->width.PercentOf( this,wxWidth,65 );
	c->height.AsIs();

	add_item_ = new wxButton(this,ADD_ITEM,"Add Item ( F9 )");
	add_item_->SetConstraints(c);


	c = new wxLayoutConstraints;
	c->centreX.SameAs( this,wxCentreX );
	c->top.SameAs(this, wxTop,100 );
	c->width.PercentOf( this,wxWidth,65 );
	c->height.AsIs();

	open_drawer_ = new wxButton(this,OPEN_DRAWER,"Open Drawer ( F11 )");
	open_drawer_->SetConstraints(c);


	c = new wxLayoutConstraints;
	c->centreX.SameAs( this,wxCentreX );
	c->top.SameAs(this, wxTop,140 );
	c->width.PercentOf( this,wxWidth,65 );
	c->height.AsIs();

	finalize_sale_ = new wxButton(this,FINALIZE_SALE,"Finalize Sale ( F12 )");
	finalize_sale_->SetConstraints(c);


	this->SetAutoLayout( TRUE );

}

void
sp_ctrl_panel::new_sale(wxCommandEvent& WXUNUSED(event)){
	parent_->new_sale();
}

void
sp_ctrl_panel::finalize_sale(wxCommandEvent& WXUNUSED(event)){
	parent_->finalize_sale();
}

void
sp_ctrl_panel::add_item(wxCommandEvent& WXUNUSED(event)){
	parent_->add_item();
}


void
sp_ctrl_panel::open_drawer(wxCommandEvent& WXUNUSED(event)){
	parent_->open_drawer();
}

void
sp_ctrl_panel::on_key( wxKeyEvent& event ){
	switch ( event.KeyCode() ) 
		{
		case '~':
			parent_->add_item();
			break;
		default:
			event.Skip();
		}
}


// the event tables connect the wxWindows events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.
BEGIN_EVENT_TABLE(sp_ctrl_panel, wxPanel)
	EVT_BUTTON(NEW_SALE, sp_ctrl_panel::new_sale )
	EVT_BUTTON(ADD_ITEM, sp_ctrl_panel::add_item )
	EVT_BUTTON(FINALIZE_SALE,sp_ctrl_panel::finalize_sale )
	EVT_BUTTON(OPEN_DRAWER,sp_ctrl_panel::open_drawer )
	EVT_KEY_DOWN( sp_ctrl_panel::on_key )
	
END_EVENT_TABLE()


