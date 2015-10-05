.trace "create.log"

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
.explain
.bail ON

-- populate tables - class.csv
.import class.csv class_tmp
INSERT INTO class(name,description) SELECT name,description FROM class_tmp;
DROP TABLE class_tmp;

-- populate tables - entity_mycf_doNotEdit.csv
.import entity_mycf_doNotEdit.csv entity_mycf
INSERT INTO entity(name,description) SELECT name,description FROM entity_mycf;
INSERT INTO synonym(entity,synonym) SELECT name,synonym FROM entity_mycf WHERE NOT synonym="";
INSERT INTO subClassOf(entity,subClassOf) SELECT name,subClassOf FROM entity_mycf  WHERE NOT subClassOf="";
INSERT INTO partOf(entity,partOf) SELECT name,partOf FROM entity_mycf WHERE NOT partOf="";

DROP TABLE entity_mycf;

-- populate tables - synonym.csv
.import synonym.csv synonym_tmp
INSERT INTO synonym(entity,synonym) SELECT entity,synonym FROM synonym_tmp WHERE NOT synonym="";
DROP TABLE synonym_tmp;

-- populate tables - landmark.csv
.import landmark.csv landmark
INSERT INTO entity(name,description) SELECT name,description FROM landmark WHERE NOT name="";
INSERT INTO synonym(entity,synonym) SELECT name,synonym_01 FROM landmark WHERE NOT name="" AND NOT synonym_01="";
INSERT INTO synonym(entity,synonym) SELECT name,synonym_02 FROM landmark WHERE NOT name="" AND NOT synonym_02="";
INSERT INTO subClassOf(entity,subClassOf) SELECT name,subClassOf FROM landmark WHERE NOT name="" AND NOT subClassOf="";
INSERT INTO partOf(entity,partOf) SELECT name,partOf FROM landmark WHERE NOT name="" AND NOT partOf="";
DROP TABLE landmark;

.tables
.schema
