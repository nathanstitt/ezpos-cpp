bin_PROGRAMS = ezpos

ezpos_SOURCES = \
ezpos.cc \
sale_frame.cc \
control_frame.cc \
control_panel.cc \
log.cc item.cc \
item_lookup_panel.cc \
item_lookup_dialog.cc \
sp_ctrl_panel.cc \
sp_total_panel.cc \
sp_item_grid.cc \
payment_dialog.cc \
labels_frame.cc \
labels_panel.cc \
doubledlg.cc \
inventory_frame.cc \
inventory_panel.cc

INCLUDES = -I../  -I@top_srcdir@/include 

CXXFLAGS = -Wall -g $(WX_CXXFLAGS)

LDADD = \
$(WX_LIBS) \
$(TMPLSQL_LIBS) \
/usr/lib/libbarcode.a \
/usr/lib/libcups.a

