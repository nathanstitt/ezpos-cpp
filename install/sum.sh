#!/bin/sh

psql ezpos -c "SELECT extract(day from sale_date) as Date, sum( (select count(*) from sales_items where sale=sales.id)  ) as Number_of_Sales,  sum ( (select sum(price*qty) from sales_items where sale=sales.id) ) as Total_Sold from sales group by Date"