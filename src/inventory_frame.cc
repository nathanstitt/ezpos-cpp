/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "inventory_frame.h"
#include "inventory_panel.h"
#include "cash_register_icon.xpm"
#include "control_frame.h"
#include <iostream>

inventory_frame::inventory_frame( control_frame *parent ) :
	wxFrame( parent, -1, "Inventory Management", wxDefaultPosition, wxSize(800, 600) ),
	parent_ ( parent )
{
	this->SetIcon(wxIcon(cash_register_icon_xpm));
	// create a menu bar

        wxMenu *menu_file = new wxMenu;
        menu_file->Append( File_Quit, "E&xit\tAlt-X", "Exit Screen");

        wxMenu *menu_edit = new wxMenu;
        menu_edit->Append( Edit_Find, "F&ind\tCtrl-F", "Find");
     

        // now append the freshly created menu to the menu bar...
        wxMenuBar *menu_bar = new wxMenuBar;

        menu_bar->Append(menu_file, "&File");

        menu_bar->Append(menu_edit, "&Edit");

        // ... and attach this menu bar to the frame
        this->SetMenuBar(menu_bar);

	panel_=new inventory_panel( this );
}


void 
inventory_frame::on_quit(wxCommandEvent& WXUNUSED(event)) {
	parent_->Show(true);
	this->Destroy();
}

void 
inventory_frame::on_find(wxCommandEvent& WXUNUSED(event)) {
	panel_->find();

}

void
inventory_frame::on_close(wxCloseEvent& event) {
	parent_->Show(true);
	this->Destroy();
}

BEGIN_EVENT_TABLE(inventory_frame, wxFrame )
	EVT_MENU( File_Quit,  inventory_frame::on_quit )
	EVT_MENU( Edit_Find,  inventory_frame::on_find )
	EVT_CLOSE( inventory_frame::on_close )
END_EVENT_TABLE()
