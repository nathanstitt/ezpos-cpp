/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public  
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of   
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this software; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include "sale_frame.h"
#include "globals.h"
#include "config.h"
#include "sp_ctrl_panel.h"
#include "sp_total_panel.h"
#include "sp_item_grid.h"
#include "item_lookup_dialog.h"
#include "payment_dialog.h"
#include <fstream>
#include <stdlib.h>
#include <ctype.h>
#include <string>

// the event tables connect the wxWindows events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.
BEGIN_EVENT_TABLE(sale_frame, wxFrame)
        EVT_MENU( File_Quit,  sale_frame::on_abort )
        EVT_MENU( Help_About, sale_frame::on_about )
	EVT_CLOSE( sale_frame::on_close )
	EVT_MENU( NEW_SALE, sale_frame::new_sale )
	EVT_MENU( ADD_ITEM, sale_frame::add_item )
	EVT_MENU( FINALIZE_SALE, sale_frame::finalize_sale )
END_EVENT_TABLE();

static const double tax_rate = .06725;




// frame constructor
sale_frame::sale_frame( control_frame *parent ) :
	wxFrame( parent , -1, PACKAGE, wxDefaultPosition, wxSize(800, 600) ),
	parent_(parent)
{

	// create a menu bar
        wxMenu *menu_file = new wxMenu;
        menu_file->Append( File_Quit, "A&bort\tAlt-A", "Abort Sale");

	wxMenu *menu_ops = new wxMenu;
	menu_ops->Append( NEW_SALE, "&New Sale\tF8",  "Ring New Sale");
	menu_ops->Append( ADD_ITEM, "&Add Item\tF9",  "Add Item");
	menu_ops->Append( FINALIZE_SALE, "&Finalize Sale\tF12", "Finalize Sale");

	wxMenu *menu_about = new wxMenu;
        menu_about->Append( Help_About, "&About...\tCtrl-A", "Show Program Credits");

        // now append the freshly created menu to the menu bar...
        wxMenuBar *menu_bar = new wxMenuBar;
        menu_bar->Append(menu_file, "&File");
        menu_bar->Append(menu_ops, "&Operations");
        menu_bar->Append(menu_about, "&Help");

        // ... and attach this menu bar to the frame
        SetMenuBar(menu_bar);

	ctrl_panel_ = new sp_ctrl_panel( this,CTRL_PANEL );
	wxLayoutConstraints *c = new wxLayoutConstraints;
	c->top.SameAs(this, wxTop );
	c->right.SameAs(this,wxRight);
	c->width.PercentOf(this,wxWidth,50);
	c->height.Absolute( 200 );
	ctrl_panel_->SetConstraints(c);

	total_panel_ = new sp_total_panel( this,TOTAL_PANEL );
	c = new wxLayoutConstraints;
	c->top.SameAs(this, wxTop );
	c->left.SameAs(this,wxLeft);
	c->width.PercentOf(this,wxWidth,50);
	c->bottom.SameAs(ctrl_panel_,wxBottom);
	total_panel_->SetConstraints(c);

	item_grid_ = new sp_item_grid( this,ITEM_GRID );
	c = new wxLayoutConstraints;
	c->top.SameAs(total_panel_, wxBottom );
	c->left.SameAs(this,wxLeft);
	c->right.SameAs(this,wxRight);
	c->bottom.SameAs(this,wxBottom);
	item_grid_->SetConstraints(c);

	this->SetAutoLayout( TRUE );
}

sale_frame::~sale_frame(){

}

void
sale_frame::on_abort(wxCommandEvent& WXUNUSED(event))
{
	parent_->Show(true);
	this->Destroy();
}


void
sale_frame::finalize_sale(){
	payment_dialog *payment = new payment_dialog( this , (item_grid_->total() * tax_rate ) + item_grid_->total() );
	if ( payment->ShowModal() == wxOK ){
		if (  this->save_items( payment->get_method() ) ) {
	std::cout << "1Rec: " << payment->get_amount() << "\n";
			this->print_recipt( payment->get_method(),payment->get_amount() );
		}
		item_grid_->clear();
	}
	payment->Destroy();
	std::cout << "FINALIZE SALE\n";
}

bool
sale_frame::save_items( const wxString& payment_method ){
	sp_item_grid::items_t items = item_grid_->get_items();
	tmplsql::handle sql;
	int payment = this->payment_id( payment_method );
	sql->begin_trans();
 	*sql << "insert into sales ( payment_method ) values ( " << payment << " )";
	std::cout << sql->current_statement() << std::endl;
	bool good_stmt = sql->exec();
	
	for ( sp_item_grid::items_t::iterator item = items.begin(); 
	      ( ( good_stmt ) && ( items.end() != item ) );
	      item++ ){
		
		*sql << "insert into sales_items ( sale,code,descrip,qty,um,price ) values (" 
		     << "( select currval('sales_seq') )" 
		     << "," << tmplsql::rdms::quote( (*item).code.c_str() )
		     << "," << tmplsql::rdms::quote( (*item).descrip.c_str() )
		     << "," << tmplsql::rdms::quote( (*item).qty.c_str() )
		     << "," << tmplsql::rdms::quote( (*item).um.c_str() )
		     << "," << tmplsql::rdms::quote( (*item).price.c_str() )
		     << " )";
		std::cout << sql->current_statement() << std::endl;
		good_stmt = sql->exec();
	}

	if ( ( ! good_stmt ) || ( ! sql->commit_trans() ) ){
		wxString err_msg = "Error Saving Item!\nPlease write out sale by hand,\nand notify the administrator.\nError returned was:\n";
		err_msg += sql->error_msg().c_str();
		wxMessageBox(err_msg, "Error Saving Item", wxOK | wxCENTRE );
		sql->abort_trans();
	}
	return good_stmt;
}

int
sale_frame::payment_id( const wxString& payment ){
	tmplsql::handle sql;
	*sql << "select id from payment_methods where name = '" << payment << "'";
	std::cout << sql->current_statement() << std::endl;

	std::string id = sql->single_value();
	if ( id.empty() ){
		*sql << "insert into payment_methods ( name ) values ( " << tmplsql::rdms::quote( payment.c_str() ) << ")";
		std::cout << sql->current_statement() << std::endl;
		id = sql->insert("payment_methods_seq");
		if ( id.empty() ) {
			std::cerr << sql->error_msg() << std::endl;
		}
	}
	return atoi( id.c_str() );
}

void sale_frame::on_close(wxCloseEvent& event)
{
	if ( item_grid_->num_items() ){
		wxMessageDialog *msg = new wxMessageDialog(this,"Are you sure you want to abandon this sale?","Are you Sure?",wxYES_NO|wxNO_DEFAULT|wxICON_EXCLAMATION );
		int ans = msg->ShowModal();
		msg->Destroy();
		if ( ans == wxID_NO ){
			delete msg;
			event.Veto();
			return;
		}
	}
	parent_->Show(true);
	this->Destroy();
}



void sale_frame::on_about(wxCommandEvent& WXUNUSED(event))
{
	wxMessageBox(_T("EZPOS Program\n© 2002 Alliance Medical.\nCreated by Nathan Stitt"),
		     _T("About Program"), wxOK | wxICON_INFORMATION, this);
}


void
sale_frame::new_sale(){
	if ( item_grid_->num_items() ){
		wxMessageDialog *msg = new wxMessageDialog(this,"Are you sure you want to abandon this sale?","Are you Sure?",wxYES_NO|wxNO_DEFAULT|wxICON_EXCLAMATION );
		if ( msg->ShowModal() == wxID_NO ){
			delete msg;
			return;
		}
		delete msg;
	}
      	item_grid_->clear();
	this->add_item();
}

void
sale_frame::add_item(){
	item_lookup_dialog *dialog = new item_lookup_dialog( this );
	dialog->Centre();
	dialog->ShowModal();
	item itm = dialog->get_item();
	delete dialog;
	if ( itm.is_set() ) {
		std::cout << "OK\n";
		item_grid_->add_item( itm );
		item_grid_->SetFocus();
	} else {
		std::cout << "Not OK\n";
	}
}




void 
sale_frame::update_total(double value){
	total_panel_->set_value( value );
}

void
sale_frame::print_recipt( const wxString& payment_method , double amount_rec ){
	std::cout << "0Rec: " << amount_rec << "\n";
	sp_item_grid::items_t items = item_grid_->get_items();

	std::ofstream fout( "/dev/ttyS0", std::ios::app );
//	std::ofstream fout( "print.txt" );
	double total = 0;
	if ( fout ) {
		fout << "                  AllMed" << std::endl;
		fout << "              www.allmed.net" << std::endl;
		fout << "              12412 E. 40 Hwy" << std::endl;
		fout << "              Crysler Center" << std::endl;
		fout << "              Independence MO" << std::endl;
		fout << "              (816) 350-2113" << std::endl << std::endl;
		
		time_t now =  time(NULL);

		struct tm* t;
		char buf[40];
		t = localtime(&now);
		strftime(buf,sizeof(buf), "%d/%m/%Y               %l:%M:%S %p", t);

		fout <<  buf << std::endl;

		fout << "----------------------------------------" << std::endl;

		
		for ( sp_item_grid::items_t::const_iterator item = items.begin(); items.end() != item; item++ ){

			fout.setf(std::ios::left, std::ios::adjustfield);
			fout.fill(' ');
			fout.width(15);
			fout << (*item).code;
			fout << (*item).descrip.Left(25) 

			     << std::endl;
	
			fout.width(16);
			fout << (*item).um;
			fout.width(10);
			fout.setf(std::ios::fixed, std::ios::floatfield);
			fout.setf(std::ios::right,  std::ios::adjustfield );
			fout.precision(2);
			fout << (*item).price;
	
			fout << " X "
			     << (*item).qty;
			fout.width(10);
			fout.setf(std::ios::fixed, std::ios::floatfield);
			fout.setf(std::ios::right,  std::ios::adjustfield );
			fout.precision(2);
			double qty;
			(*item).qty.ToDouble(&qty);
			double price;
			(*item).price.ToDouble(&price);
			fout << ( price * qty ) 
			     <<  std::endl;

			total += ( price * qty );
		}
		fout << "----------------------------------------";
		fout << std::endl << std::endl;

		fout << "SUB TOTAL";
		fout.width(31);
		fout.setf(std::ios::fixed, std::ios::floatfield);
		fout.setf(std::ios::right,  std::ios::adjustfield );
		fout.precision(2);
		fout << ( total ) 
		     << std::endl;

		fout << "TAX";
		fout.width(37);
		fout.setf(std::ios::fixed, std::ios::floatfield);
		fout.setf(std::ios::right,  std::ios::adjustfield );
		fout.precision(2);
		fout << ( total * tax_rate ) 
		     << std::endl;

		total = ( total * tax_rate ) + total;

		fout << "TOTAL";
		fout.width(35);
		fout.setf(std::ios::fixed, std::ios::floatfield);
		fout.setf(std::ios::right,  std::ios::adjustfield );
		fout.precision(2);
		fout << total
		     << std::endl;

		fout << payment_method;
		fout.setf(std::ios::fixed, std::ios::floatfield);
		fout.setf(std::ios::right,  std::ios::adjustfield );
		fout.width( 40 - payment_method.Length() );
		fout.precision(2);
		fout << amount_rec 
		     << std::endl;
		
		fout << "CHANGE";
		fout.width(34);
		fout.setf(std::ios::fixed, std::ios::floatfield);
		fout.setf(std::ios::right,  std::ios::adjustfield );
		fout.precision(2);
		if ( ( total-amount_rec ) < 0 ){
			fout << ( ( total-amount_rec ) * -1 );
		} else {
			fout << ( total-amount_rec );
		}

		fout << std::endl << std::endl << "               THANK YOU!";
		for ( int i = 0; i<7; i++ ) {
			fout << std::endl;
		}
	}
	fout.close();
}


void
sale_frame::on_key(wxKeyEvent& event){
	std::cout << "Key code: " <<  event.GetKeyCode() << std::endl;
	if ( event.GetKeyCode() == '~' ) {
		this->add_item();
	}
	event.Skip();
}
