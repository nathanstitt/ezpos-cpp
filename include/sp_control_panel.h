/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "sale_frame.h"



class sp_ctrl_panel : public wxPanel {
public:
	sp_ctrl_panel( sale_frame *parent );


private:
	sale_frame *parent_;
};
