/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _ITEM_LOOKUP_DIALOG_H_
#define _ITEM_LOOKUP_DIALOG_H_

#include "wx/wx.h"
#include "item_lookup_panel.h"
#include <boost/shared_ptr.hpp>
#include "item.h"

class item_lookup_panel;

class item_lookup_dialog : public wxDialog {

public:
	item_lookup_dialog(wxWindow *parent);
	boost::shared_ptr<item> get_item();
private:

	item_lookup_panel *panel_;

};

#endif // _ITEM_LOOKUP_DIALOG_H_
