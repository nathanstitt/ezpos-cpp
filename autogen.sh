#!/bin/sh
if [ $1 ]; then
	cd $1
fi

aclocal
autoheader
automake --add-missing
autoconf

#./configure --enable-debug
