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

#include "sale_frame.h"
#include "globals.h"
#include "config.h"
#include "sp_ctrl_panel.h"
#include "sp_total_panel.h"
#include "sp_item_grid.h"
#include "item_lookup_dialog.h"
// the event tables connect the wxWindows events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.
BEGIN_EVENT_TABLE(sale_frame, wxFrame)
        EVT_MENU( File_Quit,  sale_frame::on_abort )
        EVT_MENU( Help_About, sale_frame::on_about )
	EVT_CLOSE( sale_frame::on_close )
	EVT_MENU( NEW_SALE, sale_frame::new_sale )
	EVT_MENU( ADD_ITEM, sale_frame::add_item )
END_EVENT_TABLE();




// frame constructor
sale_frame::sale_frame( control_frame *parent ) :
	wxFrame( parent , -1, PACKAGE, wxDefaultPosition, wxSize(600, 700) ),
	parent_(parent)
{
	// create a menu bar
        wxMenu *menu_file = new wxMenu;
        menu_file->Append( File_Quit, "A&bort\tAlt-A", "Abort Sale");

	wxMenu *menu_ops = new wxMenu;
	menu_ops->Append( NEW_SALE, "&New Sale\tF8", "Ring New Sale");
	menu_ops->Append( ADD_ITEM, "&Add Item\tF9", "Add Item");

	wxMenu *menu_about = new wxMenu;
        menu_about->Append( Help_About, "&About...\tCtrl-A", "Show Program Credits");

        // now append the freshly created menu to the menu bar...
        wxMenuBar *menu_bar = new wxMenuBar;
        menu_bar->Append(menu_file, "&File");
        menu_bar->Append(menu_ops, "&Operations");
        menu_bar->Append(menu_about, "&Help");

        // ... and attach this menu bar to the frame
        SetMenuBar(menu_bar);

	ctrl_panel_ = new sp_ctrl_panel( this,CTRL_PANEL );

	wxLayoutConstraints *c = new wxLayoutConstraints;
	c->top.SameAs(this, wxTop );
	c->right.SameAs(this,wxRight);
	c->width.PercentOf(this,wxWidth,50);
	c->height.Absolute( 300 );
	ctrl_panel_->SetConstraints(c);

	total_panel_ = new sp_total_panel( this,TOTAL_PANEL );
	c = new wxLayoutConstraints;
	c->top.SameAs(this, wxTop );
	c->left.SameAs(this,wxLeft);
	c->width.PercentOf(this,wxWidth,50);
	c->height.Absolute( 300 );
	total_panel_->SetConstraints(c);

	item_grid_ = new sp_item_grid( this,ITEM_GRID );
	c = new wxLayoutConstraints;
	c->top.SameAs(total_panel_, wxBottom );
	c->left.SameAs(this,wxLeft);
	c->right.SameAs(this,wxRight);
	c->bottom.SameAs(this,wxBottom);
	item_grid_->SetConstraints(c);


	this->SetAutoLayout( TRUE );
}

void sale_frame::on_abort(wxCommandEvent& WXUNUSED(event))
{
	this->Close(TRUE);
}

void sale_frame::on_close(wxCommandEvent& WXUNUSED(event))
{
	parent_->Show(true);
	this->Destroy();
}



void sale_frame::on_about(wxCommandEvent& WXUNUSED(event))
{
	wxMessageBox(_T("EZPOS Program\n© 2002 Alliance Medical.\nCreated by Nathan Stitt"),
		     _T("About Program"), wxOK | wxICON_INFORMATION, this);
}


void
sale_frame::new_sale(){
	total_panel_->zero_out();
	item_grid_->clear();
	this->add_item();
}

void
sale_frame::add_item(){
	item_lookup_dialog *dialog = new item_lookup_dialog( this );
	dialog->ShowModal();
	boost::shared_ptr<item> item = dialog->get_item();
	delete dialog;
	if ( item.get() ) {
		std::cout << "OK\n";
		item_grid_->add_item( item );
		item_grid_->SetFocus();
	} else {
		std::cout << "Not OK\n";
	}
}
