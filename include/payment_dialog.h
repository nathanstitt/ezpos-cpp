/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _PAYMENT_DIALOG_H_
#define _PAYMENT_DIALOG_H_


#include "wx/wx.h"
#include <list>

class payment_panel;

class payment_dialog : public wxDialog {

public:
	payment_dialog( wxWindow *parent , double total );
	wxString get_method();
	double get_amount();
private:
	payment_panel *panel_;
};


#endif // _PAYMENT_DIALOG_H_
