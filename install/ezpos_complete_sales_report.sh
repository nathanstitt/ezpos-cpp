#!/bin/sh

psql ezpos -P format=u -P fieldsep='|' -c "SELECT sale as sale_id,(select name from payment_methods where id=(select payment_method from sales where id=sale)) as Payment,(select to_char(sale_date,'YYYY-MM-DD HH12:MI:SS') from sales where id=sale ) as date, code,substr(descrip,0,35) as description,qty,price,tax,(price+tax)*qty as total from sales_items order by code"
