/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

// the event tables connect the wxWindows events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.


#include "item_lookup_panel.h"
#include "tmplsql/quote.h"
#include <wx/layout.h>
#include <wx/listctrl.h>
#include <iostream>
#include <vector>
#include <stdlib.h>

class item_lookup_text_ctrl : public wxTextCtrl {
public:
	item_lookup_text_ctrl ( item_lookup_panel *parent ) :
                wxTextCtrl(parent, -1 ),
		parent_ (parent)
	{ 

	}

	void on_char(wxKeyEvent& event){
		if (WXK_RETURN ==  event.KeyCode()) {
			parent_->select();
		} else if ( WXK_TAB == event.KeyCode() ) {
			parent_->refresh();		
		} else if ( WXK_DOWN == event.KeyCode() ) {
			parent_->select_list();
		} else if ( WXK_ESCAPE == event.KeyCode() ) {
			parent_->close();
		} else {
			event.Skip();
		}

	}
private:
        item_lookup_panel   *parent_;
	DECLARE_EVENT_TABLE()
};


BEGIN_EVENT_TABLE( item_lookup_text_ctrl, wxTextCtrl)
	EVT_CHAR  (item_lookup_text_ctrl::on_char)
END_EVENT_TABLE()

class item_lookup_list_ctrl: public wxListCtrl {
public:
	item_lookup_list_ctrl(  item_lookup_panel *parent ) :
		wxListCtrl(parent,-1,wxDefaultPosition,wxDefaultSize,wxLC_REPORT),
		parent_ ( parent ) 
	{
		    this->InsertColumn(0, "Item Code");
		    this->InsertColumn(1, "Description");
	}

	void on_size( wxSizeEvent& event ) {
		int width = this->GetClientSize().GetWidth();
		int col1,col2;
		if ( width > 300 ) {
			col1 = 100;
			col2 = width - 110;
		} else {
			col1 = width * (int) .33;
			col2 = width - col1 - 110;
		}

		this->SetColumnWidth(0, col1 );
		this->SetColumnWidth(1, col2 );
		event.Skip();
	}

	void on_char(wxKeyEvent& event){
	
		if ( WXK_TAB == event.KeyCode() ) {
			parent_->select_text_entry();
		} else if ( WXK_ESCAPE == event.KeyCode() ) {
			parent_->close();
		} else if (WXK_RETURN ==  event.KeyCode()) {
			parent_->select();
		}

		event.Skip();

	}

	void on_select( wxListEvent& event) {
		parent_->list_selected( event.GetIndex() );
	}

private:
	item_lookup_panel *parent_;
 	DECLARE_EVENT_TABLE();
};


BEGIN_EVENT_TABLE( item_lookup_list_ctrl, wxListCtrl)
 	EVT_SIZE(item_lookup_list_ctrl::on_size)
	EVT_LIST_ITEM_SELECTED(-1, item_lookup_list_ctrl::on_select )
	EVT_CHAR  (item_lookup_list_ctrl::on_char)
END_EVENT_TABLE()


item_lookup_panel::item_lookup_panel( item_lookup_dialog *parent,wxString message ) :
	wxPanel( parent,-1 ),
	parent_(parent),
	item_id_( 0 )
{
	wxLayoutConstraints *c;

	c = new wxLayoutConstraints;
	c->top.SameAs(this, wxTop );
	c->left.SameAs(this,wxLeft);
	c->width.AsIs();
	c->height.AsIs();

	wxStaticText *msg = new wxStaticText(this, -1,message);
	msg->SetConstraints(c);


	c = new wxLayoutConstraints;
	c->bottom.SameAs(msg,wxBottom );
	c->left.SameAs(msg,wxRight);
	c->width.AsIs();
	c->height.AsIs();

	wxStaticText *label = new wxStaticText(this, -1, "Item Number:");
	label->SetConstraints(c);

	c = new wxLayoutConstraints;
	c->top.SameAs(label, wxBottom );
	c->left.SameAs(this,wxLeft );
	c->width.AsIs();
	c->height.AsIs();
	item_ctrl_ = new item_lookup_text_ctrl(this);
	item_ctrl_->SetConstraints(c);

	c = new wxLayoutConstraints;
	c->top.SameAs(item_ctrl_, wxBottom ,5 );
	c->left.SameAs(this,wxLeft );
	c->right.SameAs(this,wxRight );
	c->bottom.SameAs(this,wxBottom );
	list_ctrl_ = new item_lookup_list_ctrl(this);
	list_ctrl_->SetConstraints(c);
	
	this->SetAutoLayout( TRUE );
}

void
item_lookup_panel::select_list(){
	list_ctrl_->SetFocus();
//  doesn't work!
// 	wxListItem flags;
// 	flags.m_itemId = 0;
// 	flags.m_mask = wxLIST_MASK_STATE;
// 	flags.m_state = wxLIST_STATE_FOCUSED;
// 	list_ctrl_->SetItem( flags );
}

void
item_lookup_panel::close(){
	parent_->EndModal( wxID_CANCEL );
}


void
item_lookup_panel::select(){
	wxString code = item_ctrl_->GetValue().Upper();
	if ( code.GetChar(0) == '~' ) {
		code = code.Mid(1);
	}
	tmplsql::handle h;
	*h << "SELECT id from items where id in ( select item from item_codes where code = " << tmplsql::quote( code.c_str() ) << ")";	
	std::cout << h->current_statement() << std::endl;
	tmplsql::rdms::result_set rs = (*h).select();

	tmplsql::rdms::result_set::rows_iterator row = rs.begin();
	if ( row != rs.end() ){
		item_id_ = atoi( row[0] );
	} else {
// 		item_lookup_dialog *dialog = new item_lookup_dialog( this,"Item not found!\nIf barcode enter corresponding ");
// 		dialog->Centre();
// 		dialog->ShowModal();
// 		item itm = dialog->get_item();
// 		delete dialog;
// 		if ( itm.is_set() ) {
// 			*h << "insert into item_codes ( code,item ) values ( "
// 			   << tmplsql::quote( code.c_str() )
// 			   << ","
// 			   <<  itm.get_id()
// 			   << ")";
// 			std::cerr << "insert into item_codes ( code,item ) values ( "
// 				  << tmplsql::quote( code.c_str() )
// 				  << ","
// 				  << itm.get_id()
// 				  << ")";
// 			if ( ! h->exec() ){
// 				item_id_ = 0;
// 				wxString str;
// 				str << "Unable to exec!\n" << h->error_msg().c_str() << "\n";
// 				wxMessageBox(str, "Error", wxICON_HAND | wxOK , this );
// 			} else {
// 				item_id_ = itm.get_id();
// 			}
// 			*h << "insert into barcodes ( code, item ) values ( "
// 			   << tmplsql::quote( code.c_str() )
// 			   << ","
// 			   << tmplsql::quote( itm.code.c_str() )
// 			   << ")"; 
// 			h->exec();
//		}

		std::cerr << "SQL Query failed!:\n"
			  << "SELECT id from items where id in ( select item from item_codes where code = " 
			  << tmplsql::quote( code.c_str() ) << ")\n";
	}
	parent_->Close();
}

void
item_lookup_panel::refresh(){
	list_ctrl_->DeleteAllItems();
	tmplsql::handle h;
	*h << "SELECT code,(select descrip from items where items.id = item_codes.item) from item_codes where code like '"
	    << tmplsql::quote( item_ctrl_->GetValue().Upper().c_str() ,false ) << "%'  order by code limit 30";
	tmplsql::rdms::result_set rs = (*h).select();

	for ( tmplsql::rdms::result_set::rows_iterator row = rs.begin(); row != rs.end(); row++ ){

		long index = list_ctrl_->InsertItem( list_ctrl_->GetItemCount(), row[0] );
		if ( index != -1 )
			list_ctrl_->SetItem( index , 1, row[1] );
	}

}

void
item_lookup_panel::select_text_entry(){
	item_ctrl_->SetFocus();
	item_ctrl_->SetInsertionPointEnd();
}

void
item_lookup_panel::list_selected( long index ){
	wxListItem li;
	li.m_itemId = index;
	list_ctrl_->GetItem( li );

	item_ctrl_->SetValue( li.m_text );
}

int
item_lookup_panel::get_item_id(){
	return item_id_;
}

