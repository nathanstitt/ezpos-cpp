#!/bin/sh


SONO=
BASE_URL="http://server.office.allmed.net/sbt/ARDATA1/ARINVT01.DBF"
while getopts u:s: opt
do
    case "$opt" in
      s)  SONO="$OPTARG";;
      u)  BASE_URL="$OPTARG";;
      \?)		# unknown flag
      	  echo >&2 \
	  "usage: $0 [-s sono to set qty to ] [-u base url to download from ]"
	  exit 1;;
    esac
done

LINE="-------------------------------------------------"

echo $LINE
echo "Now downloading: $BASE_URL"
echo $LINE
curl {$BASE_URL}> /tmp/arinvt.dbf
echo $LINE
echo "Now importing -- this will take a (very) long time"
echo $LINE
sleep 2
dbf2pg -f -vv -t arinvt -c  -d ezpos /tmp/arinvt.dbf

psql ezpos -a -c "UPDATE pg_class set reltriggers=0 where relname = 'item_codes'"

psql ezpos -a -c "delete from items"

psql ezpos -a -c "select setval('items_seq',1)"

psql ezpos -a -c "insert into items select nextval('items_seq'), item, descrip2, onhand, unitmeasre, price from arinvt where descrip2 != '' and unitmeasre !=''"

psql ezpos -a -c "insert into item_codes select code,id from items"

psql ezpos -a -c "insert into item_codes select code,(select id from items where code=barcodes.item) from barcodes"

psql ezpos -a -c "update items set onhand = 0"

psql ezpos -a -c "delete from sales"

psql ezpos -a -c "UPDATE pg_class set reltriggers=count(*) from pg_trigger where pg_class.oid=tgrelid and relname='item_codes'"

rm /tmp/arinvt.dbf

echo $LINE
echo Finished import
echo $LINE

if  [ x$SONO != x ]; then

    curl {$BASE_URL}/SODATA1/SOTRAN01.DBF > /tmp/sotran.dbf
    echo $LINE
    echo "Now downloading: $BASE_URL/SODATA1/SOTRAN01.DBF"
    echo $LINE

    echo $LINE
    echo "Now importing -- this will take a (very) long time"
    echo $LINE
    sleep 2
    dbf2pg -f -vv -t sotran -c -d ezpos /tmp/sotran.dbf

    psql ezpos -a -c "delete from soitems"

    psql ezpos -a -c "update sotran set sono = trim(both ' ' from sono)"

    psql ezpos -a -c "insert into soitems select item,qtyord from sotran where sono = '$SONO'"

    echo $LINE
    echo "Now updateing on hand quantity -- this will also take a (very) long time"
    echo $LINE
    psql ezpos -a -c "update items set onhand = so_qty( items.code )"

    rm /tmp/sotran.dbf
    echo $LINE
    echo Finish
    echo $LINE

fi
