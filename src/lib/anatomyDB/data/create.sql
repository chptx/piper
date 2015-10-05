.mode csv
.import synonym.csv synonym_tmp
.import entity_mycf_doNotEdit.csv entity_mycf

PRAGMA foreign_keys = ON;

-- table class
CREATE TABLE class (
name TEXT NOT NULL,
description TEXT,
PRIMARY KEY (name)
);
.import class.csv class_tmp
INSERT INTO class(name,description) SELECT name,description FROM class_tmp;
DROP TABLE class_tmp;

-- table entity
CREATE TABLE entity (
name TEXT NOT NULL,
description TEXT,
PRIMARY KEY (name)
);
INSERT INTO entity(name,description) SELECT name,description FROM entity_mycf;

CREATE TABLE synonym (
entity TEXT NOT NULL,
synonym TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name)
);
INSERT INTO synonym(entity,synonym) SELECT name,synonym FROM entity_mycf WHERE NOT synonym="";
INSERT INTO synonym(entity,synonym) SELECT entity,synonym FROM synonym_tmp WHERE NOT synonym="";

CREATE TABLE partOf (
entity TEXT NOT NULL,
partOf TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name),
FOREIGN KEY(partOf) REFERENCES entity(name),
PRIMARY KEY (entity, partOf)
);
INSERT INTO partOf(entity,partOf) SELECT name,partOf FROM entity_mycf WHERE NOT partOf="";

CREATE TABLE subClassOf (
entity TEXT NOT NULL,
subClassOf TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name),
FOREIGN KEY(subClassOf) REFERENCES class(name),
PRIMARY KEY (entity, subClassOf)
);
INSERT INTO subClassOf(entity,subClassOf) SELECT name,subClassOf FROM entity_mycf  WHERE NOT subClassOf="";

DROP TABLE entity_mycf;
DROP TABLE synonym_tmp;

.tables
.schema
