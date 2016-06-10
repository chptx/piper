-- .trace "create.log"

PRAGMA foreign_keys = ON;

-- create all tables
CREATE TABLE entity (
id INTEGER PRIMARY KEY,
name TEXT NOT NULL,
description TEXT
);

CREATE TABLE partOf (
entity TEXT NOT NULL,
partOf TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(id),
FOREIGN KEY(partOf) REFERENCES entity(id),
PRIMARY KEY(entity, partOf)
);

CREATE TABLE synonym (
entity TEXT NOT NULL,
synonym TEXT NOT NULL UNIQUE,
FOREIGN KEY(entity) REFERENCES entity(id),
PRIMARY KEY(entity, synonym)
);

CREATE TABLE subClassOf (
entity TEXT NOT NULL,
subClassOf TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(id),
FOREIGN KEY(subClassOf) REFERENCES entity(id),
PRIMARY KEY(entity, subClassOf)
);

--CREATE TABLE definedBy (
--entity TEXT NOT NULL,
--definedBy TEXT NOT NULL,
--FOREIGN KEY(entity) REFERENCES entity(name),
--FOREIGN KEY(definedBy) REFERENCES entity(name),
--PRIMARY KEY(entity, definedBy)
--);

CREATE TABLE fromBibliography (
entity TEXT NOT NULL,
fromBibliography TEXT NOT NULL,
FOREIGN KEY(entity) REFERENCES entity(id),
FOREIGN KEY(fromBibliography) REFERENCES entity(id),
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
INSERT INTO subClassOf(entity,subClassOf)
    SELECT id,(SELECT id FROM entity WHERE name='Bibliography')
    FROM entity,bibliography_tmp WHERE NOT bibliography_tmp.name="" AND entity.name=bibliography_tmp.name;
DROP TABLE bibliography_tmp;

-- populate database - entity_mycf_doNotEdit.csv
.import entity_mycf_doNotEdit.csv entity_mycf
INSERT INTO entity(name,description) SELECT name,description FROM entity_mycf;
INSERT INTO synonym(entity,synonym) SELECT id,synonym
    FROM entity_mycf, entity WHERE NOT synonym="" AND entity_mycf.name=entity.name;
INSERT INTO subClassOf(entity,subClassOf)
    SELECT entity.id,subClassOf.id FROM entity_mycf, entity, entity AS subClassOf
    WHERE NOT entity_mycf.subClassOf_01=""
        AND entity_mycf.name=entity.name AND entity_mycf.subClassOf_01=subClassOf.name;
INSERT INTO subClassOf(entity,subClassOf)
    SELECT entity.id,subClassOf.id FROM entity_mycf, entity, entity AS subClassOf
    WHERE NOT entity_mycf.subClassOf_02=""
        AND entity_mycf.name=entity.name AND entity_mycf.subClassOf_02=subClassOf.name;
INSERT INTO partOf(entity,partOf) SELECT entity.id,partOf.id FROM entity_mycf, entity, entity AS partOf
    WHERE NOT partOf=""
        AND entity_mycf.name=entity.name AND entity_mycf.partOf=partOf.name;
DROP TABLE entity_mycf;

-- populate database - synonym.csv
.import synonym.csv synonym_tmp
INSERT INTO synonym(entity,synonym) SELECT id,synonym FROM synonym_tmp,entity
    WHERE NOT synonym=""
        AND synonym_tmp.entity=entity.name;
DROP TABLE synonym_tmp;

-- populate database - landmark.csv
.import landmark.csv landmark_tmp
INSERT INTO entity(name,description) SELECT name,description FROM landmark_tmp WHERE NOT name="";
INSERT INTO synonym(entity,synonym) SELECT id,synonym_01 AS synonym FROM landmark_tmp,entity
    WHERE NOT landmark_tmp.name="" AND NOT synonym=""
        AND landmark_tmp.name=entity.name;
INSERT INTO synonym(entity,synonym) SELECT id,synonym_02 AS synonym FROM landmark_tmp,entity
    WHERE NOT landmark_tmp.name="" AND NOT synonym=""
        AND landmark_tmp.name=entity.name;
INSERT INTO synonym(entity,synonym) SELECT id,synonym_03 AS synonym FROM landmark_tmp,entity
    WHERE NOT landmark_tmp.name="" AND NOT synonym=""
        AND landmark_tmp.name=entity.name;
INSERT INTO synonym(entity,synonym) SELECT id,synonym_04 AS synonym FROM landmark_tmp,entity
    WHERE NOT landmark_tmp.name="" AND NOT synonym=""
        AND landmark_tmp.name=entity.name;
INSERT INTO subClassOf(entity,subClassOf) SELECT id,(SELECT id FROM entity WHERE name='Landmark')
    FROM landmark_tmp,entity
    WHERE NOT landmark_tmp.name="" AND landmark_tmp.name=entity.name;
INSERT INTO partOf(entity,partOf) SELECT entity.id,partOf.id FROM landmark_tmp,entity,entity AS partOf
    WHERE NOT landmark_tmp.name="" AND NOT landmark_tmp.partOf=""
        AND landmark_tmp.name=entity.name
        AND landmark_tmp.partOf=partOf.name;
INSERT INTO fromBibliography(entity,fromBibliography) SELECT entity.id, bibliography.id
    FROM landmark_tmp, entity, entity AS bibliography
    WHERE NOT landmark_tmp.name="" AND NOT landmark_tmp.bibliography_00=""
        AND entity.name=landmark_tmp.name AND landmark_tmp.bibliography_00=bibliography.name;
INSERT INTO fromBibliography(entity,fromBibliography) SELECT entity.id, bibliography.id
    FROM landmark_tmp, entity, entity AS bibliography
    WHERE NOT landmark_tmp.name="" AND NOT landmark_tmp.bibliography_01=""
        AND entity.name=landmark_tmp.name AND landmark_tmp.bibliography_01=bibliography.name;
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
-- joint
INSERT INTO partOf(entity,partof) SELECT entity.id, joint.id
    FROM joint_extra_info_tmp, entity, entity AS joint
    WHERE NOT entityPartOfJoint_01=""
        AND entityPartOfJoint_01=entity.name AND joint_extra_info_tmp.joint=joint.name;
INSERT INTO partOf(entity,partof) SELECT entity.id, joint.id
    FROM joint_extra_info_tmp, entity, entity AS joint
    WHERE NOT entityPartOfJoint_02=""
        AND entityPartOfJoint_02=entity.name AND joint_extra_info_tmp.joint=joint.name;
INSERT INTO partOf(entity,partof) SELECT frame.id,joint.id
    FROM joint_extra_info_tmp, entity AS frame, entity AS joint
    WHERE NOT framePartOfJoint_01=""
        AND framePartOfJoint_01=frame.name AND joint_extra_info_tmp.joint=joint.name;
INSERT INTO partOf(entity,partof) SELECT frame.id,joint.id
    FROM joint_extra_info_tmp, entity AS frame, entity AS joint
    WHERE NOT framePartOfJoint_02=""
        AND framePartOfJoint_02=frame.name AND joint_extra_info_tmp.joint=joint.name;
INSERT INTO fromBibliography(entity,fromBibliography) SELECT joint.id, bibliography.id
    FROM joint_extra_info_tmp,entity AS joint, entity AS bibliography
    WHERE NOT joint_extra_info_tmp.joint="" AND NOT bibliography_00=""
        AND joint_extra_info_tmp.joint=joint.name AND bibliography.name=bibliography_00;
-- frame 01
INSERT INTO entity(name,description) SELECT framePartOfJoint_01,frameDescription_01 FROM joint_extra_info_tmp WHERE NOT framePartOfJoint_01="";
INSERT INTO subClassOf(entity,subClassOf) SELECT id,(SELECT id FROM entity WHERE name='Frame')
    FROM joint_extra_info_tmp,entity
    WHERE NOT framePartOfJoint_01=""
        AND framePartOfJoint_01=entity.name;
INSERT INTO partOf(entity,partOf)  SELECT frame.id,joint.id
    FROM joint_extra_info_tmp, entity AS frame, entity AS joint
    WHERE NOT framePartOfJoint_01="" AND NOT entityPartOfJoint_01=""
        AND frame.name=framePartOfJoint_01 AND joint.name=joint_extra_info_tmp.joint;
INSERT INTO fromBibliography(entity, fromBibliography) SELECT frame.id, bibliography.id
    FROM joint_extra_info_tmp, entity AS frame, entity AS bibliography
    WHERE NOT framePartOfJoint_01="" AND NOT bibliography_00=""
        AND frame.name=framePartOfJoint_01 AND bibliography.name=bibliography_00;
-- frame 02
INSERT INTO entity(name,description) SELECT framePartOfJoint_02,frameDescription_02 FROM joint_extra_info_tmp WHERE NOT framePartOfJoint_02="";
INSERT INTO subClassOf(entity,subClassOf) SELECT id,(SELECT id FROM entity WHERE name='Frame')
    FROM joint_extra_info_tmp,entity
    WHERE NOT framePartOfJoint_02=""
        AND framePartOfJoint_02=entity.name;
INSERT INTO partOf(entity,partOf)  SELECT frame.id,joint.id
    FROM joint_extra_info_tmp, entity AS frame, entity AS joint
    WHERE NOT framePartOfJoint_02="" AND NOT entityPartOfJoint_02=""
        AND frame.name=framePartOfJoint_02 AND joint.name=joint_extra_info_tmp.joint;
INSERT INTO fromBibliography(entity, fromBibliography) SELECT frame.id, bibliography.id
    FROM joint_extra_info_tmp, entity AS frame, entity AS bibliography
    WHERE NOT framePartOfJoint_02="" AND NOT bibliography_00=""
        AND frame.name=framePartOfJoint_02 AND bibliography.name=bibliography_00;
-- Need for frame synonyms ?

DROP TABLE joint_extra_info_tmp;

--Addition of the notion of anatomical region

-- populate database - regions.csv
.import regions.csv regions
INSERT INTO entity(name,description) SELECT name,description FROM regions;
INSERT INTO synonym(entity,synonym) SELECT id,synonym
    FROM regions, entity WHERE NOT synonym="" AND regions.name=entity.name;
INSERT INTO subClassOf(entity,subClassOf)
    SELECT entity.id,subClassOf.id FROM regions, entity, entity AS subClassOf
    WHERE NOT regions.subClassOf_01=""
        AND regions.name=entity.name AND regions.subClassOf_01=subClassOf.name;
INSERT INTO subClassOf(entity,subClassOf)
    SELECT entity.id,subClassOf.id FROM regions, entity, entity AS subClassOf
    WHERE NOT regions.subClassOf_02=""
        AND regions.name=entity.name AND regions.subClassOf_02=subClassOf.name;
INSERT INTO partOf(entity,partOf) SELECT entity.id,partOf.id FROM regions, entity, entity AS partOf
    WHERE NOT partOf=""
        AND regions.name=entity.name AND regions.partOf=partOf.name;
DROP TABLE regions;

-- populate database - regional_part.csv
.import regional_part.csv regional_part
INSERT INTO partOf(entity,partOf) SELECT entity.id,partOf.id FROM regional_part, entity, entity AS partOf
    WHERE regional_part.entity = entity.name AND regional_part.partOf = partOf.name;
DROP TABLE regional_part;




.tables
.schema
