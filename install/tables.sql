\connect template1

drop database ezpos;

create database ezpos;

\connect ezpos

create sequence items_seq;
create table items (
	id integer default nextval('items_seq') primary key,
	code text not null,
	descrip text not null,
	onhand int not null,
	um text not null,
	price numeric not null
);

create index items_indx1 on items(id,onhand);
create index items_indx2 on items(code);

create table item_codes (
	code text not null,
	item integer not null references items(id)
		on delete cascade 
		on update cascade
);
create index item_codes_indx1 on item_codes(item);
create index item_codes_indx2 on item_codes(code);

create sequence payment_methods_seq;
create table payment_methods (
	id integer default nextval('payment_methods_seq') primary key,
	name text
);

create unique index payment_indx1 on payment_methods(name);

insert into payment_methods ( name ) values ( 'Credit Card');
insert into payment_methods ( name ) values ( 'Credit Card');
insert into payment_methods ( name ) values ( 'CASH');

create sequence sales_seq;
create table sales (
	id integer default nextval('sales_seq') primary key,
	sale_date timestamp not null default now(),
	payment_method integer not null references payment_methods(id)
		on delete NO ACTION
		on update CASCADE
);

create table sales_items (
	id integer default nextval('items_seq') primary key,
	sale integer  not null references sales(id)
		on delete cascade
		on update cascade,
	code text not null,
	descrip text not null,
	qty int not null,
	um text not null,
	price numeric not null
);

create table barcodes ( code text, item text );

CREATE FUNCTION so_qty(text) RETURNS real AS '
DECLARE
    ret real;
    p_item alias for $1;
BEGIN
    select into ret qty from soitems where item = $1;
    IF NOT FOUND THEN
       ret := 0;
    END IF;
    return ret;
END;'
   language 'plpgsql';


create table  soitems ( item text, qty real );

create index soitems_indx1 on soitems(item);

-- insert into items select nextval('items_seq'),item,descrip2,onhand,unitmeasre,price from inv where descrip2 != '' and unitmeasre !='';

-- insert into item_codes select code from items;
-- update items set code = trim(both ' ' from code)




-- delete from item_codes where code in ( select code from item_codes group by code having 1 < count(code) );
-- create unique index item_codes_indx1 on item_codes(code);

-- delete from sbt_items where item in ( select item from sbt_items group by item having 1 < count(item) );

--psql -hpostgres ezpos  -c '\d item_codes' | gen_table_header.pl | sed 's/bc-server\///' > ../include/sql/tables/item_codes.h
