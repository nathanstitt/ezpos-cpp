/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _WX_DBLDLG_H_BASE_
#define _WX_DBLDLG_H_BASE_

#include "wx/generic/textdlgg.h"

// ----------------------------------------------------------------------------
// function to get a number from user
// ----------------------------------------------------------------------------

double WXDLLEXPORT
wxGetDoubleFromUser(const wxString& message,
                    const wxString& prompt,
                    const wxString& caption,
                    double value = 0,
                    double min = 0,
                    double max = 100,
                    wxWindow *parent = (wxWindow *)NULL,
                    const wxPoint& pos = wxDefaultPosition);

#endif
    // _WX_DBLDLG_H_BASE_
