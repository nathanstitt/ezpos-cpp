/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "control_frame.h"
#include "config.h"
#include "globals.h"
#include "cash_register_icon.xpm"
// the event tables connect the wxWindows events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.
BEGIN_EVENT_TABLE(control_frame, wxFrame)
	EVT_MENU( File_Ring_Sale, control_frame::on_ring_sale)
	EVT_MENU( File_Quit,  control_frame::on_quit)
        EVT_MENU( Help_About, control_frame::on_about)
END_EVENT_TABLE()



// frame constructor
control_frame::control_frame()
	: wxFrame((wxFrame *)NULL, -1, PACKAGE, wxDefaultPosition, wxSize(180, 400) )
{
 	this->SetIcon(wxIcon(cash_register_icon_xpm));

        // create a menu bar
        wxMenu *menu_file = new wxMenu;
	menu_file->Append( File_Ring_Sale,"R&ing Sale\tF12","Ring up a sale");
        menu_file->Append( File_Quit, "E&xit\tAlt-X", "Quit this program");

	wxMenu *menu_about = new wxMenu;
        menu_about->Append( Help_About, "&About...\tCtrl-A", "Show Program Credits");

        // now append the freshly created menu to the menu bar...
        wxMenuBar *menu_bar = new wxMenuBar;
        menu_bar->Append(menu_file, "&File");
        menu_bar->Append(menu_about, "&Help");

        // ... and attach this menu bar to the frame
        SetMenuBar(menu_bar);

	panel = new control_panel( this );
}

void control_frame::on_quit(wxCommandEvent& WXUNUSED(event))
{
	// TRUE is to force the frame to close
	this->Close(TRUE);
}

void control_frame::on_about(wxCommandEvent& WXUNUSED(event))
{
	wxMessageBox(_T("EZPOS Program\n© 2002 Alliance Medical.\nCreated by Nathan Stitt"),
		     _T("About Program"), wxOK | wxICON_INFORMATION, this);
}

void control_frame::on_ring_sale(wxCommandEvent& event)
{
	panel->on_ring_sale(event);
}
