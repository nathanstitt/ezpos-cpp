bin_PROGRAMS = ezpos

ezpos_SOURCES = ezpos.cc sale_frame.cc control_frame.cc control_panel.cc log.cc item.cc item_lookup_panel.cc item_lookup_dialog.cc

INCLUDES = -I../  -I@top_srcdir@/include $(TMPLSQL_CFLAGS)

CXXFLAGS = -Wall $(OPTIMIZATION) $(WX_CXXFLAGS)

LDADD = \
$(WX_LIBS) \
$(TMPLSQL_LIBS)


