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

#ifndef _UTILS_LOG_H_
#define _UTILS_LOG_H_

#include <iostream>



//! log levels
/*! 
 *  Are:
 *    - LOG_FATAL A Fatal error. 
 * The most serious level.  Should be used extremely rarely, 
 * the next action the code should perform is be exit(1);
 * as the logging always prints levels equal to or lower,
 * this level will ALWAYS be logged.
 * At a later date this class may uppercase the stream.
 *    - LOG_ALERT Alert
 * Used for serious errors that may or may not warrant program exit.
 *    - LOG_ERR Erorr
 * An error occured that generally does not warrant exiting the program.
 *    - LOG_WARN Warning
 * Used for errors that need to be corrected, but can be worked around
 * without exiting.
 *    - LOG_INFO General info such as program start up, client connect, login etc.
 *    - LOG_DEBUG Everything you can think of.. class constructed and destroyed, 
 * user blew nose, etc.
 */

/*!
 * valid log levels
 */
enum log_level {
        LOG_FATAL=1,
        LOG_CRIT,
        LOG_ERR,
        LOG_WARN,
        LOG_NOTICE,
        LOG_INFO,
        LOG_DEBUG,
};

namespace utils {
	/*!
	 * Sets the log level for a particular category
	 * 
	 * @param ll Log Level
	 * @param category Message Category
	 * 
	 * @return true on success, false on failure
	 */
	extern bool set_log_level( log_level ll, const char* category="nullum" );


	class log_control {
	public:

		/*! 
		 * Initialize the logging system. Must be called before any messages are logged
		 * 
		 * @param out ostream to log to
		 * @param default_level default logging level for all categories
		 * 
		 * @return true on success, false on failure
		 */
		static bool initialize_logging( std::ostream& out,log_level default_level );


	};

	class log_buffer : public std::streambuf {
	public:
		log_buffer( std::ostream &dest_stream );
	protected:
		int overflow(int c);
	private:
		std::ostream &dest_stream_;
	};


	class null_buffer : public std::streambuf {
	public:
		null_buffer();
	protected:
		int overflow(int c);
	};


	class null_logger :  public std::ostream {
		null_buffer null_buffer_;
	public:
		null_logger();
	};


	class logger : public std::ostream {
		log_buffer output_buffer_;
	public:
		logger( std::ostream &dest_stream );
	};

	//! log_ptr class
	/*! responsible for locking the log stream upon ctor, and holding it for 
	  the lifetime of the object.
	*/
	class log_ptr {
	public:
		/*!
		 * ctor - initialize with the real logging stream,
		 * all output will go to whatever was to the ostream
		 * set by initialize_logging above.
		 * Locking is performed.
		 * @param logger log stream to use
		 */
		log_ptr( logger* logger );
		/*!
		 * ctor - initialize with a null logging stream,
		 * all output will go to the bitbucket
		 * and locking is not performed, as
		 * there's no point in it.
		 * @param logger log stream to use
		 */
		log_ptr( null_logger* logger );
		//! deref operator
		std::ostream& operator*() const;

		/*!
		 * copy ctor, this class uses the shared_ptr pattern
		 * so that the lock is not released until all  instances
		 * all destroyed
		 */
		log_ptr( const log_ptr& ptr );

		//! dtor
		~log_ptr();
	private:
		std::ostream &stream;
		unsigned int *count_;
	
	};


}

/*!
 * This is the 'meat and potatoes' logging method.
 Use like so:
 
 <pre><code>
 (* LOG(DEBUG,"my_category") ) << "This is a test." << " It is only a test! " << std::endl;
 </pre></code>
 
 * @param ll log level
 * @param category category
 * 
 * @return a log_ptr class that holds the appropropriate (sp?) stream
 */
extern utils::log_ptr LOG( log_level ll=LOG_NOTICE, const char *category="nullum" );

#endif // _UTILS_LOG_H_
