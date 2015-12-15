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
				TermDescription::parseXml( element);
				//element = element->FirstChildElement();
				//while (element!=nullptr) {// asso for piper entity
				//	string cur=element->Value();
				//	if (cur == "entity") {// asso for piper entity
				//		AssociationEntity* newass=new AssociationEntity();
				//		newass->parseXml( element);
				//		context.association.push_back( newass);
				//	}
				//	if (cur == "landmarks" ){ //asso for landmark entity
				//		AssociationLandmarks* newass=new AssociationLandmarks();
				//		newass->parseXml( element);
				//		context.association.push_back( newass);
				//	}
				//	if (cur == "controlPoint" ){ //asso for controlpoint entity
				//		AssociationLandmarks* newass=new AssociationLandmarks();
				//		newass->parseXml( element);
				//		context.association.push_back( newass);
				//	}
				//	if (cur == "joint" ){ //asso for landmark entity
				//		AssociationJoint* newass=new AssociationJoint();
				//		newass->parseXml( element);
				//		context.association.push_back( newass);
				//	}
				//	if (cur == "parameter" ){ //asso for modelparameter
				//		Term* newterm = context.facTerm.Create( cur);
				//		newterm->parseXml( element, &context);
				//	}
				//	element = element->NextSiblingElement();
				//}
				//
			}


			bool AssociationEntity::parseXml( tinyxml2::XMLElement* element) {
				//type = TYPE::ENTITY;
				name = element->Attribute("name");
                std::string testname(name);
                std::transform(name.begin(), name.end(), testname.begin(), ::tolower);
				element = element->FirstChildElement("keyword");
				entity_idf = keywordParseXml( element);
                if (testname == "auto")
					setAuto();
				return true;
			}

			void AssociationEntity::fillmetadata( FEModel* femodel, Metadata& metadata) {
				if (entity_idf.size()>0) {
					Entity newentity;
					// based on keyword, get type of mesh component
					for (vector<detail::IdFormat>::const_iterator it=entity_idf.begin(); it!=entity_idf.end(); ++it) {
						if (!femodel->idExist<GroupGroups>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr()) &&
							!femodel->idExist<GroupElements1D>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr()) &&
							!femodel->idExist<GroupElements2D>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr()) && 
							!femodel->idExist<GroupElements3D>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr()) &&
                            !femodel->idExist<GroupNode>(it->m_k(), it->m_id().m_id(), it->m_id().m_idstr()))
                        {
							stringstream str;
                            str << "For entity: " << name << endl;
							str << " Group (" << it->infoId() <<") is not defined in model"<<endl;
							throw std::runtime_error(str.str().c_str());
						}
						if (femodel->idExist<GroupElements1D>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())) {
                            if (!isAuto()) {
								newentity.setName( name);
								newentity.groupElement1D.insert( femodel->get<GroupElements1D>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getId());
								//metadata.addEntity( newentity);
							}
							else {
								newentity.setName( femodel->get<GroupElements1D>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getName());
								newentity.groupElement1D.insert( femodel->get<GroupElements1D>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getId());
								//metadata.addEntity( newentity);
							}
						}
						else if (femodel->idExist<GroupElements2D>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())) {
                            if (!isAuto()) {
								newentity.setName( name);
								newentity.groupElement2D.insert(femodel->get<GroupElements2D>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getId());
								//metadata.addEntity( newentity);
							}
							else {
								newentity.setName( femodel->get<GroupElements2D>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getName());
								newentity.groupElement2D.insert( femodel->get<GroupElements2D>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getId());
								//metadata.addEntity( newentity);
							}
						}
                        else if (femodel->idExist<GroupElements3D>(it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())) {
                            if (!isAuto()) {
                                newentity.setName(name);
                                newentity.groupElement3D.insert(femodel->get<GroupElements3D>(it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getId());
                                //metadata.addEntity( newentity);
                            }
                            else {
                                newentity.setName(femodel->get<GroupElements3D>(it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getName());
                                newentity.groupElement3D.insert(femodel->get<GroupElements3D>(it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getId());
                                //metadata.addEntity( newentity);
                            }
                        }
                        else if (femodel->idExist<GroupNode>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())) {
                            if (!isAuto()) {
								newentity.setName( name);
                                newentity.groupNode.insert(femodel->get<GroupNode>(it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getId());
								//metadata.addEntity( newentity);
							}
							else {
                                newentity.setName(femodel->get<GroupNode>(it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getName());
                                newentity.groupNode.insert(femodel->get<GroupNode>(it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getId());
								//metadata.addEntity( newentity);
							}
						}
						else if (femodel->idExist<GroupGroups>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())) {
                            if (!isAuto()) {
								newentity.setName( name);
								set<Id> vgid=femodel->get<GroupGroups>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->get();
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

								newentity.setName( femodel->get<GroupGroups>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getName());
								set<Id> vgid=femodel->get<GroupGroups>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->get();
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
                        if (isAuto()) {
							metadata.addEntity( newentity);
							newentity.groupNode.clear();
							newentity.groupElement1D.clear();
							newentity.groupElement2D.clear();
							newentity.groupElement3D.clear();
						}
					}
                    if (!isAuto())
						metadata.addEntity( newentity);
				}
			}


			bool AssociationLandmarks::parseXml( tinyxml2::XMLElement* element) {
				//type = TYPE::LANDMARK;
				name = element->Attribute("name");
                std::string testname(name);
                std::transform(name.begin(), name.end(), testname.begin(), ::tolower);
                string typelandmark = element->Attribute("type");
				if (typelandmark=="point") 
					m_typelandmark = Landmark::Type::POINT;
				else if (typelandmark=="barycenter") 
					m_typelandmark = Landmark::Type::BARYCENTER;
				else if (typelandmark=="sphere") 
					m_typelandmark = Landmark::Type::SPHERE;
				else {
					stringstream str;
                    str << "For landmarks: " << name << endl;
					str << "Invalid type for landmark :" << name << "." << endl;
					throw std::runtime_error(str.str().c_str());
					return true;
				}
				element = element->FirstChildElement("keyword");
				entity_idf = keywordParseXml( element);
                if (testname == "auto")
					setAuto();
				return true;
			}

			void AssociationLandmarks::fillmetadata( FEModel* femodel, Metadata& metadata) {
				if (entity_idf.size()>0) {
                    if ((!isAuto()) && (entity_idf.size() == 1)) {
						if (!femodel->idExist<GroupNode>( entity_idf.begin()->m_k(), entity_idf.begin()->m_id().m_id(), entity_idf.begin()->m_id().m_idstr())) {
							stringstream str;
                            str << "For landmarks: " << name << endl;
							str << " Group (" << entity_idf.begin()->infoId() <<") is not defined in model"<<endl;
							throw std::runtime_error(str.str().c_str());
						}
						Landmark newlandmark(name, m_typelandmark);
						newlandmark.groupNode.insert(femodel->get<GroupNode>( entity_idf.begin()->m_k(), entity_idf.begin()->m_id().m_id(), entity_idf.begin()->m_id().m_idstr())->getId());
						metadata.addLandmark(newlandmark);
					}
					else {
						for (vector<detail::IdFormat>::const_iterator it=entity_idf.begin(); it!=entity_idf.end(); ++it) {
							if (!femodel->idExist<GroupNode>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())) {
								stringstream str;
                                str << "For landmarks: " << name << endl;
								str << " Group (" << it->infoId() <<") is not defined in model"<<endl;
								throw std::runtime_error(str.str().c_str());
							}
                            std::string _name = femodel->get<GroupNode>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getName();
							Landmark newlandmark(_name, m_typelandmark);
							newlandmark.groupNode.insert( femodel->get<GroupNode>( it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getId());
							metadata.addLandmark(newlandmark);
						}
                    }
				}
			}

			bool AssociationControlPoint::parseXml( tinyxml2::XMLElement* element) {
				//type = TYPE::CONTROLPOINT;
                if (element->Attribute("name") != nullptr)
                    name = element->Attribute("name");
                else
                    name = "";
                std::string testname(name);
                std::transform(name.begin(), name.end(), testname.begin(), ::tolower);

                if (element->Attribute("id") != nullptr){
                    _id = std::atoi(element->Attribute("id"));
                    hasId = true;
                }
                else hasId = false;

                if (element->Attribute("role") != nullptr){
                    _ctrlPtRole = std::string(element->Attribute("role"));
                    std::transform(_ctrlPtRole.begin(), _ctrlPtRole.end(), _ctrlPtRole.begin(), ::tolower);
                }
                else
                    _ctrlPtRole = "source"; //defaulting to source when no role specified

				element = element->FirstChildElement("keyword");
				entity_idf = keywordParseXml( element);
                if (testname == "auto")
                    setAuto();

				return true;

			}

			void AssociationControlPoint::fillmetadata( FEModel* femodel, Metadata& metadata) {
                if (entity_idf.size() > 0) {
                    InteractionControlPoint ctrlPt;
                    if (hasId){
                        if (metadata.hasInteractionControlPoint(_id)){
                            ctrlPt = metadata.getInteractionControlPoint(_id);
                            if (ctrlPt.getControlPointRoleStr().compare(_ctrlPtRole) != 0){
                                stringstream str;
                                str << "For controlpoint: " << _id << " with role " << _ctrlPtRole;
                                str << ", a previous Controlpoint was already defined in the model with role " << ctrlPt.getControlPointRoleStr();
                                str << ". Make sure all redefinition of a control point have the same role." << endl;
                                throw std::runtime_error(str.str().c_str());
                            }
                        }
                        else {
                            ctrlPt.setId(_id);
                            ctrlPt.setControlPointRole(_ctrlPtRole.c_str());
                            metadata.addInteractionControlPoint(ctrlPt);
                        }
                    }
                    else {
                        if (metadata.interactionControlPoints().size() > 0){
                            ctrlPt.setId(((*metadata.interactionControlPoints().rbegin()).first) + 1);
                        }
                        else
                            ctrlPt.setId(0);

                        metadata.addInteractionControlPoint(ctrlPt);
                    }
                    ctrlPt.setControlPointRole(_ctrlPtRole.c_str());



                    if (!isAuto() && (entity_idf.size() == 1) && !name.empty())  {
                        if (!femodel->idExist<GroupNode>(entity_idf.begin()->m_k(), entity_idf.begin()->m_id().m_id(), entity_idf.begin()->m_id().m_idstr())) {
                            stringstream str;
                            str << "For controlpoint: " << _id << endl;
                            str << " Group (" << entity_idf.begin()->infoId() << ") is not defined in model" << endl;
                            throw std::runtime_error(str.str().c_str());
                        }

                        ctrlPt.insertNodeGroup(name, femodel->get<GroupNode>(entity_idf.begin()->m_k(), entity_idf.begin()->m_id().m_id(), entity_idf.begin()->m_id().m_idstr())->getId());
                    }
                    else {
                        SId idgn;
                        for (vector<detail::IdFormat>::const_iterator it = entity_idf.begin(); it != entity_idf.end(); ++it) {
                            if (!femodel->idExist<GroupNode>(it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())) {
                                stringstream str;
                                str << "For controlpoint: " << _id << endl;
                                str << " Group (" << it->infoId() << ") is not defined in model" << endl;
                                throw std::runtime_error(str.str().c_str());
                            }
                            idgn.insert(femodel->get<GroupNode>(it->m_k(), it->m_id().m_id(), it->m_id().m_idstr())->getId());
                        }
                        if (!idgn.empty())
                            ctrlPt.insertNodeGroups(idgn, *femodel);
                    }
                
					
					//ctrlPt.duplicateCtrlPtFromFEModel(*femodel); //TODOThomasD : make using this function an option from the metadata / model description file, but before : make sure the duplicateCtrlPtMethod is properly modifying nodegroup to point to the new duplicated nodes
                    
                    metadata.getInteractionControlPoint(ctrlPt.id())=ctrlPt;

				}

			}

			bool AssociationJoint::parseXml( tinyxml2::XMLElement* element) {
				//type = TYPE::JOINT;
				name = element->Attribute("name");
				entityA = element->FirstChildElement("entity_master")->Attribute("name");
				entityB = element->FirstChildElement("entity_slave")->Attribute("name");
				vector<detail::IdFormat> tmpidf;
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
                    str << "For joint: " << name << endl;
					str << " dof size is is not equal to 6 "<<endl;
					throw std::runtime_error(str.str().c_str());
				}
				return true;
			}

			void AssociationJoint::fillmetadata( FEModel* femodel, Metadata& metadata) {
				EntityJoint newJoint( name);
				if (!metadata.hasEntity( entityA)) {
					stringstream str;
                    str << "For joint: " << name << endl;
					str << " Entity " << entityA <<" is not defined in model"<<endl;
					throw std::runtime_error(str.str().c_str());
				}
				if (!metadata.hasEntity( entityB)) {
					stringstream str;
                    str << "For joint: " << name << endl;
					str << " Entity " << entityB <<" is not defined in model"<<endl;
					throw std::runtime_error(str.str().c_str());
				}
				newJoint.setEntity1( entityA);
				newJoint.setEntity2( entityB);
				if (typeFrameA=="local") {
					if (!femodel->idExist<Frame>( idFrameA.m_k(), idFrameA.m_id().m_id(), idFrameA.m_id().m_idstr())) {
						stringstream str;
                        str << "For joint: " << name << endl;
						str << " Frame (" << idFrameA.infoId() <<") is not defined in model"<<endl;
						throw std::runtime_error(str.str().c_str());
					}
					newJoint.setEntity1FrameId( femodel->get<Frame>( idFrameA.m_k(), idFrameA.m_id().m_id(), idFrameA.m_id().m_idstr())->getId());
				}
				else {
					if (!femodel->idExist<Node>( idFrameA.m_k(), idFrameA.m_id().m_id(), idFrameA.m_id().m_idstr())) {
						stringstream str;
                        str << "For joint: " << name << endl;
						str << " Node (" << idFrameA.infoId() <<") is not defined in model"<<endl;
						throw std::runtime_error(str.str().c_str());
					}
					// add global frame in the femodel
					Frame* frglobal = new Frame();
					//Frame* frglobal = new Frame( "CreatedFrame", name);
					frglobal->setOrigin( femodel->get<Node>( idFrameA.m_k(), idFrameA.m_id().m_id(), idFrameA.m_id().m_idstr())->getId());
					femodel->registerComponent(frglobal, "CreatedFrame", name);
					newJoint.setEntity1FrameId( frglobal->getId());
				}
				//
				if (typeFrameB=="local") {
					if (!femodel->idExist<Frame>( idFrameB.m_k(), idFrameB.m_id().m_id(), idFrameB.m_id().m_idstr())) {
						stringstream str;
                        str << "For joint: " << name << endl;
						str << " Frame (" << idFrameB.infoId() <<") is not defined in model"<<endl;
						throw std::runtime_error(str.str().c_str());
					}
					newJoint.setEntity2FrameId( femodel->get<Frame>( idFrameB.m_k(), idFrameB.m_id().m_id(), idFrameB.m_id().m_idstr())->getId());
				}
				else {
					if (!femodel->idExist<Node>( idFrameB.m_k(), idFrameB.m_id().m_id(), idFrameB.m_id().m_idstr())) {
						stringstream str;
                        str << "For joint: " << name << endl;
						str << " Node (" << idFrameB.infoId() <<") is not defined in model"<<endl;
						throw std::runtime_error(str.str().c_str());
					}
					if (idFrameB!=idFrameA) {
						// add global frame in the femodel
						Frame* frglobal = new Frame();
						//Frame* frglobal = new Frame( "CreatedFrame", name+"_slave");
						frglobal->setOrigin( femodel->get<Node>( idFrameB.m_k(), idFrameB.m_id().m_id(), idFrameB.m_id().m_idstr())->getId());
						femodel->registerComponent(frglobal, "CreatedFrame", name + "_slave");
						newJoint.setEntity2FrameId( frglobal->getId());
					}
					else {
						newJoint.setEntity2FrameId(  femodel->get<Frame>( "CreatedFrame",name)->getId());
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

			bool Associationparameter::parseXml( tinyxml2::XMLElement* element) {
				// fill context to keep this information 
				name = element->Attribute("name");
				source = element->Attribute("source");
				std::transform(name.begin(), name.end(), name.begin(), ::tolower);
				std::transform(source.begin(), source.end(), source.begin(), ::tolower);
				if (element->FirstChildElement("keyword")) {
					element = element->FirstChildElement("keyword");
					parameterdescr = keywordParseXml( element);
				}
				//else { //an empty element mean we keep all occurence for this parameter
				//	vector<IdFormat> vidf;
				//	parametercontext = vidf;
				//}
				return true;
			}

			void Associationparameter::fillmetadata( FEModel* femodel, Metadata& metadata) {
				std::map<std::string, SId> parameterRequired;
				SId sid;
				if (!parameterdescr.empty()) {
					for (vector<detail::IdFormat>::const_iterator itt = parameterdescr.begin(); itt != parameterdescr.end(); ++itt) {
						if (femodel->idExist<FEModelParameter>(itt->m_k(), itt->m_id().m_id(), itt->m_id().m_idstr()))
							sid.insert(femodel->get<FEModelParameter>(itt->m_k(), itt->m_id().m_id(), itt->m_id().m_idstr())->getId());
						else if (itt->m_id().m_id()==-1 && itt->m_id().m_idstr() =="none") {
							VId vtmp = femodel->m_registorModelparameter.getIdfromIdFormat(itt->m_k());
							sid.insert(vtmp.begin(), vtmp.end());
						}
						else {
							stringstream str;
                            str << "For parameter: " << name << endl;
							str << " Parameter " << source << " is not defined in keyword " << itt->infoId() << endl;
							throw std::runtime_error(str.str().c_str());
						}
					}
				}
				HbmParameter newParam(name);
				newParam.setSource(source);
				std::copy(sid.begin(), sid.end(), std::back_inserter(newParam.FEparameters));
				metadata.addHbmparameter(newParam);


				//parameterRequired[name] = sid;
				////
				//VId paramid=femodel->getParameters().listId();
				//VId idtodelete;
				//for (VId::const_iterator it=paramid.begin(); it!=paramid.end(); ++it) {
				//	FEModelParameter* paramcur= femodel->get<FEModelParameter>( *it);
				//	Id curid=*it;
				//	set<string> names = paramcur->getListParameterNames();
				//	for (set<string>::const_iterator itt=names.begin(); itt!=names.end(); ++itt) {
				//		string curname=*itt;
				//		// check if this param is required for this id
				//		if (parameterRequired.find( curname) != parameterRequired.end())
				//			if ((parameterRequired[curname].size() != 0) && 
				//				( std::find(parameterRequired[curname].begin(), parameterRequired[curname].end(), curid) ==  parameterRequired[curname].end())) {
				//					paramcur->deleteParam( curname);
				//			}
				//	}
				//	if (paramcur->size() == 0)
				//		idtodelete.push_back( curid);
				//}
				//if (idtodelete.size() > 0) {
				//	for (VId::const_iterator it = idtodelete.begin(); it!=idtodelete.end(); ++it) {
				//		femodel->deleteComponent<FEModelParameter>(*it);
				//	}
				//}
			}

			AssociationContact::AssociationContact(): keepthickness(false), thickness(0.0) {}

			bool AssociationContact::parseXml( tinyxml2::XMLElement* element) {
				name = element->Attribute("name");
				type  = element->Attribute("type");
				if  (element->FirstChildElement("thickness") != nullptr) {
					keepthickness = element->FirstChildElement("thickness")->BoolAttribute("keep");
					if (element->FirstChildElement("thickness")->GetText() != nullptr) {
						std::stringstream thick(element->FirstChildElement("thickness")->GetText());
						thick >> thickness;
					}
				}
				entity1 = element->FirstChildElement("entity_contact_1")->Attribute("name");
				std::vector< detail::IdFormat> vidf = keywordParseXml( element->FirstChildElement("entity_contact_1")->FirstChildElement("setGroup")->FirstChildElement("keyword"));
				group1 = vidf[0];
				vidf.clear();
				entity2 = element->FirstChildElement("entity_contact_2")->Attribute("name");
				vidf = keywordParseXml( element->FirstChildElement("entity_contact_2")->FirstChildElement("setGroup")->FirstChildElement("keyword"));
				group2 = vidf[0];
				vidf.clear();	
				return true;
			}

			void AssociationContact::fillmetadata( FEModel* femodel, Metadata& metadata) {
				EntityContact newContact;
				newContact.setName( name);
				newContact.setType( type);
				if (keepthickness)
					newContact.setkeepThickness();
				if (!keepthickness)
					newContact.setThickness( thickness);
				if ( femodel->idExist<GroupNode>( group1.m_k(), group1.m_id().m_id(), group1.m_id().m_idstr()))
					newContact.setEntity1( entity1, femodel->get<GroupNode>( group1.m_k(), group1.m_id().m_id(), group1.m_id().m_idstr())->getId() );
				if ( femodel->idExist<GroupNode>( group2.m_k(), group2.m_id().m_id(), group2.m_id().m_idstr()))
					newContact.setEntity2( entity2, femodel->get<GroupNode>( group2.m_k(), group2.m_id().m_id(), group2.m_id().m_idstr())->getId() );
				metadata.addContact(newContact);
			}



		}
	}
}
