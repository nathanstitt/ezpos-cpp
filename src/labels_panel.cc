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
#include <fstream>
struct text_ctrl : public wxTextCtrl {
	text_ctrl( labels_panel *parent ) : 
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


BEGIN_EVENT_TABLE( text_ctrl, wxTextCtrl )
	EVT_CHAR( text_ctrl::on_key )
END_EVENT_TABLE()


labels_panel::labels_panel( labels_frame *parent ) :
	wxPanel(parent,-1),
	parent_ (parent)
{
	wxLayoutConstraints *c;


	c = new wxLayoutConstraints;
	c->top.SameAs(this, wxTop,10 );
	c->left.SameAs(this,wxLeft, 20 );
	c->width.AsIs();
	c->height.AsIs();
	wxStaticText *label = new wxStaticText(this, -1, "Item #");
	label->SetConstraints(c);

	item_ = new text_ctrl(this);
	c = new wxLayoutConstraints;
	c->top.SameAs( label, wxBottom,5 );
	c->left.SameAs( this,wxLeft, 20 );
	c->right.PercentOf( this,wxWidth,48 );
	c->height.AsIs();
	item_->SetConstraints(c);


	c = new wxLayoutConstraints;
	c->top.SameAs(this,wxTop,10 );
	c->left.PercentOf( this,wxWidth,52 );
	c->width.AsIs();
	c->height.AsIs();
	label = new wxStaticText(this, -1, "Price");
	label->SetConstraints(c);

	price_ = new text_ctrl(this);
	c = new wxLayoutConstraints;
	c->top.SameAs( label, wxBottom,5 );
	c->left.PercentOf( this,wxWidth,52 );
	c->right.SameAs(this,wxRight, 20 );
	c->height.AsIs();
	price_->SetConstraints(c);


 	c = new wxLayoutConstraints;
	c->top.SameAs(item_, wxBottom,10 );
	c->left.SameAs(this,wxLeft, 20 );
	c->width.AsIs();
	c->height.AsIs();
	label = new wxStaticText(this, -1, "Description");
	label->SetConstraints(c);

	descrip_ = new text_ctrl(this);
	c = new wxLayoutConstraints;
	c->top.SameAs( label, wxBottom,5 );
	c->left.SameAs( this,wxLeft, 20 );
	c->right.SameAs(this,wxRight, 20 );
	c->height.AsIs();
	descrip_->SetConstraints(c);

	
	c = new wxLayoutConstraints;
	c->top.SameAs(descrip_, wxBottom,20 );
	c->centreX.SameAs(this,wxCentreX);
	c->width.AsIs();
	c->height.AsIs();
	print_btn_ = new wxButton(this,PRINT_BTN,"Print");
	print_btn_->SetConstraints(c);


	this->SetAutoLayout( TRUE );

	this->get_item();
}


void
labels_panel::print(){
//	std::ofstream prn("/dev/lp0", std::ios::out);
	std::ofstream prn("/tmp/label", std::ios::out);
	wxString price = price_->GetValue();
	wxString descrip = descrip_->GetValue();
	descrip.Replace( "\"","\\\"", true );
	wxString line1,line2;

	
	if ( descrip.Len() > 40 ) {
		unsigned int break_pt=40;
		while ( break_pt && descrip[break_pt] != ' ' ){
			--break_pt;
		}
		
		if ( ! break_pt )
			break_pt = 40;

		line1 = descrip.Mid(0, break_pt );
		line2 = descrip.Mid(break_pt+1, descrip.Len() );
	}
	if ( prn.is_open() ) {
		prn << "\n"
		    << "OD\n"
		    << "N\n"
		    << "S1\n"
		    << "ZB\n"
		    << "Q406,24\n"
		    << "q609\n"
		    << "X7,7,5,600,385\n"
		    << "A20,20,0,3,1,1,N,\"      AllMed 816-350-2113 allmed.net\"\n"
		    << "A20,65,0,5,1,2,N,\"" << price.Prepend("$ ").Pad( ( 6 - ( price.Len() / 2 )  ) , ' ', false ) << "\"\n";
		if ( line2.empty() ){
			prn << "A20,205,0,3,1,1,N,\"" << descrip << "\"\n";
		} else {
			prn << "A20,190,0,3,1,1,N,\"" << line1 <<  "\"\n";
			prn << "A20,220,0,3,1,1,N,\"" << line2 <<  "\"\n";
		}
		prn << "B150,250,0,3,2,6,100,B,\"" << item_->GetValue() << "\"\n"
		    << "P1\n";
		prn.close();
	} else {
		wxMessageBox("Unable to open printer!", "Print Failed!", wxICON_ERROR | wxOK, this);
	} 

	this->get_item();
}

void
labels_panel::get_item(){
	item_lookup_dialog *dialog = new item_lookup_dialog( this );
	dialog->Centre();
	dialog->ShowModal();
	item itm = dialog->get_item();
	delete dialog;
	if ( itm.is_set() ) {
		std::cout << itm.code << std::endl;
		item_->SetValue( itm.code );
		descrip_->SetValue( itm.descrip );
		wxString p;
		p<<itm.price;
		price_->SetValue( p );
	}

}

BEGIN_EVENT_TABLE(labels_panel, wxPanel)
	EVT_BUTTON(PRINT_BTN, labels_panel::print )
END_EVENT_TABLE()
