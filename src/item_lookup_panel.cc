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
#include <wx/layout.h>
#include <wx/listctrl.h>
#include <iostream>
#include <vector>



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
		} else {
			event.Skip();
		}
		std::cout << this->GetValue() << "\n";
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
		std::cout << "Width : " << width << " " << col1 << " " << col2 << std::endl;
		this->SetColumnWidth(0, col1 );
		this->SetColumnWidth(1, col2 );
		event.Skip();
	}

	void on_char(wxKeyEvent& event){
	
		if ( WXK_TAB == event.KeyCode() ) {
			parent_->select_text_entry();
		} else if (WXK_RETURN ==  event.KeyCode()) {
			parent_->select();
		}

		event.Skip();

	}

	void on_select( wxListEvent& event) {
		std::cout << event.GetIndex() << " selected\n";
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


item_lookup_panel::item_lookup_panel( item_lookup_dialog *parent ) :
	wxPanel( parent,-1 ),
	rs( tmplsql::tables::item_codes() ),
	parent_(parent),
	item_id_( 0 )
{
	wxLayoutConstraints *c = new wxLayoutConstraints;
	c->top.SameAs(this, wxTop );
	c->left.SameAs(this,wxLeft);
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
}

void
item_lookup_panel::select(){
	if ( this->select_current() ){
		item_id_ = rs.front()->field<0>()->get();
	}
	std::cout << "select called\n";
	parent_->Close();
}

void
item_lookup_panel::refresh(){
	std::cout << "refresh called\n";
	list_ctrl_->DeleteAllItems();
	tmplsql::sql_ptr sql;
	(*sql) << "SELECT code,(select description from items where items.id = item_codes.item) from item_codes where code like '"
	       << tmplsql::rdms::quote( item_ctrl_->GetValue().c_str(),false ) << "%'  order by code limit 30";
	typedef std::list< std::vector<std::string>* >  results_t;
	results_t results;
	tmplsql::rdms::selector<results_t> selecter( sql );
	std::pair<int,int> res_count = selecter.exec( results );

	std::cout << "found: " << res_count.first << " rows and " << res_count.second << " columns\n";
	for ( results_t::iterator row = results.begin(); results.end() != row; row++ ){
		std::cout << "Inserting: " << (*(*row))[0] << ":" << (*(*row))[1] << std::endl;
		long index = list_ctrl_->InsertItem( list_ctrl_->GetItemCount(),  (*(*row))[0].c_str() );
		if ( index != -1 )
			list_ctrl_->SetItem( index , 1, (*(*row))[1].c_str() );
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

	std::cout << "Getting info on " << li.m_itemId << " " << li.m_text << "\n";
	item_ctrl_->SetValue( li.m_text );
}

int
item_lookup_panel::get_item_id(){
	return item_id_;
}

bool
item_lookup_panel::select_current(){
	
	tmplsql::tables::item_codes::code<> where;
	where.set(  item_ctrl_->GetValue().c_str() );
	return rs.exec( &where );

}
