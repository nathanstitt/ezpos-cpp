/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "sp_item_grid.h"
#include "sp_total_panel.h"
#include "wx/wx.h"
#include <iostream>
#include <wx/valtext.h>

struct int_cell_editor : public wxGridCellNumberEditor  {
	int_cell_editor( sp_item_grid *parent ) :
		parent_(parent)
	{
		std::cout << this << " brought to life\n";
	}

	virtual void BeginEdit(int row, int col, wxGrid* grid){
		Text()->SetValue(wxEmptyString);
		Text()->SetInsertionPointEnd();
		Text()->SetFocus();
       	}

   	virtual bool EndEdit(int row, int col, wxGrid* grid) {
		bool ret_val = wxGridCellNumberEditor::EndEdit( row,col,grid );
 		parent_->update_total();
		return ret_val;
	}
	virtual ~int_cell_editor(){
		std::cout << this << " going bye-bye\n";
	}
	sp_item_grid *parent_;
	
};

struct float_cell_editor : public wxGridCellFloatEditor {
	float_cell_editor( sp_item_grid *parent ) :
		wxGridCellFloatEditor(2,2),
		parent_(parent)
	{
		this->SetParameters("2,0");
	}

	virtual void BeginEdit(int row, int col, wxGrid* grid){
                Text()->SetValue(wxEmptyString);
                Text()->SetInsertionPointEnd();
                Text()->SetFocus();

//		wxString sValue = grid->GetTable()->GetValue(row, col);
//		sValue.Format(wxT("%0.2f") );
//		DoBeginEdit(sValue );

		//	Text()->SetValue(wxEmptyString);
	// 	Text()->SetInsertionPointEnd();
// 		Text()->SetFocus();
       	}

   	virtual bool EndEdit(int row, int col, wxGrid* grid) {
		
		double value;
		if ( Text()->GetValue().ToDouble(&value) ) {
			grid->GetTable()->SetValue(row, col, wxString::Format(wxT("%0.2f"), value));
			parent_->update_total();
			return TRUE;
		} else {
			return FALSE;
		}


// 		bool ret_val = wxGridCellFloatEditor::EndEdit( row,col,grid );


		//return ret_val;
	}

	sp_item_grid *parent_;
};


struct pv_item_grid : public wxGrid {
	pv_item_grid( sp_item_grid *parent,int id ) :
		wxGrid( parent,id ),
		parent_ (parent)
	{ }

	sp_item_grid *parent_;

	void on_size( wxSizeEvent& event ) {
		int width = parent_->GetClientSize().GetWidth();
		std::cout << "Width: " << width << " " << this->GetClientSize().GetWidth() << "\n";

		this->SetColSize( 0, (int)(width * .2 ) );
		this->SetColSize( 1, (int)(width * .35 ) );
		this->SetColSize( 2, (int)(width * .1 ) );
		this->SetColSize( 3, (int)(width * .08 ) );
//		this->SetColSize( 4, (int)(width * .08 ) );
//		this->SetColSize( 5, (int)(width * .1 ) );

		event.Skip();

	}

	void on_key( wxKeyEvent& event ) {
		switch ( event.KeyCode() ) 
			{

			case WXK_NUMPAD_ADD:
				{
					int row = this->GetGridCursorRow();
					wxString val = this->GetCellValue(row,4);
					if ( ! val.empty() ) {
						long qty;
						val.ToLong(&qty);
						++qty;
						this->SetCellValue( row,4, wxString::Format("%i",qty ) );
						parent_->update_total();
					}
				}
				break;
			case WXK_NUMPAD_SUBTRACT:
				{
					int row = this->GetGridCursorRow();
					wxString val = this->GetCellValue(row,4);
					if ( ! val.empty() ) {
						long qty;
						val.ToLong(&qty);
						--qty;
						this->SetCellValue( row,4, wxString::Format("%i",qty ) );
						parent_->update_total();
					}

				}
				break;
			case '~':
				parent_->add_item();
				break;
			default:
				event.Skip();
			}
	}
	DECLARE_EVENT_TABLE();
};


BEGIN_EVENT_TABLE( pv_item_grid, wxGrid )
 	EVT_SIZE( pv_item_grid::on_size )
	EVT_KEY_DOWN( pv_item_grid::on_key )
END_EVENT_TABLE()




sp_item_grid::sp_item_grid( sale_frame *parent,int id ) :
	wxPanel( parent,id ),
	parent_(parent)
{
	grid_ = new pv_item_grid( this,-1 );
	//grid_->EnableScrolling(false,true);
	// Then we call CreateGrid to set the dimensions of the grid
	// (100 rows and 10 columns in this example)
	grid_->CreateGrid( 0,6  );
	grid_->SetLabelSize(wxVERTICAL, 0);
 	grid_->SetLabelSize(wxHORIZONTAL, 20);
	grid_->SetColLabelValue(0, "Item");
 	grid_->SetColLabelValue(1, "Description");
 	grid_->SetColLabelValue(2, "U/M");
 	grid_->SetColLabelValue(3, "Price");
 	grid_->SetColLabelValue(4, "Qty");
 	grid_->SetColLabelValue(5, "Item Total");
	grid_->DisableDragGridSize();
	wxLayoutConstraints *c = new wxLayoutConstraints;
	c->left.SameAs( this, wxLeft );
	c->right.SameAs( this, wxRight );
	c->top.SameAs( this, wxTop );
	c->bottom.SameAs( this, wxBottom );
	grid_->SetConstraints(c);
	this->SetAutoLayout( TRUE );
}

double
sp_item_grid::total(){

	double total = 0;
	for ( int row = 0; row < grid_->GetNumberRows(); row++ ){
		long qty;
		if ( grid_->GetCellValue(row,4).ToLong( &qty ) ){
			double price;
			if ( grid_->GetCellValue(row,3).ToDouble( &price ) ){
				grid_->SetCellValue( row, 5, wxString::Format("%.2f",price*qty ) );
				total+=price*qty;
			}
		}
	}
	return total;
}


void
sp_item_grid::update_total(){
	double total = 0;
	for ( int row = 0; row < grid_->GetNumberRows(); row++ ){
		long qty;
		if ( grid_->GetCellValue(row,4).ToLong( &qty ) ){
			double price;
			if ( grid_->GetCellValue(row,3).ToDouble( &price ) ){
				grid_->SetCellValue( row, 5, wxString::Format("%.2f",price*qty ) );
				total+=price*qty;
			}
		}
	}
	parent_->update_total( total );
}

sp_item_grid::items_t
sp_item_grid::get_items(){
	items_t items;
	for ( int row = 0; row < grid_->GetNumberRows(); row++ ){
		item i;
		i.code =  grid_->GetCellValue(row,0);
		i.descrip = grid_->GetCellValue(row,1);
		i.um = grid_->GetCellValue(row,2);
		i.price = grid_->GetCellValue(row,3);
		i.qty = grid_->GetCellValue(row,4);
		items.push_back(i);
	}
	return items;
}

int
sp_item_grid::num_items(){
	return grid_->GetNumberRows();
}

void
sp_item_grid::add_item(){
	parent_->add_item();
}


void
sp_item_grid::add_item( const item& itm ){
	assert (  itm.is_set() );
	std::cout << "Adding item: " << itm.code << " price is: " << itm.price << "\n";


	grid_->AppendRows();

	int row = grid_->GetNumberRows() - 1;

	grid_->SetCellValue( row, 0, itm.code );
//	grid_->SetReadOnly( row, 0,true );

	grid_->SetCellValue( row, 1, itm.descrip );
//	grid_->SetReadOnly( row, 1,true );

	grid_->SetCellValue( row, 2, itm.um );
//	grid_->SetReadOnly( row, 2,true );

	double price;
	if ( ! itm.price.ToDouble(&price) ){
		wxString str;
		str << "Couln't convert price " << itm.price << " to double\n";
		wxMessageBox(str, "Error", wxICON_HAND | wxOK , this );
	}

	grid_->SetCellValue( row, 3,  wxString::Format("%.2f", price ) );
	grid_->SetCellAlignment(wxALIGN_RIGHT,row,3);
	grid_->SetCellEditor( row,3,new float_cell_editor( this ) );


	grid_->SetCellValue( row, 4, "1" );
	grid_->SetCellAlignment(wxALIGN_RIGHT,row,4);

	grid_->SetCellEditor( row, 4, new int_cell_editor( this ) );
	
	grid_->SetCellValue( row, 5, wxString::Format("%.2f",price ) );
	grid_->SetCellAlignment(wxALIGN_RIGHT,row,5);
	grid_->SetReadOnly( row, 5,true );

	grid_->SetGridCursor( row, 4);

	grid_->ForceRefresh();
	this->update_total();
}

void
sp_item_grid::clear(){

	grid_->DeleteRows(0, grid_->GetNumberRows() );
	this->update_total();
}
