#!/bin/sh

psql ezpos -c "SELECT sum( (select count(*) from sales_items where sale=sales.id)  ) as Number_of_Sales,  sum ( (select sum(price*qty) from sales_items where sale=sales.id) ) as Total_Sold, sum( (select sum(tax) from sales_items where sale=sales.id) ) as Tax_Collected from sales"