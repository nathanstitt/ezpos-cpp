#!/bin/sh

echo Non MISC Items

psql ezpos -c "SELECT code,count(distinct(sale)) as num_sales,(select substr(descrip,0,30) from sales_items a where a.code = b.code limit 1) as description,sum(qty) as num_sold,sum(price*qty) as ttl_sale from sales_items b where upper(code) not like 'MISC%' group by b.code"

echo MISC Items

psql ezpos -c "SELECT sale as sale_id,(select name from payment_methods where id=(select payment_method from sales where id=sale)) as Payment,(select to_char(sale_date,'Dy HH12:MI:SS') from sales where id=sale ) as date, code,substr(descrip,0,35) as description,qty,price from sales_items where upper(code) like 'MISC%'"