#!/bin/sh

LINE="-------------------------------------------------"
if  [ x$1 == x ]; then
    echo "Usage: load.sh 'sono to set qty from'"
    exit 0
fi

BASE_URL="http://server.office.allmed.net/sbt"

if [ x$2 != x ]; then
    BASE_URL=$2
fi

echo BASE URL IS: $BASE_URL

echo $LINE
echo "Now downloading: $BASE_URL/ARDATA1/ARINVT01.DBF"
echo $LINE
curl {$BASE_URL}/ARDATA1/ARINVT01.DBF > /tmp/arinvt.dbf
echo $LINE
echo "Now importing -- this will take a (very) long time"
echo $LINE
sleep 2
dbf2pg -f -vv -t arinvt -c  -d ezpos /tmp/arinvt.dbf

psql ezpos -c "UPDATE arinvt set item=trim(both ' ' from item ),descrip2=trim(both ' ' from descrip2),unitms=trim(both ' ' from unitms)"

psql ezpos -c "delete from items"

psql ezpos -c "select setval('items_seq',1)"

psql ezpos -c "insert into items select nextval('items_seq'),trim(both ' ' from item),trim(both ' ' from descrip2), onhand,trim(both ' ' from unitmeasre),price from arinvt where descrip2 != '' and unitmeasre !=''"

psql ezpos -c "insert into item_codes select code,id from items"

psql ezpos -c "insert into item_codes select code,(select id from items where code=barcodes.item) from barcodes"

psql ezpos -c "update items set onhand = 0"

psql ezpos -c "delete from sales"

rm /tmp/arinvt.dbf

echo $LINE
echo Finished import
echo $LINE
curl {$BASE_URL}/SODATA1/SOTRAN01.DBF > /tmp/sotran.dbf
echo $LINE
echo "Now downloading: $BASE_URL/SODATA1/SOTRAN01.DBF"
echo $LINE

echo $LINE
echo "Now importing -- this will take a (very) long time"
echo $LINE
sleep 2
dbf2pg -f -vv -t sotran -c  -d ezpos /tmp/sotran.dbf

psql ezpos -c "delete from soitems"

psql ezpos -c "insert into soitems select trim(both ' ' from item),qtyord from sotran where trim(both ' ' from sono) = '$1'"

echo $LINE
echo "Now updateing on hand quantity -- this will also take a (very) long time"
echo $LINE
psql ezpos -c "update items set onhand = so_qty( items.code )"

rm /tmp/sotran.dbf
echo $LINE
echo Finish
echo $LINE
