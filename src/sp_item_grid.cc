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

struct cell_editor : public wxGridCellNumberEditor  {
	cell_editor( sp_item_grid *parent,boost::shared_ptr<item> item ) :
 		item_(item),
		parent_(parent)
	{

	}

   	virtual bool EndEdit(int row, int col, wxGrid* grid) {
		long curval;
		Text()->GetValue().ToLong(&curval);
 		long orig;
 		grid->GetCellValue( row, col ).ToLong( &orig );
 		double dif = ( item_->get_price() * curval ) -  ( item_->get_price() * orig );
 		grid->SetCellValue( row, 5, wxString::Format("%.2f", item_->get_price() * curval ) ); 
 		parent_->increment( dif );
		return wxGridCellNumberEditor::EndEdit( row,col,grid );
	}

	boost::shared_ptr<item> item_;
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

		this->SetColSize( 0, width * .2 );
		this->SetColSize( 1, width * .4 );
		this->SetColSize( 2, width * .1 );
		this->SetColSize( 3, width * .08 );
		this->SetColSize( 4, width * .08 );
		this->SetColSize( 5, width * .12 );

		event.Skip();

	}

	DECLARE_EVENT_TABLE();
};


BEGIN_EVENT_TABLE( pv_item_grid, wxGrid)
 	EVT_SIZE( pv_item_grid::on_size )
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

	// We can set the sizes of individual rows and columns
	// in pixels

// 	// And set grid cell contents as strings
// 	grid_->SetCellValue( 0, 0, "wxGrid is good" );

// 	// We can specify that some cells are read-only
// 	grid_->SetCellValue( 0, 3, "This is read-only" );
// 	grid_->SetReadOnly( 0, 3 );

// 	// Colours can be specified for grid cell contents
// 	grid_->SetCellValue(3, 3, "green on grey");
// 	grid_->SetCellTextColour(3, 3, *wxGREEN);
// 	grid_->SetCellBackgroundColour(3, 3, *wxLIGHT_GREY);

// 	// We can specify the some cells will store numeric 
// 	// values rather than strings. Here we set grid column 5 
// 	// to hold floating point values displayed with width of 6 
// 	// and precision of 2
// 	grid_->SetColFormatFloat(5, 6, 2);
// 	grid_->SetCellValue(0, 6, "3.1415");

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

void
sp_item_grid::increment(double dif ) {
	std::cout << "Incrementing by: " << dif << std::endl;
	parent_->total_panel_->increment(dif);
}

void
sp_item_grid::add_item( boost::shared_ptr<item> item ){
	assert (  item.get() );
	std::cout << "Adding item: " << item->get_item() << "\n";
	//	items_.push_back( item );
	std::cout << "Added item: " << item->get_item() << "\n";
	cell_editor *ce = new cell_editor( this,item );

	items_.push_back( item );
	grid_->AppendRows();
	int row = items_.size()-1;

	grid_->SetCellValue( row, 0, item->get_item().c_str() );
	grid_->SetReadOnly( row, 0,true );

	grid_->SetCellValue( row, 1, item->get_desc().c_str() );
	grid_->SetReadOnly( row, 1,true );

	grid_->SetCellValue( row, 2, item->get_um().c_str() );
	grid_->SetReadOnly( row, 2,true );

	grid_->SetCellValue( row, 3,  wxString::Format("%.2f",item->get_price() ) );
	grid_->SetCellAlignment(wxALIGN_RIGHT,row,3);
	grid_->SetReadOnly( row, 3,true );

	grid_->SetCellValue( row, 4, "1" );
	grid_->SetCellAlignment(wxALIGN_RIGHT,row,4);
	grid_->SetCellEditor( row, 4, ce);

	grid_->SetCellValue( row, 5, wxString::Format("%.2f",item->get_price() ) ); 
	grid_->SetCellAlignment(wxALIGN_RIGHT,row,5);
	grid_->SetReadOnly( row, 5,true );

	parent_->total_panel_->increment( item->get_price() );
	grid_->SetGridCursor( row, 4);

	grid_->ForceRefresh();
}

void
sp_item_grid::clear(){
	items_.clear();
	grid_->DeleteRows(0, grid_->GetNumberRows() );
}
