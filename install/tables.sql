\connect template1

drop database ezpos;

create database ezpos;

\connect ezpos

create sequence items_seq;
create table items (
	id integer default nextval('items_seq') primary key,
	description text not null,
	onhand int not null,
	um text not null,
	inactive bool not null default 'f'
);

create index items_deactive_indx on items(deactive);


create table item_codes (
	code text not null,
	item integer not null references items(id)
		on delete cascade 
		on update cascade
);


insert into items select nextval('items_seq'),descrip2,onhand,unitmeasre from sbt_items where descrip2 != '' and unitmeasre !='';
insert into item_codes select item,(select id from items where items.description=sbt_items.descrip2 limit 1) from sbt_items where descrip2 != '' and unitmeasre !='';
delete from item_codes where code in ( select code from item_codes group by code having 1 < count(code) );
create unique index item_codes_indx1 on item_codes(code);

delete from sbt_items where item in ( select item from sbt_items group by item having 1 < count(item) );

psql -hpostgres ezpos  -c '\d item_codes' | gen_table_header.pl | sed 's/bc-server\///' > ../include/sql/tables/item_codes.h