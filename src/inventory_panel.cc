/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "inventory_panel.h"
#include "inventory_frame.h"
#include "item_lookup_dialog.h"
#include <iostream>
#include "tmplsql/tmplsql.h"
#include "barcode.h"
#include <cups/cups.h>
#include <stdio.h>
#include <fcntl.h>
#include "doubledlg.h"
#include <fstream>



struct inv_int_cell_editor : public wxGridCellNumberEditor  {
        inv_int_cell_editor( inventory_panel *parent ) :
		wxGridCellNumberEditor(),
		parent_(parent)
         {

         }

// 	virtual void BeginEdit(int row, int col, wxGrid* grid){
// 		Text()->SetValue(wxEmptyString);
// 		Text()->SetInsertionPointEnd();
// 		Text()->SetFocus();
//        	}


   	virtual bool EndEdit(int row, int col, wxGrid* grid) {
		bool ret_val = wxGridCellNumberEditor::EndEdit( row,col,grid );
 		parent_->sync_row(row);
		return ret_val;
	}
	inv_int_cell_editor* Clone() const {
		return new inv_int_cell_editor( parent_ );
	}
	inventory_panel *parent_;
};

struct inv_text_cell_editor : public wxGridCellTextEditor {
	inv_text_cell_editor( inventory_panel *parent ):
		wxGridCellTextEditor(),
		parent_(parent) {
	}
		
   	virtual bool EndEdit(int row, int col, wxGrid* grid) {
		bool ret_val = wxGridCellTextEditor::EndEdit( row,col,grid );
 		parent_->sync_row(row);
		return ret_val;
	}

	inv_text_cell_editor *Clone(){
		return new inv_text_cell_editor(parent_);
	}
	inventory_panel *parent_;
};



struct inv_item_grid : public wxGrid {
	inv_item_grid( inventory_panel *parent,int id ) :
		wxGrid( parent,id ),
		parent_ (parent)
	{ }

	inventory_panel *parent_;

	void on_size( wxSizeEvent& event ) {
		this->resize();
		event.Skip();
	}

	void resize(){
		int width = parent_->GetClientSize().GetWidth();
		this->SetColSize( 0, (int)(width * .08 ) );
		this->SetColSize( 1, (int)(width * .15 ) );
		this->SetColSize( 2, (int)(width * .55 ) );
		this->SetColSize( 3, (int)(width * .08 ) );
		this->SetColSize( 4, (int)(width * .12 ) );
	}

	void on_key( wxKeyEvent& event ) {
		switch ( event.KeyCode() ) 
			{

			case WXK_NUMPAD_ADD:
				{
					int row = this->GetGridCursorRow();
					wxString val = this->GetCellValue(row,0);
					if ( ! val.empty() ) {
						long int qty;
						val.ToLong(&qty);
						++qty;
						this->SetCellValue( row,0, wxString::Format("%li",qty ) );
						parent_->sync_row( row );
					}
				}
				break;
			case WXK_NUMPAD_SUBTRACT:
				{
					int row = this->GetGridCursorRow();
					wxString val = this->GetCellValue(row,0);
					if ( ! val.empty() ) {
						long int qty;
						val.ToLong(&qty);
						--qty;
						this->SetCellValue( row,0, wxString::Format("%li",qty ) );
						parent_->sync_row( row );
					}
				}
				break;
 			case '~':
				parent_->find();
 				break;
			default:
				event.Skip();
			}
	}
	DECLARE_EVENT_TABLE();
};


BEGIN_EVENT_TABLE( inv_item_grid, wxGrid )
	EVT_SIZE( inv_item_grid::on_size )
	EVT_KEY_DOWN( inv_item_grid::on_key )
END_EVENT_TABLE()




inventory_panel::inventory_panel( inventory_frame *parent ) :
	wxPanel(parent,-1),
	parent_ (parent)
{

	wxLayoutConstraints *c;

	grid_ = new inv_item_grid( this, -1 );

	// Then we call CreateGrid to set the dimensions of the grid
	// (100 rows and 10 columns in this example)
	grid_->CreateGrid( 0, 5 );
	grid_->SetRowLabelSize( 0);

	grid_->SetColLabelValue(0, "Qty");
    	grid_->SetColLabelValue(1, "Item");
 	grid_->SetColLabelValue(2, "Description");
 	grid_->SetColLabelValue(3, "U/M");
 	grid_->SetColLabelValue(4, "Price");
	grid_->DisableDragGridSize();

	c = new wxLayoutConstraints;
	c->left.SameAs( this, wxLeft );
	c->right.SameAs( this, wxRight );
	c->top.SameAs( this, wxTop );
	c->bottom.SameAs( this, wxBottom );

	grid_->SetConstraints(c);
	grid_->resize();

	this->SetAutoLayout( TRUE );
	this->fillself();
}

void
inventory_panel::sync_row( int row ){
	tmplsql::handle h;
	*h << "update items set descrip=" <<  tmplsql::rdms::quote( grid_->GetCellValue( row,2 ).c_str() )
	   << ",onhand=" <<  tmplsql::rdms::quote( grid_->GetCellValue( row,0 ).c_str() )
	   << ",um=" <<  tmplsql::rdms::quote( grid_->GetCellValue( row,3 ).c_str() )
	   << ",price=" <<  tmplsql::rdms::quote( grid_->GetCellValue( row,4 ).c_str() )
	   << " where code = " <<  tmplsql::rdms::quote( grid_->GetCellValue( row,1 ).c_str() );

	if ( ! h->exec() ){
		wxString str = "Error Saving Data\n";
		str += h->current_statement().c_str();
		wxMessageBox(str, "Error.", wxICON_HAND | wxOK , this );
	}
}
int
inventory_panel::find(){
	wxMutexLocker lock(mutex_);
	int ret_val = -1;
	wxTextEntryDialog dialog(this, "Find Item Number", "Enter Item Number to find",	 "", wxOK | wxCANCEL);
	if (dialog.ShowModal() == wxID_OK) {
		ret_val =  this->find( dialog.GetValue().MakeUpper() );
		if ( ret_val == -1 ){
			tmplsql::handle h;
			*h << "select code,descrip,um,price from items where code = " << tmplsql::rdms::quote( dialog.GetValue().MakeUpper().c_str() );
			tmplsql::rdms::result_set rs = (*h).select();
			tmplsql::rdms::result_set::rows_iterator row = rs.begin();
			if ( row != rs.end() ) {
				ret_val = this->add_item( "1",row[0],row[1],row[2],row[3] );
				grid_->SelectBlock( wxGridCellCoords( ret_val, 0), wxGridCellCoords( ret_val, 4 ) );
			} else {
				wxMessageBox("Sorry, item not found.", "Not Found.", wxICON_HAND | wxOK , this );
			}
		}
	}
	return ret_val;
}

int
inventory_panel::add_item( const wxString& qty, const wxString& code, const wxString& descrip, const wxString& um, const wxString& price ){
	wxMutexLocker lock(mutex_);
	grid_->InsertRows();

	grid_->SetCellValue( 0, 0, qty );
	grid_->SetCellEditor( 0, 0, new inv_int_cell_editor( this ) );
	grid_->SetCellAlignment( wxALIGN_CENTRE, 0, 0 );

	grid_->SetCellValue( 0, 1, code );
	grid_->SetCellEditor( 0, 1, new inv_text_cell_editor(this ) );

	grid_->SetCellValue( 0, 2, descrip );
	grid_->SetCellEditor( 0, 2, new inv_text_cell_editor(this ) );

	grid_->SetCellValue( 0, 3, um );
	grid_->SetCellEditor( 0, 3, new inv_text_cell_editor(this ) );
	grid_->SetCellAlignment( wxALIGN_CENTRE, 0, 3 );

	grid_->SetCellValue( 0, 4, price );
	grid_->SetCellEditor( 0, 4, new inv_text_cell_editor(this ) );
	grid_->SetCellAlignment( wxALIGN_RIGHT, 0, 4 );

	return 0;
}

int
inventory_panel::find( const wxString& item ){
	wxMutexLocker lock(mutex_);
	wxString str=item;
	if ( item.Last() != '*' ){
		str += "*";
	}
	int num_rows=grid_->GetNumberRows();
	int ret_val = -1;
	for ( int row = 0; row < num_rows;  row++ ){
		if ( grid_->GetCellValue(row,1).Matches( str ) ){
			grid_->MakeCellVisible( row,1);
			grid_->SelectBlock( wxGridCellCoords(row,0), wxGridCellCoords(row,4) );	
			ret_val = row = num_rows;
		}
	}
	return ret_val;
}



void
inventory_panel::fillself(){
	tmplsql::handle h;
	*h << "select onhand,code,descrip,um,price from items where onhand <> 0 order by code desc";

	tmplsql::rdms::result_set rs = (*h).select();
	tmplsql::rdms::result_set::rows_iterator row = rs.begin();

	while ( row != rs.end() ){
		float price = tmplsql::lexical_cast<float>(row[4]);
		this->add_item( row[0],row[1],row[2],row[3],wxString::Format("%.2f",price )  );
		++row;
	}
}
