bin_PROGRAMS = ezpos

ezpos_SOURCES = ezpos.cc mainframe.cc log.cc

SUBDIRS = sql

INCLUDES = -I../  -I@top_srcdir@/include

CXXFLAGS = -Wall $(OPTIMIZATION) $(WX_CXXFLAGS)

LDADD = \
sql/libsql.a \
$(WX_LIBS) 


