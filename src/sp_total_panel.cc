/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "sp_total_panel.h"
#include "wx/string.h"

static const double tax_rate = .06725;

sp_total_panel::sp_total_panel( sale_frame *parent,int id ) :
	wxPanel( parent,id ),
	parent_(parent)
{

	wxLayoutConstraints *c;

	c = new wxLayoutConstraints;
	c->right.PercentOf( this,wxWidth,35 );
	c->bottom.SameAs(this,wxBottom,5 );
	c->left.SameAs(this,wxLeft,5);
	c->top.SameAs(this,wxTop,5);
	wxStaticText *label = new wxStaticText(this,-1,"Sub:\nTax:\nTot:",wxDefaultPosition,wxDefaultSize,wxALIGN_LEFT | wxST_NO_AUTORESIZE );
	label->SetForegroundColour(*wxGREEN);
	label->SetFont(wxFont(36, wxDEFAULT, wxNORMAL, wxBOLD) );
	label->SetConstraints(c);

	c = new wxLayoutConstraints;
	c->left.PercentOf( this,wxWidth,35 );
	c->bottom.SameAs(this,wxBottom,5 );
	c->right.SameAs(this,wxRight,5);
	c->top.SameAs(this,wxTop,5);
	total_ = new wxStaticText(this,-1,"0.00\n0.00\n0.00",wxDefaultPosition,wxDefaultSize,wxALIGN_RIGHT| wxST_NO_AUTORESIZE );
	total_->SetForegroundColour(*wxGREEN);
	total_->SetFont(wxFont(36, wxDEFAULT, wxNORMAL, wxBOLD) );
	total_->SetConstraints(c);

	this->SetBackgroundColour(*wxBLACK);
	this->SetAutoLayout( TRUE );
}

void
sp_total_panel::set_value( double value ){
	total_->SetLabel( wxString::Format("%.2f\n%.2f\n%.2f",value,( value * tax_rate ) , value + ( value * tax_rate ) ) );
}

void
sp_total_panel::on_key(wxKeyEvent& event){
	switch ( event.KeyCode() ) 
		{
		case '~':
			parent_->add_item();
			break;
		default:
			event.Skip();
		}
}



BEGIN_EVENT_TABLE( sp_total_panel, wxPanel )
	EVT_KEY_DOWN( sp_total_panel::on_key )
END_EVENT_TABLE()
