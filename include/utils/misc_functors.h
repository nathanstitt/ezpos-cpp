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

#ifndef _UTILS_utils_H_
#define _UTILS_utils_H_

#include <cstddef>
#include <string>
#include "utils/hash_map.h"

namespace utils {

	//! string hashing functor
	struct str_hash {
		std::size_t inline operator()(const std::string& key) const {
			const char* __s = key.c_str();
			unsigned long __h = 0; 
			for ( ; *__s; ++__s) {
				__h = 5*__h + *__s;
			}
			return size_t(__h);
		}
	};

	//! so called template 'meta program' to determine if T is a pointor or no,
	//! idea shamelessly ripped from the good boost.org folks.
	template <typename T> struct is_pointer	{
		static const bool value = false;
	};

	template< typename T >
	struct is_pointer< T* > {
		static const bool value = true;
	};

	template <typename T>
	struct remove_pointer
	{ typedef T type; };
	template <typename T>
	struct remove_pointer<T*>
	{ typedef T type; };
	template <typename T>
	struct remove_pointer<T*const>
	{ typedef T type; };
	template <typename T>
	struct remove_pointer<T*volatile>
	{ typedef T type; };
	template <typename T>
	struct remove_pointer<T*const volatile>
	{ typedef T type; };

}


#endif // _UTILS_utils_H_
