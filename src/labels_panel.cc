/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "labels_panel.h"
#include "labels_frame.h"
#include "item_lookup_dialog.h"
#include <iostream>
#include "tmplsql/tmplsql.h"
#include "barcode.h"
#include <cups/cups.h>
#include <stdio.h>
#include <fcntl.h>
#include "doubledlg.h"

struct item_ctrl : public wxTextCtrl {
	item_ctrl( labels_panel *parent ) : 
		wxTextCtrl( parent ,-1,"",wxDefaultPosition,wxDefaultSize, wxTE_PROCESS_ENTER  ),
		parent_(parent)
	{

	}
	
	void on_key( wxKeyEvent& event ) {
		if (  event.KeyCode()  == WXK_RETURN  ) {
			parent_->print();
		} else if ( event.KeyCode() != '~' ){
			event.Skip();
		}
	}

	labels_panel *parent_;
	DECLARE_EVENT_TABLE();
};

BEGIN_EVENT_TABLE( item_ctrl, wxTextCtrl )
	EVT_CHAR( item_ctrl::on_key )
END_EVENT_TABLE()


labels_panel::labels_panel( labels_frame *parent ) :
	wxPanel(parent,-1),
	parent_ (parent)
{
	wxLayoutConstraints *c;

	c = new wxLayoutConstraints;
	c->top.SameAs(this, wxTop,20 );
	c->left.SameAs(this,wxLeft, 20 );
	c->width.AsIs();
	c->height.AsIs();
	wxStaticText *label = new wxStaticText(this, -1, "Item to print");
	label->SetConstraints(c);




	this->SetAutoLayout( TRUE );
}

void
labels_panel::print( const item& itm ){



}

BEGIN_EVENT_TABLE(labels_panel, wxPanel)

END_EVENT_TABLE()
