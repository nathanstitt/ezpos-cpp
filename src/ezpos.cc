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

#include "wx/app.h"
#include "wx/frame.h"

#include "wx/stattext.h"
#include "wx/menu.h"
#include "wx/layout.h"
#include "wx/msgdlg.h"


#include "tmplsql/rdms.h"
#include "defaults.h"
#include "item.h"
#include "utils/log.h"
#include "control_frame.h"
#include <fcntl.h>
#include <termios.h>
#include <stdio.h>


static struct termios oldtio,newtio;


// ----------------------------------------------------------------------------
// private classes
// ----------------------------------------------------------------------------

// Define a new application type, each program should derive a class from wxApp
class ezpos : public wxApp
{
public:
	// override base class virtuals
	// ----------------------------

	// this one is called on application startup and is a good place for the app
	// initialization (doing it here and not in the ctor allows to have an error
	// return: if OnInit() returns false, the application terminates)
	virtual bool OnInit();

	virtual int OnExit();
};





// Create a new application object: this macro will allow wxWindows to create
// the application object during program execution (it's better than using a
// static object for many reasons) and also declares the accessor function
// wxGetApp() which will return the reference of the right type (i.e. MyApp and
// not wxApp)
IMPLEMENT_APP(ezpos)

        // ============================================================================
        // implementation
        // ============================================================================

        // ----------------------------------------------------------------------------
        // the application class
        // ----------------------------------------------------------------------------

        // `Main program' equivalent: the program execution "starts" here
        bool ezpos::OnInit()
{

//	int fd = open( def::printer_port, O_RDWR | O_NOCTTY );
//	if (fd <0) { perror( def::printer_port ); exit(-1); }
//	tcgetattr(fd,&oldtio); /* save current serial port settings */
//	std::cout << "Current Settings: " << oldtio.c_cflag << std::endl;
//	newtio.c_cflag = B9600 | CS8;
//	std::cout << "New Settings: " << newtio.c_cflag << std::endl;
//	newtio.c_oflag = ONLCR;
//	tcflush(fd, TCIFLUSH);
//	tcsetattr(fd,TCSANOW,&newtio);

	utils::log_control::initialize_logging( std::cout,LOG_DEBUG );
	tmplsql::rdms::connection_string cs;
	cs.dbname = "ezpos";
	cs.host = "";
	tmplsql::rdms::initialize( cs,4 );
	tmplsql::handle sql;
	std::cout << "Connection status: " << sql.valid() << std::endl;
        // Create the main application window
        control_frame *frame = new control_frame();

        frame->Show(TRUE);


	

	//	item boo( 2389 );
        // success: wxApp::OnRun() will be called which will enter the main message
        // loop and the application will run. If we returned FALSE here, the
        // application would exit immediately.
        return TRUE;
}

int ezpos::OnExit()
{

	int fd = open( def::printer_port, O_RDWR | O_NOCTTY );
	if (fd <0) { perror( def::printer_port ); }

	
	tcflush(fd, TCIFLUSH);
	tcsetattr(fd,TCSANOW,&oldtio);

	return 0;
}
