/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "control_panel.h"
#include "item_lookup_dialog.h"
#include "globals.h"
#include "dollar.xpm"
#include "box.xpm"
#include "barcode.xpm"
//#include "truck.xpm"

#include "sale_frame.h"
#include "load_inventory_frame.h"
#include "payment_dialog.h"
#include <stdio.h>
#include <fcntl.h>

#include <wx/wx.h>
#include <wx/panel.h>
#include <wx/bmpbuttn.h>
#include <wx/layout.h>
#include <iostream>
#include "barcode.h"
#include <cups/cups.h>

// the event tables connect the wxWindows events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.
BEGIN_EVENT_TABLE(control_panel, wxPanel)
	EVT_BUTTON(Button_Ring_Sale, control_panel::on_ring_sale)
	EVT_BUTTON(Button_Item_Lookup, control_panel::on_item_lookup)

	EVT_BUTTON(Button_Load, control_panel::on_load_items)
END_EVENT_TABLE()



control_panel::control_panel( control_frame *parent ) :
	wxPanel( parent,-1 ),
	parent_(parent)
{
	wxLayoutConstraints *c = new wxLayoutConstraints;
	c->top.SameAs(this, wxTop );
	c->right.SameAs(this,wxRight);
	c->left.SameAs(this,wxLeft );
	c->bottom.PercentOf(this,wxHeight,33);

	ring_sale_ = new wxBitmapButton(this, Button_Ring_Sale, wxBitmap(dollar_xpm) );
	ring_sale_->SetToolTip("Ring Sale");
	ring_sale_->SetConstraints(c);

	c = new wxLayoutConstraints;
	c->top.PercentOf(this,wxHeight,33);
	c->right.SameAs(this,wxRight);
	c->left.SameAs(this,wxLeft );
	c->bottom.PercentOf(this,wxHeight,66);
	box_ = new wxBitmapButton(this, Button_Item_Lookup, wxBitmap(box_xpm) );
	box_->SetToolTip("Item Lookup");
	box_->SetConstraints(c);

	c = new wxLayoutConstraints;
	c->top.PercentOf(this,wxHeight,66);
	c->right.SameAs(this,wxRight);
	c->left.SameAs(this,wxLeft );
	c->bottom.SameAs(this,wxBottom);
	load_ = new wxBitmapButton(this, Button_Load, wxBitmap(barcode_xpm) );
	load_->SetToolTip("Load Inventory");
	load_->SetConstraints(c);

	this->SetAutoLayout( TRUE );
}


void
control_panel::on_ring_sale(wxCommandEvent& WXUNUSED(event)) {
	sale_frame *frame = new sale_frame( parent_ );
	frame->Show(true);
	parent_->Show(false);
	frame->new_sale();
}


void
control_panel::on_load_items(wxCommandEvent& WXUNUSED(event)) {
	load_inventory_frame *frame = new load_inventory_frame( parent_ );
	frame->Show(true);
	parent_->Show(false);

}




void
control_panel::on_item_lookup(wxCommandEvent& WXUNUSED(event)) {
	item_lookup_dialog *dialog = new item_lookup_dialog( this );
	dialog->ShowModal();
 	item itm = dialog->get_item();
 	if ( itm.is_set() ) {
 		std::cout << "OK\n";
 	} else {
 		std::cout << "Not OK\n";
 	}
	
}





//wxPanel(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTAB_TRAVERSAL, const wxString& name = "panel")
