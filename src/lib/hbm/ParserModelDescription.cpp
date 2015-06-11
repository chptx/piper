#include "ParserModelDescription.h"


using namespace std;
namespace piper {
	namespace hbm {
		namespace parser {




			ParserModelDescription::ParserModelDescription( const string& file, ParserContext& context) {
				tinyxml2::XMLDocument model;
				model.LoadFile(file.c_str());
				if (model.Error()) {
					cerr << "[FAILED] Load model file: " << file << endl;
					if(model.ErrorName())    cerr << model.ErrorName() << endl;
					if(model.GetErrorStr1()) cerr << model.GetErrorStr1() << endl;
					if(model.GetErrorStr2()) cerr << model.GetErrorStr2() << endl;
					return;
				}
				tinyxml2::XMLElement* element;
				//
				element = model.FirstChildElement("model_description");

				element = element->FirstChildElement();
				while (element!=nullptr) {// asso for piper entity
					string cur=element->Value();
					if (cur == "entity") {// asso for piper entity
						AssociationEntity* newass=new AssociationEntity();
						newass->parseXml( element);
						context.association.push_back( newass);
					}
					if (cur == "landmarks" ){ //asso for landmark entity
						AssociationLandmarks* newass=new AssociationLandmarks();
						newass->parseXml( element);
						context.association.push_back( newass);
					}
					if (cur == "controlPoint" ){ //asso for controlpoint entity
						AssociationLandmarks* newass=new AssociationLandmarks();
						newass->parseXml( element);
						context.association.push_back( newass);
					}
					if (cur == "joint" ){ //asso for landmark entity
						AssociationJoint* newass=new AssociationJoint();
						newass->parseXml( element);
						context.association.push_back( newass);
					}
					if (cur == "parameter" ){ //asso for modelparameter
						Term* newterm = context.facTerm.Create( cur);
						newterm->parseXml( element, &context);
					}
					element = element->NextSiblingElement();
				}
				//
			}


			void AssociationEntity::parseXml( tinyxml2::XMLElement* element) {
				type = TYPE::ENTITY;
				name = element->Attribute("name");
				element = element->FirstChildElement("keyword");
				entity_idf = keywordParseXml( element);
				if (name=="Auto")
					setAuto();
			}

			void AssociationEntity::fillMetadata( Metadata& metadata, FEModel* femodel) {
				if (entity_idf.size()>0) {
					Entity newentity;
					// based on keyword, get type of mesh component
					for (vector<IdFormat>::const_iterator it=entity_idf.begin(); it!=entity_idf.end(); ++it) {
						if (!GroupGroups::isRegisteredIdFormat( *it)) {
							stringstream str;
							str << "[FAILED] For entity: " << name << endl;
							str << " Group (" << it->m_k() <<"-"<<it->m_id().m_id()<<"-"<<it->m_id().m_idstr() <<") is not defined in model"<<endl;
							throw std::runtime_error(str.str().c_str());
						}
						Id id = GroupGroups::getIdfromIdFormat( *it) ;
						if (femodel->idExist<GroupElements1D>( id)) {
							if (name!="Auto") {
								newentity.setName( name);
								newentity.groupElement1D.insert(id);
								//metadata.addEntity( newentity);
							}
							else {
								newentity.setName( femodel->get<GroupElements1D>( id)->getName());
								newentity.groupElement1D.insert( id);
								//metadata.addEntity( newentity);
							}
						}
						else if (femodel->idExist<GroupElements2D>( id)) {
							if (name!="Auto") {
								newentity.setName( name);
								newentity.groupElement2D.insert(id);
								//metadata.addEntity( newentity);
							}
							else {
								newentity.setName( femodel->get<GroupElements2D>( id)->getName());
								newentity.groupElement2D.insert( id);
								//metadata.addEntity( newentity);
							}
						}
						else if (femodel->idExist<GroupElements3D>( id)) {
							if (name!="Auto") {
								newentity.setName( name);
								newentity.groupElement3D.insert(id);
								//metadata.addEntity( newentity);
							}
							else {
								newentity.setName( femodel->get<GroupElements3D>( id)->getName());
								newentity.groupElement3D.insert( id);
								//metadata.addEntity( newentity);
							}
						}
						else if (femodel->idExist<GroupGroups>( id)) {
							if (name!="Auto") {
								newentity.setName( name);
								set<Id> vgid=femodel->get<GroupGroups>( id)->get();
								for(set<Id>::const_iterator itg=vgid.begin(); itg!=vgid.end(); ++itg) {
									if (femodel->idExist<GroupNode>( *itg))
										newentity.groupNode.insert( *itg);
									else if (femodel->idExist<GroupElements1D>(*itg))
										newentity.groupElement1D.insert( *itg);
									else if (femodel->idExist<GroupElements2D>( *itg))
										newentity.groupElement2D.insert( *itg);
									else if (femodel->idExist<GroupElements3D>( *itg))
										newentity.groupElement3D.insert( *itg);
								}
								//metadata.addEntity( newentity);
							}
							else {
								newentity.setName( femodel->get<GroupGroups>( id)->getName());
								set<Id> vgid=femodel->get<GroupGroups>( id)->get();
								for(set<Id>::const_iterator itg=vgid.begin(); itg!=vgid.end(); ++itg) {
									if (femodel->idExist<GroupNode>( *itg))
										newentity.groupNode.insert( *itg);
									else if (femodel->idExist<GroupElements1D>(*itg))
										newentity.groupElement1D.insert( *itg);
									else if (femodel->idExist<GroupElements2D>( *itg))
										newentity.groupElement2D.insert( *itg);
									else if (femodel->idExist<GroupElements3D>( *itg))
										newentity.groupElement3D.insert( *itg);
								}
								//metadata.addEntity( newentity);
							}
						}
						if (name=="Auto") {
							metadata.addEntity( newentity);
							newentity.groupNode.clear();
							newentity.groupElement1D.clear();
							newentity.groupElement2D.clear();
							newentity.groupElement3D.clear();
						}
					}
					if (name!="Auto")
						metadata.addEntity( newentity);
				}
			}


			void AssociationLandmarks::parseXml( tinyxml2::XMLElement* element) {
				type = TYPE::LANDMARK;
				name = element->Attribute("name");
				string typelandmark =element->Attribute("type");
				if (typelandmark=="point") 
					m_typelandmark = Landmark::LandmarkType::LANDMARK_POINT;
				else if (typelandmark=="barycenter") 
					m_typelandmark = Landmark::LandmarkType::LANDMARK_BARYCENTER;
				else if (typelandmark=="sphere") 
					m_typelandmark = Landmark::LandmarkType::LANDMARK_SPHERE;
				else {
					stringstream str;
					str << "[FAILED] For landmarks: " << name << endl;
					str << "Invalid type for landmark :" << name << "." << endl;
					throw std::runtime_error(str.str().c_str());
					return;
				}
				element = element->FirstChildElement("keyword");
				entity_idf = keywordParseXml( element);
				if (name=="Auto")
					setAuto();
			}

			void AssociationLandmarks::fillMetadata( Metadata& metadata, FEModel* femodel) {
				if (entity_idf.size()>0) {
					SId idgn;
					for (vector<IdFormat>::const_iterator it=entity_idf.begin(); it!=entity_idf.end(); ++it) {
						if (!GroupGroups::isRegisteredIdFormat( *it)) {
							stringstream str;
							str << "[FAILED] For landmarks: " << name << endl;
							str << " Group (" << it->m_k() <<"-"<<it->m_id().m_id()<<"-"<<it->m_id().m_idstr() <<") is not defined in model"<<endl;
							throw std::runtime_error(str.str().c_str());
						}
						idgn.insert( GroupNode::getIdfromIdFormat( *it));
					}
					if (name!="Auto") {
						Landmark newlandmark( name, m_typelandmark, idgn);
						metadata.addLandmark( newlandmark);
					}
					else {
						Landmark newlandmark(femodel->get<GroupNode>( GroupNode::getIdfromIdFormat( *entity_idf.begin()))->getName(),m_typelandmark, idgn);
						metadata.addLandmark( newlandmark);
					}
				}
			}

            void AssociationControlPoint::parseXml( tinyxml2::XMLElement* element) {
                type = TYPE::CONTROLPOINT;
                _id = std::atoi(element->Attribute("id"));
				_ctrlPtRole = std::string(element->Attribute("role"));
				
				element = element->FirstChildElement("keyword");
                entity_idf = keywordParseXml( element);

			//	if (name=="Auto")
			//		setAuto();
			}

            void AssociationControlPoint::fillMetadata( Metadata& metadata, FEModel* femodel) {
				if (entity_idf.size()>0) {         
					SId idgn;
					for (vector<IdFormat>::const_iterator it=entity_idf.begin(); it!=entity_idf.end(); ++it) {
						if (!GroupGroups::isRegisteredIdFormat( *it)) {
							stringstream str;
							str << "[FAILED] For controlpoint: " << _id << endl;
							str << " Group (" << it->m_k() <<"-"<<it->m_id().m_id()<<"-"<<it->m_id().m_idstr() <<") is not defined in model"<<endl;
							throw std::runtime_error(str.str().c_str());
						}
						idgn.insert( GroupNode::getIdfromIdFormat( *it));
					}
		
				//	SId idgn;
				//	for (set<Id>::const_iterator it=entity_id.begin(); it!=entity_id.end(); ++it)
				//		idgn.insert( *it);

                    InteractionControlPoint ctrlPt(idgn);
                    ctrlPt.reSetControlPtId(_id);
                    ctrlPt.setControlPointRole(_ctrlPtRole.c_str());// name, m_typelandmark, idgn);
                    ctrlPt.duplicateCtrlPtFromFEModel(*femodel);
                    metadata.addInteractionControlPoint( ctrlPt);
		
				}
			}

			void AssociationJoint::parseXml( tinyxml2::XMLElement* element) {
				type = TYPE::JOINT;
				name = element->Attribute("name");
				entityA = element->FirstChildElement("entity_master")->Attribute("name");
				entityB = element->FirstChildElement("entity_slave")->Attribute("name");
				vector<IdFormat> tmpidf;
				if (element->FirstChildElement("entity_master")->FirstChildElement("setFrame")->Attribute("type","global")) {
					typeFrameA = "global";
					tmpidf = keywordParseXml( element->FirstChildElement("entity_master")->FirstChildElement("setFrame")->FirstChildElement("keyword"));
					idFrameA = tmpidf[0];
					tmpidf.clear();
				}
				else
				{
					typeFrameA = "local";
					tmpidf = keywordParseXml( element->FirstChildElement("entity_master")->FirstChildElement("setFrame")->FirstChildElement("keyword"));
					idFrameA = tmpidf[0];
					tmpidf.clear();
				}
				if (element->FirstChildElement("entity_slave")->FirstChildElement("setFrame")->Attribute("type","global")) {
					typeFrameB = "global";
					tmpidf = keywordParseXml( element->FirstChildElement("entity_slave")->FirstChildElement("setFrame")->FirstChildElement("keyword"));
					idFrameB = tmpidf[0];
				}
				else
				{
					typeFrameB = "local";
					tmpidf = keywordParseXml( element->FirstChildElement("entity_slave")->FirstChildElement("setFrame")->FirstChildElement("keyword"));
					idFrameB = tmpidf[0];
				}

				parseValue(dof, element->FirstChildElement("setDof"));
				if (dof.size()!=6) {
					stringstream str;
					str << "[FAILED] For joint: " << name << endl;
					str << " dof size is is not equal to 6 "<<endl;
					throw std::runtime_error(str.str().c_str());
				}
			}

			void AssociationJoint::fillMetadata( Metadata& metadata, FEModel* femodel) {
				EntityJoint newJoint( name);
				if (!metadata.hasEntity( entityA)) {
					stringstream str;
					str << "[FAILED] For joint: " << name << endl;
					str << " Entity " << entityA <<" is not defined in model"<<endl;
					throw std::runtime_error(str.str().c_str());
				}
				if (!metadata.hasEntity( entityB)) {
					stringstream str;
					str << "[FAILED] For joint: " << name << endl;
					str << " Entity " << entityB <<" is not defined in model"<<endl;
					throw std::runtime_error(str.str().c_str());
				}
				newJoint.setEntity1( entityA);
				newJoint.setEntity2( entityB);
				if (typeFrameA=="local") {
					if (!Frame::isRegisteredIdFormat( idFrameA)) {
						stringstream str;
						str << "[FAILED] For joint: " << name << endl;
						str << " Frame (" << idFrameA.m_k() <<"-"<< idFrameA.m_id().m_id()<<"-"<< idFrameA.m_id().m_idstr() <<") is not defined in model"<<endl;
						throw std::runtime_error(str.str().c_str());
					}
					newJoint.setEntity1FrameId( Frame::getIdfromIdFormat( idFrameA));
				}
				else {
					if (!Node::isRegisteredIdFormat( idFrameA)) {
						stringstream str;
						str << "[FAILED] For joint: " << name << endl;
						str << " Node (" << idFrameA.m_k() <<"-"<< idFrameA.m_id().m_id()<<"-"<< idFrameA.m_id().m_idstr() <<") is not defined in model"<<endl;
						throw std::runtime_error(str.str().c_str());
					}
					// add global frame in the femodel
					Id idframeglobal = Frame::getIdfromIdFormat( IdFormat("CreatedFrame",name));
					Frame* frglobal = new Frame( idframeglobal);
					frglobal->setOrigin( Node::getIdfromIdFormat( idFrameA));
					femodel->set<Frame>( frglobal);
					newJoint.setEntity1FrameId( idframeglobal);
				}
				//
				if (typeFrameB=="local") {
					if (!Frame::isRegisteredIdFormat( idFrameB)) {
						stringstream str;
						str << "[FAILED] For joint: " << name << endl;
						str << " Frame (" << idFrameB.m_k() <<"-"<< idFrameB.m_id().m_id()<<"-"<< idFrameB.m_id().m_idstr() <<") is not defined in model"<<endl;
						throw std::runtime_error(str.str().c_str());
					}
				newJoint.setEntity2FrameId( Frame::getIdfromIdFormat( idFrameB));
				}
				else {
					if (!Node::isRegisteredIdFormat( idFrameB)) {
						stringstream str;
						str << "[FAILED] For joint: " << name << endl;
						str << " Node (" << idFrameB.m_k() <<"-"<< idFrameB.m_id().m_id()<<"-"<< idFrameB.m_id().m_idstr() <<") is not defined in model"<<endl;
						throw std::runtime_error(str.str().c_str());
					}
					if (idFrameB!=idFrameA) {
						// add global frame in the femodel
						Id idframeglobal = Frame::getIdfromIdFormat( IdFormat("CreatedFrame",name+"_slave"));
						Frame* frglobal = new Frame( idframeglobal);
						frglobal->setOrigin( Node::getIdfromIdFormat( idFrameB));
						femodel->set<Frame>( frglobal);
						newJoint.setEntity2FrameId( idframeglobal);
					}
					else {
						newJoint.setEntity2FrameId(  Frame::getIdfromIdFormat( IdFormat("CreatedFrame",name)));
					}
				}

				std::array<bool,6> arraydof;
				int n=0;
				for (std::vector<bool>::const_iterator it=dof.begin(); it!=dof.end(); ++it) {
					arraydof[n] = *it;
					n++;
				}
				newJoint.setDof( arraydof);
				//
				metadata.addJoint( newJoint);
			}

			bool parameter::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				// fill context to keep this information 
				string paramname = element->Attribute("name");
				if (element->FirstChildElement("keyword")) {
					element = element->FirstChildElement("keyword");
					vector<IdFormat> vidf;
					while (element!=nullptr) {
						string kw= element->Attribute("kw");
						if (element->FirstChildElement("id")) {
							VId vid;
							parseIds(vid, element->FirstChildElement("id"));
							for (VId::const_iterator it=vid.begin(); it!=vid.end(); ++it) {
								IdFormat cur( kw, *it);
								vidf.push_back( cur);
							}
						}
						else if (element->FirstChildElement("name")) {
							vector<string> namekw;
							parseNames(namekw, element->FirstChildElement("name"));
							for (vector<string>::const_iterator it=namekw.begin(); it!=namekw.end(); ++it) {
								IdFormat cur( kw, *it);
								vidf.push_back( cur);
							}
						}
						element = element->NextSiblingElement("keyword");
					}
					p->parametercontext[paramname] = vidf;
				}
				else { //an empty element mean we keep all occurence for this parameter
					vector<IdFormat> vidf;
					p->parametercontext[paramname] = vidf;
				}
				return true;
			}




		}
	}
}