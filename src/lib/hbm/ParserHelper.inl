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
			void Factory<T>::Register(const std::string& key,T* obj)
			{
				if(m_map.find(key)==m_map.end()) {
					m_map[key]=obj;
				}
			}

			template< typename T>
			T* Factory<T>::Create(const std::string& key) const {
				T* tmp=0;
                typename std::map<std::string, T*>::const_iterator it=m_map.find(key);
				if(it!=m_map.end())  {
					tmp=((*it).second)->Clone();
				}
				return tmp;
			}

			template< typename T>
			void Factory<T>::clear( ) {
				if(m_map.size()>0){
                    for(std::map<std::string,Term*>::iterator itc=m_map.begin(); itc!=m_map.end(); ++itc)
						if(itc->second != nullptr)
							delete itc->second;
					m_map.clear();
				}
			}
			template<typename T>
			void Var<T>::convertIdVendor( std::vector<detail::IdVendor>& idv) const {
				for(typename std::vector<T>::const_iterator it=m_var.begin(); it!=m_var.end(); ++it) {
					if (m_type==TypeVar::UIpos || m_type==TypeVar::C || m_type==TypeVar::UI ) {
						detail::IdVendor curidv( (*it));
						idv.push_back( curidv);
					}
				}
			}

			template<class T>
			std::istream& operator>>(std::istream& is, Var<T>* obj)
			{
				// read obj from stream
				T tmp;
				if (is >> tmp)
					obj->m_var.push_back( tmp);
				//obj.setValue( tmp);
				return is;
			}

			template<class T>
			std::ostream& operator<<(std::ostream& is, const Var<T>* obj)
			{
				// read obj from stream
				for (size_t s=0; s< obj.size(); s++) {
					is << obj->m_var[s];
				}
				return is;
			}



			template<class T> const T& VarBase::get( const int& n) const
			{ return dynamic_cast<const Var<T>&>(*this).get(n); }
			template<class T> const std::vector<T>& VarBase::get( ) const
			{ return dynamic_cast<const Var<T>&>(*this).get( ); }
			template<class T, class U> void VarBase::setValue( const U& rhs)
			{ return dynamic_cast<Var<T>&>(*this).setValue( rhs); }


			template<class T>
			void catchValue( std::stringstream& ss, Var<T>* var, const ParseParam& pp, const std::string& varname) {
				if (pp.m_length>0) // fiexed format
					catchParameterValueinLineFixeFormat( ss, var, pp);
				else
					catchParameterValueinLineSeparatorFormat( ss, var, pp);
				if (var->size() == 0) {
					std::stringstream str;
					str << "[FAILED] Variable: " << varname << ": exptected size (" << pp.m_repeat << ") is not respected - current size("<< var->size() << ")" << std::endl;
					throw std::runtime_error(str.str().c_str());
					return ;
				}

			}

			template<class T>
			void catchParameterValueinLineFixeFormat(std::stringstream& ss, Var<T>* var, const ParseParam& pp) {
				if (pp.m_offset>0)
					ss.seekg(pp.m_offset, std::ios_base::cur);
				unsigned int n=0;
				while ((!ss.eof()) & (n<pp.m_repeat)) {
					ss >> fixedwidth_read( var, pp.m_length);
					ss.seekg( pp.m_offrepeat, std::ios_base::cur);
					n++;
				}
			}

			template<class T>
			void catchParameterValueinLineSeparatorFormat( std::stringstream& ss, Var<T>* var,const ParseParam& pp) {
				//find separator in line
				std::string ss_str = ss.str();
				std::vector<std::string> tokens;
				if (pp.m_sep==" ")
					boost::split(tokens, ss_str, boost::is_any_of(pp.m_sep), boost::token_compress_on);
				else
					boost::split(tokens, ss_str, boost::is_any_of(pp.m_sep));
				//catch  just after the offset sperator
				unsigned int n=0;
				unsigned int curoff=pp.m_offset;
				while((curoff<tokens.size()) && (n<pp.m_repeat)) {

					std::stringstream os( tokens[curoff]);
					os >> var;
					n++;
					curoff = pp.m_offset+n*pp.m_offrepeat;
				}
			}



			template< typename T>
			bool searchId(Id& idpiper, const detail::IdVendor& idvendor, const std::set<std::string>& kwsource) {
				for(std::set<std::string>::const_iterator it=kwsource.begin(); it!=kwsource.end(); ++it) {
					if (T::isRegisteredIdFormat(detail::IdFormat(*it, idvendor.m_id(), idvendor.m_idstr()))) {
						idpiper =  T::getIdfromIdFormat( detail::IdFormat(*it, idvendor.m_id(), idvendor.m_idstr()));
						return true;
					}
				}
				return false;
			}

			template< typename T>
			bool searchId(Id& idpiper, const detail::IdVendor& idvendor, const std::string& kwsource) {
				if (T::isRegisteredIdFormat(detail::IdFormat(kwsource, idvendor))) {
					idpiper =  T::getIdfromIdFormat( detail::IdFormat(kwsource, idvendor));
					return true;
				}
				return false;
			}


			template<typename T>
			void apply_getId(VId& vid, const methodContext& methodinfo, const vectorVar& localvar, FEModel* femodel, const std::string& kw) { 
				std::vector<Id> vidpiper;
				T* curobj=nullptr;
				std::vector<VarBase*> loc = localvar.getVar( methodinfo.method_input[0]);

				for (std::vector<VarBase*>::const_iterator itv=loc.begin(); itv!=loc.end(); ++itv) {
					Id id;
					std::vector<detail::IdVendor> idv;
					(*itv)->convertIdVendor( idv);
					if (T::isRegisteredIdFormat( detail::IdFormat(kw, idv[0].m_id(), idv[0].m_idstr()))) {
						id = T::getIdfromIdFormat( detail::IdFormat(kw, idv[0].m_id(), idv[0].m_idstr())) ;
						if (femodel->idExist<T>( id)) {	
							vid.push_back( id);
						}
					}
				}
			}

			template<typename T>
			std::vector<Id> apply_setId( const methodContext& methodinfo, vectorVar& localvar, FEModel* femodel, const std::string& kw) { 
				std::vector<std::vector<VarBase*>> locvar = methodinfo.getInput( localvar);
				std::vector<VarBase*> loc=locvar[0];
				std::string srcekw;
				//if (locvar.size() == 1) {
				//	srcekw = kw;
				//}
				//else {
				//	std::vector<VarBase*> loc=locvar[1];
				//	srcekw = loc[0]->get<std::string>(0);
				//}				
				std::vector<Id> vidpiper;
				T* curobj=nullptr;
				
				for (std::vector<VarBase*>::const_iterator itv=loc.begin(); itv!=loc.end(); ++itv) {
					std::vector<detail::IdVendor> idv;
					(*itv)->convertIdVendor( idv);
					Id id=T::getIdfromIdFormat( detail::IdFormat(kw, idv[0].m_id(), idv[0].m_idstr())) ; // get piper id
					if (!femodel->idExist<T>( id)) {	
						curobj=new T( kw, idv[0].m_id(), idv[0].m_idstr());
						femodel->set( curobj);
					}
					vidpiper.push_back( id);
				}
				return vidpiper;
			}

			template< typename PoliticMethod>
			void applyMethod( const  std::vector<Id>& id, const methodContext& methodinfo, vectorVar& localvar, FEModel* femodel) { 
				std::vector<std::vector<VarBase*>> loc = methodinfo.getInput( localvar);
				//
				// iterator on id
				std::vector<Id>::const_iterator itid=id.begin();
				bool spy=false;
				size_t nb=loc[0].size(); 
				if (id.size() == nb)
					spy=true;
				int nid=0;
				for(size_t n=0; n<nb; n++) {
					std::vector<VarBase*> locs;
					for (size_t nn=0; nn<loc.size(); nn++) {
						if (loc[nn].size()>1)
							locs.push_back( loc[nn][n]);
						else
							locs.push_back( loc[nn][0]);
					}
					PoliticMethod::Apply( id[nid], locs, femodel);
					if (spy)
						nid++;
				}
			}

			template< typename PoliticMethod>
			void applyMethod( const  std::vector<Id>& id, const methodContext& methodinfo, vectorVar& localvar, const std::set<std::string>& kwsource, FEModel* femodel) { 
				std::vector<std::vector<VarBase*>> loc = methodinfo.getInput( localvar);
				//
				std::vector<Id>::const_iterator itid=id.begin();
				bool spy=false;
				size_t nb=loc[0].size(); 
				if (id.size() == nb)
					spy=true;
				int nid=0;
				for(size_t n=0; n<nb; n++) {
					std::vector<VarBase*> locs;
					for (size_t nn=0; nn<loc.size(); nn++) {
						if (loc[nn].size()>1)
							locs.push_back( loc[nn][n]);
						else
							locs.push_back( loc[nn][0]);
					}
					PoliticMethod::Apply( id[nid], locs, kwsource,femodel);
					if (spy)
						nid++;
				}
			}



			template<typename T>
			void  apply_setName<T>::Apply( const Id id, const std::vector<VarBase*>& vb, FEModel* femodel) {
				std::string name =vb[0]->get<std::string>(0); //get coord
				femodel->get<T>( id)->setName( name);
			}

			template<typename T>
			void  apply_setType<T>::Apply( const Id id, const std::vector<VarBase*>& vb, FEModel* femodel) {
				std::string type =vb[0]->get<std::string>(0); //get coord
				femodel->get<T>( id)->setType( type);
			}


			template<typename T>
			void apply_setCoord<T>::Apply( const Id id, const std::vector<VarBase*>& vb, FEModel* femodel) {
				// get id of current object to manipulate
				std::vector<double> coord =vb[0]->get<double>(); //get coord
				femodel->get<T>( id)->setCoord( coord[0], coord[1], coord[2]);
			}



			template<typename T>
			void apply_setElemDef<T>::Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
				std::vector<Id> elemVendor = vb[0]->get<Id>();  //get elem def (vector of nid)
				//determine type of element for number of unique nid
				int n=uniqueValue<Id>(elemVendor);
				//ElementType type = T::getTypeFromN( n);
				//femodel->get<T>( id)->setType( type);
				std::vector<Id> elemdef; //nid piper for eleme def
				for (std::vector<Id>::const_iterator iti=elemVendor.begin(); iti!=elemVendor.end(); ++iti) {
					Id idpiperadd;
					if(searchId<Node>(idpiperadd, *iti, kwsource))
						elemdef.push_back( idpiperadd);
					else {
						// register new node id
						Id curid= *iti;
						elemdef.push_back( Node::getIdfromIdFormat( *kwsource.begin(), *iti));
					}
				}
				if (elemdef.size() == elemVendor.size()) {
					femodel->get<T>( id)->setElemDef( elemdef);
					femodel->get<T>( id)->orderElement();
				}

			}


			template<typename T> 
			void apply_setOrigin<T>::Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
				std::string type =  vb[1]->get<std::string>( 0);
				// get idf for origin
				if (type == "nodeid") {
					Id idVendor = vb[0]->get<Id>( 0);  //get node id  that  defines origin
					Id idpiperadd;
					if(searchId<Node>(idpiperadd, idVendor, kwsource))
						femodel->get<T>( id)->setOrigin( idpiperadd);
				}
				else if (type == "coord") {
					std::vector<double> coord = vb[0]->get<double>( );  //get coord  that  defines origin
					//add node for origin
					std::ostringstream oss;
					oss << "NodeCreateforOrg_frame_" << id;
					Node* ndorg=new Node(oss.str() );
					ndorg->setCoord( coord[0],coord[1],coord[2]);
					femodel->set( ndorg);
					femodel->get<T>( id)->setOrigin( ndorg->getId());
				}
				else if (type == "vector") {
					//add node for origin
					std::vector<double> coord;
					coord.push_back(0.0);
					coord.push_back(0.0);
					coord.push_back(0.0);
					Node* ndorg=new Node("NodeCreateforFrame");
					ndorg->setCoord( coord[0],coord[1],coord[2]);
					femodel->set( ndorg);
					femodel->get<T>( id)->setOrigin( ndorg->getId());
				}
			}

			template<typename T>
			void apply_setFirstAxis<T>::Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
				std::string type =  vb[1]->get<std::string>( 0);
				// get idf for FirstAxis
				if (type == "nodeid") {
					Id idVendor = vb[0]->get<Id>( 0);  //get node id  that  defines origin
					Id idpiperadd;
					if(searchId<Node>(idpiperadd, idVendor, kwsource))
						femodel->get<T>( id)->setFirstDirection( idpiperadd);
				}
				else if (type == "coord") {
					std::vector<double> coord = vb[0]->get<double>( );  //get coord  that  defines origin
					//add node for FirstAxis
					std::ostringstream oss;
					oss << "NodeCreateforFirstA_frame_" << id;
					Node* ndfa=new Node(oss.str());
					ndfa->setCoord( coord[0],coord[1],coord[2]);
					femodel->set( ndfa);
					femodel->get<T>( id)->setFirstDirection( ndfa->getId());
				}
				else if (type == "vector") {
					std::vector<double> vect = vb[0]->get<double>( );  //get vector  that  defines FirstAxis
					if (!femodel->get<T>( id)->hasOrigin()) {
						//choose a node as origin
						femodel->get<T>( id)->setOrigin( femodel->getNodes().getMaxId());
					}
					Id idorgpiper = femodel->get<T>( id)->getOriginId();

					double orgx = femodel->getNode( idorgpiper).getCoordX();
					double orgy = femodel->getNode( idorgpiper).getCoordY();
					double orgz = femodel->getNode( idorgpiper).getCoordZ();
					Id idfa=Node::getIdfromIdFormat( IdFormat("NodeCreateforFrame",femodel->getNodes().getMaxId()+1));

					//add node for FirstAxis
					std::vector<double> coord;
					coord.push_back(orgx+vect[0]);
					coord.push_back(orgy+vect[1]);
					coord.push_back(orgz+vect[2]);
					Node* ndfa=new Node("NodeCreateforFrame");
					ndfa->setCoord( coord[0],coord[1],coord[2]);
					femodel->set( ndfa);
					femodel->get<T>( id)->setFirstDirection( ndfa->getId());
				}
			}

			template<typename T>
			void apply_setPlane<T>::Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
				std::string type =  vb[1]->get<std::string>( 0);
				if (type == "nodeid") {
					Id idVendor = vb[0]->get<Id>( 0);  //get node id  that  defines plane
					Id idpiperadd;
					if(searchId<Node>(idpiperadd, idVendor, kwsource))
						femodel->get<T>( id)->setSecondDirection( idpiperadd);
				}
				else if (type == "coord") {
					std::vector<double> coord = vb[0]->get<double>( );  //get coord  that  defines origin
					// create id for plane node to be created
					//add node for plane
					std::ostringstream oss;
					oss << "NodeCreateforSecondA_frame_" << id;
					Node* ndpl=new Node(oss.str());
					ndpl->setCoord( coord[0],coord[1],coord[2]);
					femodel->set( ndpl);
					femodel->get<T>( id)->setSecondDirection( ndpl->getId());
				}
				else if (type == "vector") {
					std::vector<double> vect = vb[0]->get<double>( );  //get vector  that  defines plane
					if (!femodel->get<T>( id)->hasOrigin()) {
						//choose a node as origin
						femodel->get<T>( id)->setOrigin( femodel->getNodes().getMaxId());
					}
					Id idorgpiper = femodel->get<T>( id)->getOriginId();

					double orgx = femodel->getNode( idorgpiper).getCoordX();
					double orgy = femodel->getNode( idorgpiper).getCoordY();
					double orgz = femodel->getNode( idorgpiper).getCoordZ();
					Id idpl=Node::getIdfromIdFormat( IdFormat("NodeCreateforFrame",femodel->getNodes().getMaxId()+1));

					//add node for plane
					std::vector<double> coord;
					coord.push_back(orgx+vect[0]);
					coord.push_back(orgy+vect[1]);
					coord.push_back(orgz+vect[2]);
					Node* ndpl=new Node("NodeCreateforFrame");
					ndpl->setCoord( coord[0],coord[1],coord[2]);
					femodel->set( ndpl);
					femodel->get<T>( id)->setFirstDirection( ndpl->getId());
				}
			}

			template<typename T>
			void apply_setFirstDirection<T>::Apply( const Id id, const std::vector<VarBase*>& vb, FEModel* femodel) {
				std::string strdirection =  vb[0]->get<std::string>( 0);
				std::transform(strdirection.begin(), strdirection.end(), strdirection.begin(), ::tolower);
				AxisName direction;
				if (strdirection=="x")
					direction=AxisName::X;
				else if (strdirection=="y")
					direction=AxisName::Y;
				else if (strdirection=="z")
					direction=AxisName::Z;
				femodel->get<T>( id)->setFirstDirection( direction);
			}


			template<typename T>
			void apply_setSecondDirection<T>::Apply( const Id id, const std::vector<VarBase*>& vb, FEModel* femodel) {
				std::string strdirection =  vb[0]->get<std::string>( 0);
				std::transform(strdirection.begin(), strdirection.end(), strdirection.begin(), ::tolower);
				AxisName direction;
				if (strdirection=="x")
					direction=AxisName::X;
				else if (strdirection=="y")
					direction=AxisName::Y;
				else if (strdirection=="z")
					direction=AxisName::Z;
				femodel->get<T>( id)->setSecondDirection( direction);			
			}


			template<typename T, typename Tadd>
			void apply_addInGroup<T, Tadd>::Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
				std::vector<detail::IdVendor> addvendorid;
				vb[0]->convertIdVendor( addvendorid);
				for (std::vector<detail::IdVendor>::const_iterator iti=addvendorid.begin(); iti!=addvendorid.end(); ++iti) {
					Id idpiperadd;
					if(searchId<Tadd>(idpiperadd, *iti, kwsource))
						femodel->get<T>( id)->addInGroup( idpiperadd);
				}
			}

			//template<typename T>
			//void apply_setCenter<T>::Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
			//	std::vector<IdVendor> addvendorid;
			//	vb[0]->convertIdVendor( addvendorid);
			//	for (std::vector<IdVendor>::const_iterator iti=addvendorid.begin(); iti!=addvendorid.end(); ++iti) {
			//		Id idpiperadd;
			//		if(searchId<Node>(idpiperadd, *iti, kwsource)) {
			//			//create a new Frame in femodel
			//			//Id idnewframe = Frame::getIdfromIdFormat( IdFormat("FrameSupportJoint",femodel->getFrames().getMaxId()+1));
			//			Frame* fr=new Frame( "FrameSupportJoint", femodel->getFrames().getMaxId()+1);
			//			//set origin of the frame
			//			fr->setOrigin( idpiperadd) ;
			//			//add new frame in femodel
			//			femodel->set<Frame>( fr);
			//			// 
			//			femodel->get<T>( id)->setJointFrameId( fr->getId());
			//		}
			//	}
			//}

			//template<typename T>
			//void apply_setAxis<T>::Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
			//	std::vector<IdVendor> addvendorid;
			//	vb[0]->convertIdVendor( addvendorid);
			//	for (std::vector<IdVendor>::const_iterator iti=addvendorid.begin(); iti!=addvendorid.end(); ++iti) {
			//		Id idpiperadd;
			//		if(searchId<Node>(idpiperadd, *iti, kwsource)) {
			//			//get frame of the joint
			//			Id frid = femodel->getJoint( id).getJointFrameId();
			//			Frame fr=femodel->getFrame( frid);
			//			fr.setFirstDirection( idpiperadd);
			//			fr.setFirstDirection( AxisName::X);
			//			//
			//			Coord ndfirst = femodel->getNode( idpiperadd).get();
			//			double x=ndfirst[0] + 2;
			//			double y=ndfirst[1] + 5;
			//			double z=ndfirst[2] + 3;
			//			Node* newnode = new Node( "NodeAdded"); 
			//			newnode->setCoord( x,y,z);
			//			femodel->set<Node>( newnode);
			//			fr.setSecondDirection( newnode->getId());
			//			fr.setSecondDirection( AxisName::Y);
			//			// set dof of the revolute
			//			std::array<bool,6> dof={false,false,false,true, false, false};
			//			femodel->getJoint( id).setDoF( dof);
			//		}
			//	}
			//}

			template<typename T>
			void apply_setFrame<T>::Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
				std::vector<IdVendor> addvendorid;
				vb[0]->convertIdVendor( addvendorid);
				Id idframe;
				if (searchId<Frame>(idframe, addvendorid[0], kwsource)) {
					Eigen::Quaternion<double> quat=femodel->getFrameOrientation( idframe);
					Eigen::Matrix3d orient =  quat.toRotationMatrix();
					Coord org=femodel->getFrameOrigin( idframe);
					std::vector<double> coord;
					coord.push_back(org[0]+orient(0,0));
					coord.push_back(org[1]+orient(0,1));
					coord.push_back(org[2]+orient(0,2));					
					Id idaxe=Node::getIdfromIdFormat( detail::IdFormat("NodeCreateforJoint",femodel->getNodes().getMaxId()+1));
					Node* nd=new Node(idaxe,coord[0],coord[1],coord[2]);
					femodel->set( nd);
					//femodel->get<T>( id)->addNodeDef( idaxe);
				}
			}

			//template<typename T>
			//void apply_setDof<T>::Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel) {
			//	std::string strdof=vb[0]->get<std::string>( 0);
			//	std::array<bool,6> arraydof;
			//	bool value;
			//	std::stringstream elemValue( strdof);
			//	int n=0;
			//	while(elemValue >> value){
			//		arraydof[n] = value;
			//		n++;
			//	}
			//	femodel->get<T>( id)->setDoF( arraydof);
			//}

			template<typename T>
			void apply_setValue<T>::Apply( const Id id, const std::vector<VarBase*>& vb, FEModel* femodel) {
				std::string paramname =  vb[1]->get<std::string>( 0);
				std::vector<double> value =  vb[0]->get<double>( );
				//femodel->get<T>( id)->setValue( paramname, value);
				femodel->getParameters().setValue( id, paramname, value);
			}

			template<typename T>
			std::vector<Id> chekIdtoUpdate( const methodContext& methodinfo, const vectorVar& localvar, FEModel* femodel, const std::string& kw) { 
				std::vector<Id> vidpiper;
				T* curobj=nullptr;
                std::vector<VarBase*> loc = localvar.getVar( methodinfo.method_input[0]);

				for (std::vector<VarBase*>::const_iterator itv=loc.begin(); itv!=loc.end(); ++itv) {
					Id id;
					std::vector<IdVendor> idv;
					(*itv)->convertIdVendor( idv);
					id = T::getIdfromIdFormat( detail::IdFormat(kw, idv[0])) ;
					vidpiper.push_back( id);
				}
				return vidpiper;

			}

		}
	}
}
