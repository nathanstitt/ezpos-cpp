/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "load_inventory_frame.h"
#include "load_inventory_panel.h"

#include "control_frame.h"

load_inventory_frame::load_inventory_frame( control_frame *parent ) :
	wxFrame( parent, -1, "Inventory Management", wxDefaultPosition, wxSize(450, 200) ),
	parent_ ( parent )
{

	// create a menu bar
        wxMenu *menu_file = new wxMenu;
        menu_file->Append( Inv_File_Quit, "E&xit\tAlt-X", "Exit Screen");
        menu_file->Append( Inv_File_Import, "&Import\tAlt-I", "Import new inventory DBF file");


        // now append the freshly created menu to the menu bar...
        wxMenuBar *menu_bar = new wxMenuBar;
        menu_bar->Append(menu_file, "&File");

        // ... and attach this menu bar to the frame
        this->SetMenuBar(menu_bar);

	panel_=new load_inventory_panel( this );

}

void 
load_inventory_frame::on_quit(wxCommandEvent& WXUNUSED(event)) {
	parent_->Show(true);
	this->Destroy();
}


void
load_inventory_frame::on_import(wxCommandEvent& WXUNUSED(event)) {
	wxMessageBox("Sorry, this function is not implemented yet.", "Not implemented.", wxICON_HAND | wxOK , this );
}

void
load_inventory_frame::on_close(wxCloseEvent& event) {
	parent_->Show(true);
	this->Destroy();
}

BEGIN_EVENT_TABLE(load_inventory_frame, wxFrame )
	EVT_MENU( Inv_File_Quit,  load_inventory_frame::on_quit )
        EVT_MENU( Inv_File_Import, load_inventory_frame::on_import )
	EVT_CLOSE( load_inventory_frame::on_close )
END_EVENT_TABLE()
