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
class text_ctrl;
class labels_panel : public wxPanel {
	friend class text_ctrl;
public:
	labels_panel( labels_frame *parent );

private:
	void print();
	void get_item();

	labels_frame *parent_;
	text_ctrl *item_;
	text_ctrl *descrip_;
	text_ctrl *price_;
	wxButton *print_btn_;

	enum {
		PRINT_BTN,

	};
	DECLARE_EVENT_TABLE();
};

#endif // _LABELS_PANEL_H_
