/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _LABELS_PANEL_H_
#define _LABELS_PANEL_H_

#include "wx/wx.h"
#include <list>
#include "item.h"

class labels_frame;
class item_ctrl;
class labels_panel : public wxPanel {
	friend class item_ctrl;
public:
	labels_panel( labels_frame *parent );

private:

	void print( const item& itm );
	labels_frame *parent_;
	DECLARE_EVENT_TABLE();

};

#endif // _LABELS_PANEL_H_
