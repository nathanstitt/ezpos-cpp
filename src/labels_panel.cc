/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "load_inventory_panel.h"
#include "load_inventory_frame.h"
#include "item_lookup_dialog.h"
#include <iostream>
#include "tmplsql/tmplsql.h"
#include "barcode.h"
#include <cups/cups.h>
#include <stdio.h>
#include <fcntl.h>
#include "doubledlg.h"

struct item_ctrl : public wxTextCtrl {
	item_ctrl( load_inventory_panel *parent ) : 
		wxTextCtrl( parent ,-1,"",wxDefaultPosition,wxDefaultSize, wxTE_PROCESS_ENTER  ),
		parent_(parent)
	{

	}
	
	void on_key( wxKeyEvent& event ) {
		if (  event.KeyCode()  == WXK_RETURN  ) {
			parent_->process();
		} else if ( event.KeyCode() != '~' ){
			event.Skip();
		}
	}

	load_inventory_panel *parent_;
	DECLARE_EVENT_TABLE();
};

BEGIN_EVENT_TABLE( item_ctrl, wxTextCtrl )
	EVT_CHAR( item_ctrl::on_key )
END_EVENT_TABLE()


load_inventory_panel::load_inventory_panel( load_inventory_frame *parent ) :
	wxPanel(parent,-1),
	parent_ (parent)
{
	wxLayoutConstraints *c;

	c = new wxLayoutConstraints;
	c->top.SameAs(this, wxTop,20 );
	c->left.SameAs(this,wxLeft, 20 );
	c->width.AsIs();
	c->height.AsIs();
	wxStaticText *label = new wxStaticText(this, -1, "Item to add");
	label->SetConstraints(c);

	c = new wxLayoutConstraints;
	c->left.SameAs( this,wxLeft ,20 );
	c->top.SameAs(label, wxBottom, 10 );
	c->right.SameAs( this,wxRight,20 );
	c->height.AsIs();
	item_input_ = new item_ctrl(this);
	item_input_->SetConstraints(c);


	c = new wxLayoutConstraints;
	c->centreX.SameAs( this,wxCentreX ,-60);
	c->top.SameAs(item_input_, wxBottom, 10 );
	c->width.AsIs();
	c->height.AsIs();
	add_print_ = new wxButton(this,Button_Add_Print,"Add Barcode to Print");
	add_print_->SetConstraints(c);

	c = new wxLayoutConstraints;
	c->centreX.SameAs( this,wxCentreX , 60);
	c->top.SameAs(item_input_, wxBottom, 10 );
	c->width.AsIs();
	c->height.AsIs();
	force_print_ = new wxButton(this,Button_Force_Print,"Print Barcodes Now");
	force_print_->SetConstraints(c);

	label_count_ = new wxStaticText(this,-1,"0 Labels awaiting print" );
	c = new wxLayoutConstraints;
	c->centreX.SameAs( this,wxCentreX );
	c->top.SameAs(add_print_, wxBottom, 10 );
	c->width.AsIs();
	c->height.AsIs();
	label_count_->SetConstraints(c);




	this->SetAutoLayout( TRUE );
}

void
load_inventory_panel::process(){
	tmplsql::handle h;
	int item_id = 0;

	*h << "SELECT id from items where id = ( select item from item_codes where code = " << tmplsql::rdms::quote( item_input_->GetValue().c_str(),true ) << ")";
	std::string id = h->single_value();

	if ( id.empty() ){
		item_lookup_dialog *dialog = new item_lookup_dialog( this );
		dialog->ShowModal();
		item itm = dialog->get_item();
		if ( itm.is_set() ) {
			item_id = itm.get_id();
			*h << "insert into item_codes ( code,item ) values ( "
			   << tmplsql::rdms::quote( item_input_->GetValue().c_str(),true )
			   << ","
			   << item_id
			   << ")";
			if ( ! h->exec() ){
				item_id = 0;
				wxString str;
				str << "Unable to exec!\n" << h->error_msg().c_str() << "\n";
				wxMessageBox(str, "Error", wxICON_HAND | wxOK , this );
			}
			*h << "insert into barcodes ( code, item ) values ( "
			   << tmplsql::rdms::quote( item_input_->GetValue().c_str(),true )
			   << ","
			   << "( select code from items where id = " << item_id << ") "
			   << ")"; 
			h->exec();
		} else {
			wxMessageBox("Item Not Found","Not Found",wxICON_HAND | wxOK, this );
		}
	} else {
		item_id =  atoi( id.c_str() );
	}


	if ( item_id ) {
		double price = 0;
		*h << "SELECT price from  items where id = " << item_id << " and onhand = 0";
		std::string tmp_price = h->single_value();
		if ( ! tmp_price.empty() ) {
			price = strtod( tmp_price.c_str(),NULL );
			price = wxGetDoubleFromUser("Price for item","Price","Item Price", price );
			if ( -1 == price ){
				price = 0;
			}
		}
		*h << "update items set onhand = onhand + 1";
		if ( price ) {
			*h << ",price = " << price;
		}
		*h << " where id = " << item_id;
		if ( ! h->exec() ){
			wxString str;
			str << "Unable to exec!\n" << h->error_msg().c_str() << "\n";
			wxMessageBox(str, "Error", wxICON_HAND | wxOK , this );
		}
	}

	item_input_->SetValue("");

}



void
load_inventory_panel::update_display(){
	wxString lb;
	lb << items_awaiting_print_.size() << " Labels awaiting print";
	label_count_->SetLabel( lb );
}


void
load_inventory_panel::on_add_print( wxCommandEvent& event ){
	item_lookup_dialog *dialog = new item_lookup_dialog( this );
	dialog->ShowModal();
	item itm = dialog->get_item();
	if ( itm.is_set() ) {
		items_awaiting_print_.push_back( itm );
		if ( items_awaiting_print_.size() > 29 ) {
			this->print();
		} else {
			this->update_display();
		}
	}
}

void
load_inventory_panel::on_force_print( wxCommandEvent& event ){
	this->print();
}


void
load_inventory_panel::print_header( FILE *f ){
	fprintf(f,"%%!PS-Adobe-2.0\n");
	fprintf(f,"%%%%Creator: EZPOS by Nathan Stitt\n");
	fprintf(f,"%%%%EndComments\n");
	fprintf(f,"%%%%EndProlog\n\n");
	fprintf(f,"%%%%Page: 1 1\n\n");
}


void
load_inventory_panel::print_footer( FILE *f ){
	fprintf(f,"\nshowpage\n");
	fprintf(f,"%%%%Trailer\n\n");
}


void
load_inventory_panel::print(){
	FILE *file = fopen("/tmp/barcode.ps","w");
	if ( ! file ) {
		std::cerr << "cannot open /tmp/barcode.ps" << std::endl;
		return;
	}

	this->print_header( file );
 
	int width = 160;
	int height = 60;
	int xoff = 20;
	int yoff = -45;
	int counter = 0;

	for ( std::list< item >::iterator item = items_awaiting_print_.begin(); item != items_awaiting_print_.end(); item++ ){
			
		if ( ! ( counter % 3 ) ){
			yoff += 72;
			xoff = 20;
			counter = 0;
		}

		char *text = new char[ (*item).code.length() + 1 ];
		strcpy( text, (*item).code.c_str() );
		Barcode_Encode_and_Print( text,file, width,height,xoff,yoff, BARCODE_NO_CHECKSUM | BARCODE_39 | BARCODE_OUT_PS | BARCODE_OUT_NOHEADERS );
			
		delete text;

		++counter;
		xoff += 200; 
	}

	this->print_footer( file );

	
	fclose(file);

	cupsPrintFile("pongo","/tmp/barcode.ps","EZPOS barcodes" , 0, NULL);
	
	items_awaiting_print_.clear();
	this->update_display();
}


BEGIN_EVENT_TABLE(load_inventory_panel, wxPanel)
	EVT_BUTTON(Button_Add_Print, load_inventory_panel::on_add_print )
	EVT_BUTTON(Button_Force_Print,load_inventory_panel::on_force_print )
END_EVENT_TABLE()
