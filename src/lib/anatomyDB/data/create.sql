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
FOREIGN KEY(entity) REFERENCES entity(name),
PRIMARY KEY (entity, synonym)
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

-- populate database - class.csv
.import class.csv class_tmp
INSERT INTO class(name,description) SELECT name,description FROM class_tmp;
DROP TABLE class_tmp;

-- populate database - entity_mycf_doNotEdit.csv
.import entity_mycf_doNotEdit.csv entity_mycf
INSERT INTO entity(name,description) SELECT name,description FROM entity_mycf;
INSERT INTO synonym(entity,synonym) SELECT name,synonym FROM entity_mycf WHERE NOT synonym="";
INSERT INTO subClassOf(entity,subClassOf) SELECT name,subClassOf_01 FROM entity_mycf  WHERE NOT subClassOf_01="";
INSERT INTO subClassOf(entity,subClassOf) SELECT name,subClassOf_02 FROM entity_mycf  WHERE NOT subClassOf_02="";
INSERT INTO partOf(entity,partOf) SELECT name,partOf FROM entity_mycf WHERE NOT partOf="";
DROP TABLE entity_mycf;

-- populate database - synonym.csv
.import synonym.csv synonym_tmp
INSERT INTO synonym(entity,synonym) SELECT entity,synonym FROM synonym_tmp WHERE NOT synonym="";
DROP TABLE synonym_tmp;

-- populate database - landmark.csv
.import landmark.csv landmark
INSERT INTO entity(name,description) SELECT name,description FROM landmark WHERE NOT name="";
INSERT INTO synonym(entity,synonym) SELECT name,synonym_01 FROM landmark WHERE NOT name="" AND NOT synonym_01="";
INSERT INTO synonym(entity,synonym) SELECT name,synonym_02 FROM landmark WHERE NOT name="" AND NOT synonym_02="";
INSERT INTO subClassOf(entity,subClassOf) SELECT name,subClassOf FROM landmark WHERE NOT name="" AND NOT subClassOf="";
INSERT INTO partOf(entity,partOf) SELECT name,partOf FROM landmark WHERE NOT name="" AND NOT partOf="";
DROP TABLE landmark;

-- populate database - partOfJoint.csv
.import partOfJoint.csv partOfJoint
INSERT INTO partOf(entity,partof) SELECT partOfJoint_01, joint FROM partOfJoint WHERE NOT partOfJoint_01="";
INSERT INTO partOf(entity,partof) SELECT partOfJoint_02, joint FROM partOfJoint WHERE NOT partOfJoint_02="";
INSERT INTO partOf(entity,partof) SELECT partOfJoint_03, joint FROM partOfJoint WHERE NOT partOfJoint_03="";
DROP TABLE partOfJoint;

.tables
.schema
