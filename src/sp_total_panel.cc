/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "sp_total_panel.h"
#include "wx/string.h"


sp_total_panel::sp_total_panel( sale_frame *parent,int id ) :
	wxPanel( parent,id ),
	parent_(parent),
	value_(0)
{
	wxStaticText *tot = new wxStaticText(this,-1,"Total:",wxDefaultPosition,wxDefaultSize,wxALIGN_RIGHT | wxST_NO_AUTORESIZE );

	wxLayoutConstraints *c = new wxLayoutConstraints;
	c->left.SameAs( this,wxLeft );
	c->right.PercentOf( this,wxWidth,50);
	c->top.SameAs(this,wxTop,20);
	c->bottom.PercentOf(this,wxHeight,30);
	tot->SetConstraints(c);

	tot->SetForegroundColour(*wxGREEN);
	tot->SetFont(wxFont(48, wxDEFAULT, wxNORMAL, wxBOLD) );


	c = new wxLayoutConstraints;
	c->centreX.SameAs( this,wxCentreX );
	c->top.SameAs(tot,wxBottom,20 );
	c->width.PercentOf( this,wxWidth,75 );
	c->height.PercentOf( this,wxWidth,75 );

	total_ = new wxStaticText(this,-1,"0.00",wxDefaultPosition,wxDefaultSize,wxALIGN_RIGHT | wxST_NO_AUTORESIZE );
	total_->SetConstraints(c);

	total_->SetForegroundColour(*wxGREEN);
	total_->SetFont(wxFont(48, wxDEFAULT, wxNORMAL, wxBOLD) );

	this->SetBackgroundColour(*wxBLACK);

	this->SetAutoLayout( TRUE );


}

void
sp_total_panel::zero_out(){
	value_ = 0;
}

void
sp_total_panel::set(){
	total_->SetLabel( wxString::Format("%.2f",value_) );
}

void
sp_total_panel::increment( double val ){
	value_ += val;
	this->set();
}

void
sp_total_panel::deincrement( double val ){
	value_ -= val;
	this->set();
}

