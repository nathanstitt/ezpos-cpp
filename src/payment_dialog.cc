/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "payment_dialog.h"
#include "tmplsql/tmplsql.h"


class payment_panel;

struct rec_ctrl : public wxTextCtrl {
	rec_ctrl( payment_panel *parent, double value );
	void on_key( wxKeyEvent& event );
	payment_panel *parent_;
	DECLARE_EVENT_TABLE();
};


class payment_panel : public wxPanel {
	payment_dialog *parent_;
	wxComboBox *combo_;
	wxTextCtrl *recieved_;
	wxButton *ok_;
	wxButton *cancel_;
	double total_;
	enum {
		CANCEL,
	};

public:
	payment_panel( payment_dialog *parent , double total ) :
		wxPanel( parent,-1 ),
		parent_( parent ),
		total_ ( total )
	{
		wxLayoutConstraints *c;
		wxStaticText *label;

		c = new wxLayoutConstraints;
		c->top.SameAs(this, wxTop , 10);
		c->right.PercentOf( this, wxWidth,48 );
		c->width.AsIs();
		c->height.AsIs();
		label = new wxStaticText(this, -1, "Amount Due: ");
		label->SetConstraints(c);

		c = new wxLayoutConstraints;
		c->top.SameAs(this, wxTop , 10);
		c->left.PercentOf( this, wxWidth, 52 );
		c->width.AsIs();
		c->height.AsIs();
		label = new wxStaticText(this, -1, wxString::Format("%0.2f",total),wxDefaultPosition,wxDefaultSize,wxALIGN_RIGHT);
		label->SetConstraints(c);

		c = new wxLayoutConstraints;
		c->top.SameAs(label, wxBottom , 10);
		c->right.PercentOf( this, wxWidth,48 );
		c->width.AsIs();
		c->height.AsIs();
		label = new wxStaticText(this, -1, "Recieved: ");
		label->SetConstraints(c);

		c = new wxLayoutConstraints;
		c->bottom.SameAs(label, wxBottom );
		c->left.PercentOf( this, wxWidth, 52 );
		c->width.AsIs();
		c->height.AsIs();
		recieved_ = new rec_ctrl( this,total );
		recieved_->SetConstraints(c);

		recieved_->SetSelection(0,recieved_->GetLastPosition() );

		c = new wxLayoutConstraints;
		c->top.SameAs( recieved_, wxBottom , 10);
		c->right.PercentOf( this, wxWidth, 48 );
		c->width.AsIs();
		c->height.AsIs();
		label = new wxStaticText(this, -1, "Payment Methods:");
		label->SetConstraints(c);

		c = new wxLayoutConstraints;
		c->top.SameAs(recieved_, wxBottom ,10);
		c->left.PercentOf( this, wxWidth, 52 );
		c->width.AsIs();
		c->height.AsIs();


		tmplsql::handle sql;
		*sql << "select name from payment_methods order by name";
		tmplsql::rdms::result_set rs = sql->select();

		combo_ = new wxComboBox(this,-1, "" );
		for ( tmplsql::rdms::result_set::rows_iterator it = rs.begin(); rs.end() != it; it++ ){
			combo_->Append( it[0] );
		}
		combo_->SetConstraints(c);


		combo_->SetSelection(0);
		c = new wxLayoutConstraints;
		c->centreX.SameAs( this,wxCentreX , -60 );
		c->top.SameAs(combo_, wxBottom,20 );
		c->width.AsIs();
		c->height.AsIs();
		ok_ = new wxButton(this,wxID_OK,"OK");
		ok_->SetConstraints(c);

		c = new wxLayoutConstraints;
		c->centreX.SameAs( this,wxCentreX , 60 );
		c->top.SameAs(combo_, wxBottom,20 );
		c->width.AsIs();
		c->height.AsIs();
		cancel_ = new wxButton(this,CANCEL,"CANCEL");
		cancel_->SetConstraints(c);

		this->SetAutoLayout( TRUE );
	}

	inline wxString get_method() {
		return combo_->GetStringSelection();
	}

	inline double get_amount() {
		double ret_val;
		std::cout << "-1Rec: " << recieved_->GetValue()  << "\n";
		recieved_->GetValue().ToDouble(&ret_val);
		std::cout << ret_val  << "\n";
		return ret_val;
	}

	void ok(){
		double rec;
		recieved_->GetValue().ToDouble(&rec);
		if ( rec < ( total_ - .01 ) ) {
			std::cout << rec << ":" << total_ << std::endl;
			wxMessageBox("Amount of Payment must be equal to or greater than Total.", "Not enough payment recieved.", wxICON_HAND | wxOK , this );
		} else  {
			if ( rec > total_ ) {
				wxString msg = "Change Due: ";
				msg += wxString::Format("%0.2f",rec - total_ );
				wxMessageBox(msg, "Change Due", wxICON_INFORMATION | wxOK , this );
			}
			parent_->EndModal( wxOK );
		}

	}

	void on_ok( wxCommandEvent& WXUNUSED(event) ){
		this->ok();
	}

	void on_cancel ( wxCommandEvent& WXUNUSED(event) ) {
		parent_->EndModal( wxCANCEL );
	}


	DECLARE_EVENT_TABLE();
};


BEGIN_EVENT_TABLE(payment_panel, wxPanel)
	EVT_BUTTON(wxID_OK, payment_panel::on_ok )
	EVT_BUTTON(CANCEL,payment_panel::on_cancel )
END_EVENT_TABLE()


rec_ctrl::rec_ctrl ( payment_panel *parent, double value ) :
	wxTextCtrl( parent ,-1,"",wxDefaultPosition,wxDefaultSize, wxTE_PROCESS_ENTER ,wxTextValidator(wxFILTER_NUMERIC) ),
	parent_ ( parent )
{
	*this << value;
}

void
rec_ctrl::on_key( wxKeyEvent& event ){
	if (  event.KeyCode()  == WXK_RETURN ){
		parent_->ok();
	} else {
		event.Skip();
	}
}

BEGIN_EVENT_TABLE(rec_ctrl, wxTextCtrl )
	EVT_CHAR( rec_ctrl::on_key )
END_EVENT_TABLE()


payment_dialog::payment_dialog( wxWindow *parent , double total ) :
	wxDialog(parent,-1,"Select Payment Method",wxDefaultPosition,wxSize(400,200) )
{
	panel_ = new payment_panel( this , total );
}

wxString
payment_dialog::get_method() {
	return panel_->get_method();
}

double
payment_dialog::get_amount() {
	std::cout << "2Rec: " << panel_->get_amount() << "\n";
	return panel_->get_amount();
}
