PRAGMA foreign_keys = ON;

-- create all tables
CREATE TABLE class (
name TEXT NOT NULL,
description TEXT,
PRIMARY KEY (name)
);

CREATE TABLE entity (
name TEXT NOT NULL,
description TEXT,
PRIMARY KEY (name)
);

CREATE TABLE partOf (
entity TEXT NOT NULL,
partOf TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name),
FOREIGN KEY(partOf) REFERENCES entity(name),
PRIMARY KEY (entity, partOf)
);

CREATE TABLE synonym (
entity TEXT NOT NULL,
synonym TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name)
);

CREATE TABLE subClassOf (
entity TEXT NOT NULL,
subClassOf TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name),
FOREIGN KEY(subClassOf) REFERENCES class(name),
PRIMARY KEY (entity, subClassOf)
);

.mode csv

-- populate tables - class.csv
.import class.csv class_tmp
INSERT INTO class(name,description) SELECT name,description FROM class_tmp;
DROP TABLE class_tmp;

-- populate tables - entity_mycf_doNotEdit.csv
.import entity_mycf_doNotEdit.csv entity_mycf
INSERT INTO entity(name,description) SELECT name,description FROM entity_mycf;
INSERT INTO synonym(entity,synonym) SELECT name,synonym FROM entity_mycf WHERE NOT synonym="";
INSERT INTO partOf(entity,partOf) SELECT name,partOf FROM entity_mycf WHERE NOT partOf="";
INSERT INTO subClassOf(entity,subClassOf) SELECT name,subClassOf FROM entity_mycf  WHERE NOT subClassOf="";
DROP TABLE entity_mycf;

-- populate tables - synonym.csv
.import synonym.csv synonym_tmp
INSERT INTO synonym(entity,synonym) SELECT entity,synonym FROM synonym_tmp WHERE NOT synonym="";
DROP TABLE synonym_tmp;

.tables
.schema
