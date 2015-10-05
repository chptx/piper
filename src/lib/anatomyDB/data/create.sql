.mode csv
.import synonym.csv synonym_tmp
.import entity_mycf_doNotEdit.csv entity_mycf
.import class.csv class

-- create primary and foreign key
CREATE TABLE entity (
name TEXT NOT NULL,
description TEXT,
PRIMARY KEY (name)
);
INSERT INTO entity SELECT name,description FROM entity_mycf;

CREATE TABLE synonym (
entity TEXT NOT NULL,
synonym TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name)
);
INSERT INTO synonym SELECT name,synonym FROM entity_mycf;
INSERT INTO synonym SELECT entity,synonym FROM synonym_tmp;

CREATE TABLE partOf (
entity TEXT NOT NULL,
partOf TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name),
FOREIGN KEY(partOf) REFERENCES entity(name),
PRIMARY KEY (entity, partOf)
);
INSERT INTO partOf SELECT name,partOf FROM entity_mycf;

CREATE TABLE subClassOf (
entity TEXT NOT NULL,
subClassOf TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name),
FOREIGN KEY(subClassOf) REFERENCES class(name),
PRIMARY KEY (entity, subClassOf)
);
INSERT INTO subClassOf SELECT name,subClassOf FROM entity_mycf;


DROP TABLE entity_mycf;
DROP TABLE synonym_tmp;

.tables
.schema
