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

#include "mainframe.h"
#include "globals.h"

// the event tables connect the wxWindows events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.
BEGIN_EVENT_TABLE(mainframe, wxFrame)
        EVT_MENU( File_Quit,  mainframe::OnQuit)
        EVT_MENU( Help_About, mainframe::OnAbout)
END_EVENT_TABLE()



// ----------------------------------------------------------------------------
// main frame
// ----------------------------------------------------------------------------

// frame constructor
mainframe::mainframe(const wxString& title)
	: wxFrame((wxFrame *)NULL, -1, title, wxDefaultPosition, wxSize(600, 700) )
{
        // create a menu bar
        wxMenu *menu_file = new wxMenu;
        menu_file->Append( File_Quit, "E&xit\tAlt-X", "Quit this program");

	wxMenu *menu_about = new wxMenu;
        menu_about->Append( Help_About, "&About...\tCtrl-A", "Show Program Credits");

        // now append the freshly created menu to the menu bar...
        wxMenuBar *menu_bar = new wxMenuBar;
        menu_bar->Append(menu_file, "&File");
        menu_bar->Append(menu_about, "&Help");

        // ... and attach this menu bar to the frame
        this->SetMenuBar(menu_bar);
}

void mainframe::OnQuit(wxCommandEvent& WXUNUSED(event))
{
	// TRUE is to force the frame to close
	this->Close(TRUE);
}

void mainframe::OnAbout(wxCommandEvent& WXUNUSED(event))
{
	wxMessageBox(_T("EZPOS Program\n© 2002 Alliance Medical.\nCreated by Nathan Stitt"),
		     _T("About Program"), wxOK | wxICON_INFORMATION, this);
}

