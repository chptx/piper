.mode csv
.import entity.csv entity_tmp
.import synonym.csv synonym_tmp
.import class.csv class
.import partOf.csv partOf_tmp
.import subClassOf.csv subClassOf_tmp

-- create primary and foreign key
CREATE TABLE entity (
name TEXT NOT NULL,
description TEXT,
PRIMARY KEY (name)
);
INSERT INTO entity SELECT * FROM entity_tmp;
DROP TABLE entity_tmp;

CREATE TABLE synonym (
entity TEXT NOT NULL,
synonym TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name)
);
INSERT INTO synonym SELECT * FROM synonym_tmp;
DROP TABLE synonym_tmp;

CREATE TABLE partOf (
entity TEXT NOT NULL,
partOf TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name),
FOREIGN KEY(partOf) REFERENCES entity(name),
PRIMARY KEY (entity, partOf)
);
INSERT INTO partOf SELECT * FROM partOf_tmp;
DROP TABLE partOf_tmp;

CREATE TABLE subClassOf (
entity TEXT NOT NULL,
subClassOf TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name),
FOREIGN KEY(subClassOf) REFERENCES entity(name),
PRIMARY KEY (entity, subClassOf)
);
INSERT INTO subClassOf SELECT * FROM subClassOf_tmp;
DROP TABLE subClassOf_tmp;

.tables
.schema
