-- .trace "create.log"

PRAGMA foreign_keys = ON;

-- create all tables
CREATE TABLE entity (
name TEXT NOT NULL,
description TEXT,
PRIMARY KEY(name)
);

CREATE TABLE partOf (
entity TEXT NOT NULL,
partOf TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name),
FOREIGN KEY(partOf) REFERENCES entity(name),
PRIMARY KEY(entity, partOf)
);

CREATE TABLE synonym (
entity TEXT NOT NULL,
synonym TEXT NOT NULL UNIQUE,
FOREIGN KEY(entity) REFERENCES entity(name),
PRIMARY KEY(entity, synonym)
);

CREATE TABLE subClassOf (
entity TEXT NOT NULL,
subClassOf TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name),
FOREIGN KEY(subClassOf) REFERENCES entity(name),
PRIMARY KEY(entity, subClassOf)
);

CREATE TABLE definedBy (
entity TEXT NOT NULL,
definedBy TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name),
FOREIGN KEY(definedBy) REFERENCES entity(name),
PRIMARY KEY(entity, definedBy)
);

CREATE TABLE fromBibliography (
entity TEXT NOT NULL,
fromBibliography TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(name),
FOREIGN KEY(fromBibliography) REFERENCES entity(name),
PRIMARY KEY(entity, fromBibliography)
);

.mode csv
.bail ON

-- populate database - class.csv
.import class.csv class_tmp
INSERT INTO entity(name,description) SELECT name,description FROM class_tmp;
DROP TABLE class_tmp;

-- populate database - bibliography.csv
.import bibliography.csv bibliography_tmp
INSERT INTO entity(name,description) SELECT name,description FROM bibliography_tmp;
INSERT INTO subClassOf(entity,subClassOf) SELECT name,'Bibliography' FROM bibliography_tmp WHERE NOT name="";
DROP TABLE bibliography_tmp;

-- populate database - entity_mycf_doNotEdit.csv
.import entity_mycf_doNotEdit.csv entity_mycf
INSERT INTO entity(name,description) SELECT name,description FROM entity_mycf;
INSERT INTO synonym(entity,synonym) SELECT name,synonym FROM entity_mycf WHERE NOT synonym="";
INSERT INTO subClassOf(entity,subClassOf) SELECT name,subClassOf_01 FROM entity_mycf  WHERE NOT subClassOf_01="";
INSERT INTO subClassOf(entity,subClassOf) SELECT name,subClassOf_02 FROM entity_mycf  WHERE NOT subClassOf_02="";
INSERT INTO partOf(entity,partOf) SELECT name,partOf FROM entity_mycf WHERE NOT partOf="";
DROP TABLE entity_mycf;

-- populate database - entity.csv
.import entity_user.csv entity_user
INSERT INTO entity(name,description) SELECT name,description FROM entity_user;
INSERT INTO synonym(entity,synonym) SELECT name,synonym FROM entity_user WHERE NOT synonym="";
INSERT INTO subClassOf(entity,subClassOf) SELECT name,subClassOf_01 FROM entity_user  WHERE NOT subClassOf_01="";
INSERT INTO subClassOf(entity,subClassOf) SELECT name,subClassOf_02 FROM entity_user  WHERE NOT subClassOf_02="";
INSERT INTO partOf(entity,partOf) SELECT name,partOf FROM entity_user WHERE NOT partOf="";
DROP TABLE entity_user;

-- populate database - synonym.csv
.import synonym.csv synonym_tmp
INSERT INTO synonym(entity,synonym) SELECT entity,synonym FROM synonym_tmp WHERE NOT synonym="";
DROP TABLE synonym_tmp;

-- populate database - landmark.csv
.import landmark.csv landmark_tmp
INSERT INTO entity(name,description) SELECT name,description FROM landmark_tmp WHERE NOT name="";
INSERT INTO synonym(entity,synonym) SELECT name,synonym_01 FROM landmark_tmp WHERE NOT name="" AND NOT synonym_01="";
INSERT INTO synonym(entity,synonym) SELECT name,synonym_02 FROM landmark_tmp WHERE NOT name="" AND NOT synonym_02="";
INSERT INTO synonym(entity,synonym) SELECT name,synonym_03 FROM landmark_tmp WHERE NOT name="" AND NOT synonym_03="";
INSERT INTO synonym(entity,synonym) SELECT name,synonym_04 FROM landmark_tmp WHERE NOT name="" AND NOT synonym_04="";
INSERT INTO subClassOf(entity,subClassOf) SELECT name,'Landmark' FROM landmark_tmp WHERE NOT name="";
INSERT INTO partOf(entity,partOf) SELECT name,partOf FROM landmark_tmp WHERE NOT name="" AND NOT partOf="";
INSERT INTO fromBibliography(entity,fromBibliography) SELECT name, bibliography_00 FROM landmark_tmp WHERE NOT name="" AND NOT bibliography_00="";
INSERT INTO fromBibliography(entity,fromBibliography) SELECT name, bibliography_01 FROM landmark_tmp WHERE NOT name="" AND NOT bibliography_01="";
DROP TABLE landmark_tmp;

-- populate database - frames.csv
--.import frames.csv frames_tmp
--INSERT INTO entity(name,description) SELECT name,description FROM frames_tmp WHERE NOT name="";
--INSERT INTO synonym(entity,synonym) SELECT name,synonym_01 FROM frames_tmp WHERE NOT name="" AND NOT synonym_01="";
--INSERT INTO subClassOf(entity,subClassOf) SELECT name,'Frame' FROM frames_tmp WHERE NOT name="" AND NOT subClassOf="";
--INSERT INTO partOf(entity,partOf)  SELECT name,partOf FROM frames_tmp WHERE NOT name="" AND NOT partOf="";
--INSERT INTO fromBibliography(entity, fromBibliography) SELECT name, bibliography_00 FROM frames_tmp WHERE NOT name="" AND NOT bibliography_00="";
--INSERT INTO fromBibliography(entity, fromBibliography) SELECT name, bibliography_01 FROM frames_tmp WHERE NOT name="" AND NOT bibliography_01="";
--INSERT INTO definedBy(entity,definedBy) SELECT name, definedBy_01 FROM frames_tmp WHERE NOT name="" AND NOT definedBy_01="";
--INSERT INTO definedBy(entity,definedBy) SELECT name, definedBy_02 FROM frames_tmp WHERE NOT name="" AND NOT definedBy_02="";
--INSERT INTO definedBy(entity,definedBy) SELECT name, definedBy_03 FROM frames_tmp WHERE NOT name="" AND NOT definedBy_03="";
--INSERT INTO definedBy(entity,definedBy) SELECT name, definedBy_04 FROM frames_tmp WHERE NOT name="" AND NOT definedBy_04="";
--INSERT INTO definedBy(entity,definedBy) SELECT name, definedBy_05 FROM frames_tmp WHERE NOT name="" AND NOT definedBy_05="";
--DROP TABLE frames_tmp;

-- populate database - joint_extra_info.csv
.import joint_extra_info.csv joint_extra_info_tmp
INSERT INTO partOf(entity,partof) SELECT entityPartOfJoint_01, joint FROM joint_extra_info_tmp WHERE NOT entityPartOfJoint_01="";
INSERT INTO partOf(entity,partof) SELECT entityPartOfJoint_02, joint FROM joint_extra_info_tmp WHERE NOT entityPartOfJoint_02="";
INSERT INTO entity(name,description) SELECT framePartOfJoint_01,frameDescription_01 FROM joint_extra_info_tmp WHERE NOT framePartOfJoint_01="";
INSERT INTO subClassOf(entity,subClassOf) SELECT framePartOfJoint_01,'Frame' FROM joint_extra_info_tmp WHERE NOT framePartOfJoint_01="";
INSERT INTO partOf(entity,partOf)  SELECT framePartOfJoint_01,entityPartOfJoint_01 FROM joint_extra_info_tmp WHERE NOT framePartOfJoint_01="" AND NOT entityPartOfJoint_01="";
INSERT INTO fromBibliography(entity, fromBibliography) SELECT framePartOfJoint_01, bibliography_00 FROM joint_extra_info_tmp WHERE NOT framePartOfJoint_01="" AND NOT bibliography_00="";
INSERT INTO entity(name,description) SELECT framePartOfJoint_02,frameDescription_02 FROM joint_extra_info_tmp WHERE NOT framePartOfJoint_02="";
INSERT INTO subClassOf(entity,subClassOf) SELECT framePartOfJoint_02, 'Frame' FROM joint_extra_info_tmp WHERE NOT framePartOfJoint_02="";
INSERT INTO partOf(entity,partOf)  SELECT framePartOfJoint_02,entityPartOfJoint_02 FROM joint_extra_info_tmp WHERE NOT framePartOfJoint_02="" AND NOT entityPartOfJoint_02="";
INSERT INTO fromBibliography(entity, fromBibliography) SELECT framePartOfJoint_02, bibliography_00 FROM joint_extra_info_tmp WHERE NOT framePartOfJoint_02="" AND NOT bibliography_00="";
-- Need for frame synonyms ?

INSERT INTO partOf(entity,partof) SELECT framePartOfJoint_01, joint FROM joint_extra_info_tmp WHERE NOT framePartOfJoint_01="";
INSERT INTO partOf(entity,partof) SELECT framePartOfJoint_02, joint FROM joint_extra_info_tmp WHERE NOT framePartOfJoint_02="";
INSERT INTO fromBibliography(entity,fromBibliography) SELECT joint, bibliography_00 FROM joint_extra_info_tmp WHERE NOT joint="" AND NOT bibliography_00="";
DROP TABLE joint_extra_info_tmp;

.tables
.schema
