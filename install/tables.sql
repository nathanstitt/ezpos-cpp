create sequence items_seq;
create table items (
	id integer default nextval('items_seq') primary key,
	description text not null,
	onhand int not null,
	um text not null,
	deactive bool not null default 'f'
);

create index items_deactive_indx on items(deactive);


create table item_identity (
	identity text not null,
	item integer not null references items(id)
		on delete cascade 
		on update cascade
);


create  function maxoidhash(text)
        returns text as
        'select max(identity) from item_identity where identity= $1'
        language 'sql';


insert into items select nextval('items_seq'),descrip2,onhand,unitmeasre from test where descrip2 != '';

insert into item_identity select item,(select id from items where items.description=test.descrip2 limit 1) from test where descrip2 != '';

delete from item_identity where identity in ( select identity from item_identity group by identity having 1 < count(identity) );
create unique index idna on item_identity(identity);