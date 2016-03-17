#include <iomanip>
#include <array>

#include <boost/algorithm/string.hpp>

#include "FEModel.h"
#include <Eigen/Dense>
#include <Eigen/Geometry>

namespace piper {
	namespace hbm {
		namespace parser {

            template< typename T>
            void Factory<T>::Register(const std::string& key, T* obj)
            {
                if (m_map.find(key) == m_map.end()) {
                    m_map[key] = obj;
                }
            }

            template< typename T>
            T* Factory<T>::Create(const std::string& key) const {
                T* tmp = 0;
                typename std::map<std::string, T*>::const_iterator it = m_map.find(key);
                if (it != m_map.end())  {
                    tmp = ((*it).second)->Clone();
                }
                return tmp;
            }

            template< typename T>
            void Factory<T>::clear() {
                if (m_map.size() > 0){
                    for ( typename std::map<std::string, T*>::iterator itc = m_map.begin(); itc != m_map.end(); ++itc)
                        if (itc->second != nullptr)
                            delete itc->second;
                    m_map.clear();
                }
            }

  
            template<typename T>
            void VarBase<T>::reserve(size_t const& n) {
                m_var.reserve(n);
            }

            template<typename T>
            void VarBase<T>::get(T& var, const int& n) const {
                var = m_var.at(n);
            }

            template<typename T>
            void VarBase<T>::get(std::vector<T>& var) const {
                var = m_var;
            }

            template<typename T>
            size_t VarBase<T>::size() const  {
                return m_var.size();
            }

            template<typename T>
            void VarBase<T>::setValue(T const& value) {
                m_var.push_back(value);
            }

            template<typename T>
            void VarBase<T>::setValue(std::vector<T> const& value) {
                m_var = value;
            }

            template<typename T>
            void VarBase<T>::convertIdKey(std::vector<IdKey>& idv) const {
                for (typename std::vector<T>::const_iterator it = m_var.begin(); it != m_var.end(); ++it) {
                    //if (m_type != Type::F)
                    idv.push_back(IdKey((*it)));
                }
            }

            template<typename T>
            varInterface* VarBase<T>::clone() const { return new VarBase<T>(*this); }

            template<typename T>
            void var::get(T& var, const int& n) const {
                myinterface->get(var, n);
            }

            template<typename T>
            void var::get(std::vector<T>& var) const {
                myinterface->get(var);
            }

            template<typename T>
            void var::pushValue(T const& value) {
                myinterface->setValue<T>(value);
            }
            
            template<typename T>
            vectorVar::vectorVar(Type const& type, T const& value) : m_type(type) {
                var newvar(type, value);
                m_var.push_back(newvar);
            }

            template<typename T>
            vectorVar::vectorVar(Type const& type, std::vector<T> const& value) : m_type(type) {
                m_var.push_back(new var(m_type, value));
            }

            template<typename T>
            void vectorVar::setValue(T const& value) {
                if (m_var.size()>0)
                    m_var.back()->pushValue(value);
                else {
                    var* newvar = new var(m_type, value);
                    m_var.push_back(newvar);
                }
            }

            template<typename T>
            void vectorVar::setValue(Type type, std::vector<T> const& value) {
                var* newvar = new var(type, value);
                m_var.push_back(newvar);
            }

            template<typename T>
            void localVar::getLastValue(T& output, const std::string& varname) const {
                if (map_var.find(varname) != map_var.end())
                    map_var.at(varname)->getLast()->get(output, 0);
                else {
                    stringstream str;
                    str << "using undefined variable: " << varname << endl;
                    throw std::runtime_error(str.str().c_str());
                }
            }

            template<typename T>
            void localVar::getLastValue(std::vector<T>& output, const std::string& varname) const {
                if (map_var.find(varname) != map_var.end())
                    map_var.at(varname)->getLast()->get(output);
                else {
                    stringstream str;
                    str << "using undefined variable: " << varname << endl;
                    throw std::runtime_error(str.str().c_str());
                }
            }

            template<typename T>
            void localVar::setVar(const std::string& varname, T const& value) {
                map_var[varname]->setValue(value);
            }

            template<typename T>
            void localVar::setVar(const std::string& varname, Type type, std::vector<T> const& value) {
                if (map_var.find(varname) == map_var.end()) {
                    vectorVar* newvectorvar = new vectorVar(type, value);
                    map_var[varname] = newvectorvar;
                }
                else
                    map_var[varname]->setValue(type, value);
            }


            template<typename T>
            bool apply_getId(VId& vid, const methodContext& methodinfo, const localVar& localvar, FEModel* femodel, const std::string& kw) {
				std::vector<Id> vidpiper;
				T* curobj = nullptr;
                vectorVar const* loc = localvar.getVar(methodinfo.method_input[0]);
				bool spy = false;
				for (vectorVar::const_iterator itv = loc->begin(); itv != loc->end(); ++itv) {
					std::vector<IdKey> idv;
					(*itv)->convertIdKey(idv);
					T* cur = femodel->get<T>(kw, idv[0]);
					if (cur!=nullptr) {
						vid.push_back(cur->getId());
						spy = true;
					}
				}
				return spy;
			}

			template<typename T>
            bool apply_getId(VId& vid, const methodContext& methodinfo, const localVar& localvar, FEModel* femodel, const std::set<std::string>& kw) {
				std::vector<Id> vidpiper;
                vectorVar const* loc = localvar.getVar(methodinfo.method_input[0]);
				bool spy = false;
                for (vectorVar::const_iterator itv = loc->begin(); itv != loc->end(); ++itv) {
					std::vector<IdKey> idv;
					(*itv)->convertIdKey(idv);
					T* cur = searchId<T>(femodel, kw, idv[0]);
					if (cur != nullptr) {
						vid.push_back(cur->getId());
						spy = true;
					}
				}
				return spy;
			}

			template<typename T>
            std::vector<Id> apply_setId(const methodContext& methodinfo, localVar& localvar, FEModel* femodel, const std::string& kw) {
                vectorVar const* locvar = methodinfo.getInput(localvar,0);
				std::string srcekw;
				std::vector<Id> vidpiper;
                for (vectorVar::const_iterator itv = locvar->begin(); itv != locvar->end(); ++itv) {
					std::vector<IdKey> idv;
					(*itv)->convertIdKey(idv);
					T* curobj = femodel->get<T>(kw, idv[0]);
					if (curobj == nullptr) {
						curobj = new T();
						femodel->set<T>(curobj, kw, idv[0]);
					}
					vidpiper.push_back(curobj->getId());
				}
				return vidpiper;
			}

			template< typename PoliticMethod>
            void applyMethod(const  std::vector<Id>& id, const methodContext& methodinfo, localVar& localvar, FEModel* femodel) {
				//
				// iterator on id
				std::vector<Id>::const_iterator itid = id.begin();
				bool spy = false;
                size_t nb = methodinfo.getInput(localvar,0)->size();
				if (id.size() == nb)
					spy = true;
				int nid = 0;
				for (size_t n = 0; n < nb; n++) {
                    std::vector<var*> locs;
                    for (size_t nn = 0; nn < methodinfo.getNumberInputs(); nn++) {
                        if (methodinfo.getInput(localvar, nn)->size()>1)
                            locs.push_back(methodinfo.getInput(localvar, nn)->get(n));
						else
                            locs.push_back(methodinfo.getInput(localvar, nn)->get(0));
					}
					PoliticMethod::Apply(id[nid], locs, femodel);
					if (spy)
						nid++;
				}
			}

			template< typename PoliticMethod>
            void applyMethod(const  std::vector<Id>& id, const methodContext& methodinfo, localVar& localvar, const std::set<std::string>& kwsource, FEModel* femodel) {
                //
                // iterator on id
                std::vector<Id>::const_iterator itid = id.begin();
                bool spy = false;
                size_t nb = methodinfo.getInput(localvar, 0)->size();
                if (id.size() == nb)
                    spy = true;
                int nid = 0;
                for (size_t n = 0; n < nb; n++) {
                    std::vector<var*> locs;
                    for (size_t nn = 0; nn < methodinfo.getNumberInputs(); nn++) {
                        if (methodinfo.getInput(localvar, nn)->size()>1)
                            locs.push_back(methodinfo.getInput(localvar, nn)->get(n));
                        else
                            locs.push_back(methodinfo.getInput(localvar, nn)->get(0));
                    }
					PoliticMethod::Apply(id[nid], locs, kwsource, femodel);
					if (spy)
						nid++;
				}
			}



			template<typename T>
            void  apply_setName<T>::Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel) {
                std::string name;
                vb[0]->get(name, 0); 
				femodel->get<T>(id)->setName(name);
			}

			template<typename T>
            void  apply_setType<T>::Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel) {
                std::string type;
                vb[0]->get(type, 0);
				femodel->get<T>(id)->setType(type);
			}

			template<typename T>
            void  apply_setPartFlag<T>::Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel) {
				std::string partflag;
                vb[0]->get(partflag, 0);
                if (partflag == "true")
					femodel->get<T>(id)->setPart(true);
			}

			template<typename T>
            void apply_setCoord<T>::Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel) {
				// get id of current object to manipulate
                std::vector<double> coord;
                vb[0]->get(coord);
				femodel->get<T>(id)->setCoord(coord[0], coord[1], coord[2]);
			}



			template<typename T>
            void apply_setElemDef<T>::Apply(const Id id, const std::vector<var*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
                std::vector<Id> elemVendor;
                vb[0]->get(elemVendor);
				//determine type of element for number of unique nid
				int n = uniqueValue<Id>(elemVendor);
				std::vector<Id> elemdef; //nid piper for eleme def
				for (std::vector<Id>::const_iterator iti = elemVendor.begin(); iti != elemVendor.end(); ++iti) {
					Node* cur = searchId<Node>(femodel, kwsource, IdKey(*iti));
					if (cur!=nullptr)
						elemdef.push_back(cur->getId());
					else {
						cur = new Node();
                        femodel->set(cur, *kwsource.begin(), IdKey(*iti));
						elemdef.push_back(cur->getId());
					}
				}
				T* cur = femodel->get<T>(id);
				cur->setElemDef(elemdef);
				cur->orderElement();
			}


			template<typename T>
            void apply_setOrigin<T>::Apply(const Id id, const std::vector<var*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
				std::string type;
                vb[1]->get(type,0);
                // get idf for origin
				if (type == "nodeid") {
                    Id idfe;
                    vb[0]->get(idfe, 0);
                    Node* cur = searchId<Node>(femodel, kwsource, IdKey(idfe));
					if (cur!=nullptr)
						femodel->get<T>(id)->setOrigin(cur->getId());
				}
				else if (type == "coord") {
                    std::vector<double> coord;
                    vb[0]->get(coord);
					//add node for origin
					std::ostringstream oss;
					oss << "NodeCreateforOrg_frame_" << id;
					Node* ndorg = new Node();
					ndorg->setCoord(coord[0], coord[1], coord[2]);
					femodel->set(ndorg, oss.str());
					femodel->get<T>(id)->setOrigin(ndorg->getId());
				}
				else if (type == "vector") {
					//add node for origin
					std::ostringstream oss;
					oss << "NodeCreateforFrame_" << id;
					std::vector<double> coord;
					coord.push_back(0.0);
					coord.push_back(0.0);
					coord.push_back(0.0);
					Node* ndorg = new Node();
					ndorg->setCoord(coord[0], coord[1], coord[2]);
					femodel->set(ndorg, oss.str());
					femodel->get<T>(id)->setOrigin(ndorg->getId());
				}
			}

			template<typename T>
            void apply_setFirstAxis<T>::Apply(const Id id, const std::vector<var*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
				std::string type;
                vb[1]->get(type, 0);
                // get idf for FirstAxis
				if (type == "nodeid") {
                    Id idfe;
                    vb[0]->get(idfe, 0);
                    Node* cur = searchId<Node>(femodel, kwsource, IdKey(idfe));
					if (cur != nullptr)
						femodel->get<T>(id)->setFirstDirection(cur->getId());
				}
				else if (type == "coord") {
                    std::vector<double> coord;
                    vb[0]->get(coord);
					//add node for FirstAxis
					std::ostringstream oss;
					oss << "NodeCreateforFirstA_frame_" << id;
					Node* ndfa = new Node();
					ndfa->setCoord(coord[0], coord[1], coord[2]);
					femodel->set(ndfa, oss.str());
					femodel->get<T>(id)->setFirstDirection(ndfa->getId());
				}
				else if (type == "vector") {
                    std::vector<double> vect;
                    vb[0]->get(vect);
					if (!femodel->get<T>(id)->hasOrigin()) {
						//choose a node as origin
						femodel->get<T>(id)->setOrigin(femodel->getNodes().getMaxId());
					}
					Id idorgpiper = femodel->get<T>(id)->getOriginId();
					double orgx = femodel->getNode(idorgpiper).getCoordX();
					double orgy = femodel->getNode(idorgpiper).getCoordY();
					double orgz = femodel->getNode(idorgpiper).getCoordZ();
					//add node for FirstAxis
					std::ostringstream oss;
					oss << "NodeCreateforFirstA_frame_" << id;
					std::vector<double> coord;
					coord.push_back(orgx + vect[0]);
					coord.push_back(orgy + vect[1]);
					coord.push_back(orgz + vect[2]);
					Node* ndfa = new Node();
					ndfa->setCoord(coord[0], coord[1], coord[2]);
					femodel->set(ndfa, oss.str());
					//femodel->set( ndfa);
					femodel->get<T>(id)->setFirstDirection(ndfa->getId());
				}
			}

			template<typename T>
            void apply_setPlane<T>::Apply(const Id id, const std::vector<var*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
                std::string type;
                vb[1]->get(type, 0); 
				if (type == "nodeid") {
                    Id idfe;
                    vb[0]->get(idfe, 0);
                    Node* cur = searchId<Node>(femodel, kwsource, IdKey(idfe));
					if (cur != nullptr)
						femodel->get<T>(id)->setSecondDirection(cur->getId());
				}
				else if (type == "coord") {
                    std::vector<double> coord;
                    vb[0]->get(coord);
					// create id for plane node to be created
					//add node for plane
					std::ostringstream oss;
					oss << "NodeCreateforSecondA_frame_" << id;
					Node* ndpl = new Node();
					ndpl->setCoord(coord[0], coord[1], coord[2]);
					femodel->set(ndpl, oss.str());
					femodel->get<T>(id)->setSecondDirection(ndpl->getId());
				}
				else if (type == "vector") {
                    std::vector<double> vect;
                    vb[0]->get(vect);
					if (!femodel->get<T>(id)->hasOrigin()) {
						//choose a node as origin
						femodel->get<T>(id)->setOrigin(femodel->getNodes().getMaxId());
					}
					Id idorgpiper = femodel->get<T>(id)->getOriginId();
					double orgx = femodel->getNode(idorgpiper).getCoordX();
					double orgy = femodel->getNode(idorgpiper).getCoordY();
					double orgz = femodel->getNode(idorgpiper).getCoordZ();
					//add node for plane
					std::ostringstream oss;
					oss << "NodeCreateforSecondA_frame_" << id;
					std::vector<double> coord;
					coord.push_back(orgx + vect[0]);
					coord.push_back(orgy + vect[1]);
					coord.push_back(orgz + vect[2]);
					Node* ndpl = new Node();
					ndpl->setCoord(coord[0], coord[1], coord[2]);
					femodel->set(ndpl, oss.str());
					femodel->get<T>(id)->setFirstDirection(ndpl->getId());
				}
			}

			template<typename T>
            void apply_setFirstDirection<T>::Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel) {
                std::string strdirection;
                vb[0]->get(strdirection, 0);
				std::transform(strdirection.begin(), strdirection.end(), strdirection.begin(), ::tolower);
				AxisName direction;
				if (strdirection == "x")
					direction = AxisName::X;
				else if (strdirection == "y")
					direction = AxisName::Y;
				else if (strdirection == "z")
					direction = AxisName::Z;
				femodel->get<T>(id)->setFirstDirection(direction);
			}


			template<typename T>
            void apply_setSecondDirection<T>::Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel) {
				std::string strdirection;
                vb[0]->get(strdirection, 0); 
                std::transform(strdirection.begin(), strdirection.end(), strdirection.begin(), ::tolower);
				AxisName direction;
				if (strdirection == "x")
					direction = AxisName::X;
				else if (strdirection == "y")
					direction = AxisName::Y;
				else if (strdirection == "z")
					direction = AxisName::Z;
				femodel->get<T>(id)->setSecondDirection(direction);
			}


			template<typename T, typename Tadd>
            void apply_addInGroup<T, Tadd>::Apply(const Id id, const std::vector<var*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
				std::vector<IdKey> addvendorid;
                vb[0]->convertIdKey(addvendorid);
				VId vidpiper;
				for (std::vector<IdKey>::const_iterator iti = addvendorid.begin(); iti != addvendorid.end(); ++iti) {
                    Tadd * cur = searchId<Tadd>(femodel, kwsource, *iti);
					if (cur != nullptr)
						vidpiper.push_back(cur->getId());
				}
				femodel->get<T>(id)->addInGroup(vidpiper);

			}

			//template<typename T>
			//void apply_setFrame<T>::Apply(const Id id, const vectorVar& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
			//	//std::vector<IdKey> addvendorid;
			//	//vb[0]->convertIdKey( addvendorid);
			//	//Id idframe;
			//	//if (IdGenerator<Frame>::searchId(idframe, kwsource, addvendorid[0])) {
			//	//	Eigen::Quaternion<double> quat=femodel->getFrameOrientation( idframe);
			//	//	Eigen::Matrix3d orient =  quat.toRotationMatrix();
			//	//	Coord org=femodel->getFrameOrigin( idframe);
			//	//	std::vector<double> coord;
			//	//	coord.push_back(org[0]+orient(0,0));
			//	//	coord.push_back(org[1]+orient(0,1));
			//	//	coord.push_back(org[2]+orient(0,2));					
			//	//	//Id idaxe=Node::getIdfromIdFormat( detail::IdFormat("NodeCreateforJoint",femodel->getNodes().getMaxId()+1));
			//	//	Node* nd=new Node( "NodeCreateforJoint");
			//	//	nd->setCoord( coord[0], coord[1], coord[2]);
			//	//	femodel->set( nd);
			//	//	//femodel->get<T>( id)->addNodeDef( idaxe);
			//	//}
			//}

			template<typename T>
            void apply_setValue<T>::Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel) {
                std::string paramname;
                vb[1]->get(paramname, 0);
                std::vector<double> value;
                vb[0]->get(value);
				femodel->setParametersValue(id, paramname, value);
			}


			//}

		}
	}
}
