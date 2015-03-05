#include <iomanip>

#include <boost/algorithm/string.hpp>

#include "FEModel.h"

namespace piper {
	namespace hbm {

		namespace parser {
			

			template<class T>
			void catchParameterValueinLineFixeFormat(std::stringstream& ss, Var<T>* var, const unsigned int& offset, const unsigned int& length, const unsigned int& repeat) {
				if (offset>0)
					ss.seekg(offset, std::ios_base::cur);
				unsigned int n=0;
				while ((!ss.eof()) & (n<repeat)) {
					ss >> fixedwidth_read( var, length);
					n++;
				}
			}

			template<class T>
			void catchParameterValueinLineSeparatorFormat( std::stringstream& ss, Var<T>* var, const unsigned int& offset, std::string& sep, const unsigned int& repeat) {
				//find separator in line
                std::string ss_str = ss.str();
				std::vector<std::string> tokens;
                boost::split(tokens, ss_str, boost::is_any_of(sep), boost::token_compress_on);
				//catch  just after the offset sperator
				unsigned int n=0;
				while((offset<tokens.size()) && (n<repeat)) {
					std::stringstream os( tokens[offset]);
					os >> var;
					//
					//size_t pos= ss.str().find_last_of(tokens[offset]);
					//string tmp=ss.str();
					std::stringstream sss(ss.str().substr( ss.str().find_last_of(tokens[offset])+1, std::string::npos));
                    ss.clear();
					ss<<sss.rdbuf();;
					n++;
				}
			}


			template<class T>
			std::istream& operator>>(std::istream& is, Var<T>* obj)
			{
				// read obj from stream
				T tmp;
				is >> tmp;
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



			template<typename T>
			void ParseAction::setId( std::set<std::string>& method_input, vectorVar& localvar, FEModel* femodel, std::string& kw) { 
				T* curobj=nullptr;
				std::vector<VarBase*> loc = localvar.getVar( *method_input.begin());
				for (std::vector<VarBase*>::const_iterator itv=loc.begin(); itv!=loc.end(); ++itv) {
					Id id;
					if (localvar.getVarType( *method_input.begin())==vectorVar::VarType::UIpos) {
						Id nid = (*itv)->get<Id>(0);
						id = T::getIdfromIdFormat( IdFormat(kw, nid)) ;
					}
					else if (localvar.getVarType( *method_input.begin())==vectorVar::VarType::C) {
                        std::string nid = (*itv)->get<std::string>(0);
						id = T::getIdfromIdFormat( IdFormat(kw, nid)) ;
					}
					if (!femodel->idExist<T>( id)) {								
						curobj=new T( );
						curobj->setId( id);
						femodel->set( curobj);
					}
				}
			}



			template<typename PoliticMethod>
			void ParseAction::applyMethod( const std::string methodname, const Object::MethodInputCont& method_input, vectorVar& localvar, FEModel* femodel, const std::string& kw, const std::string& extvar) {
				// name of local varialb associate with method to apply
				std::set<std::string> curinput = method_input.at( methodname) ;
				// local variable for method input
				std::vector<std::string> loc;
				loc.push_back( extvar);
				// local variable to identify obect to manipulate
				std::string setid="setId";
				std::vector<VarBase*> locidobj = localvar.getVar( *method_input.at(setid).begin());
				vectorVar::VarType type = localvar.getVarType( *method_input.at(setid).begin());
				// iterator on object to manipualte
				std::vector<VarBase*>::const_iterator it_locidobj=locidobj.begin();
				for (std::vector<std::string>::const_iterator itv=loc.begin(); itv!=loc.end(); ++itv) {
					PoliticMethod::Apply( type, *it_locidobj, *itv, femodel, kw);
					if (locidobj.size() == loc.size()) // if one object for each variable
						++it_locidobj;
				}
			}


			template< typename PoliticMethod>
			void ParseAction::applyMethod( const std::string methodname, const Object::MethodInputCont& method_input, vectorVar& localvar, FEModel* femodel, const std::string& kw) { 
				// name of local varialb associate with method to apply
				std::set<std::string> curinput = method_input.at( methodname) ;
				// local variable for method input
				std::vector<VarBase*> loc = localvar.getVar( *curinput.begin());
				// local variable to identify obect to manipulate
				std::string setid="setId";
				std::vector<VarBase*> locidobj = localvar.getVar( *method_input.at(setid).begin());
				vectorVar::VarType type = localvar.getVarType( *method_input.at(setid).begin());
				// iterator on object to manipualte
				std::vector<VarBase*>::const_iterator it_locidobj=locidobj.begin();
				for (std::vector<VarBase*>::const_iterator itv=loc.begin(); itv!=loc.end(); ++itv) {
					PoliticMethod::Apply( type, *it_locidobj, *itv, femodel, kw);
					if (locidobj.size() == loc.size()) // if one object for each variable
						++it_locidobj;
				}
			}

			template< typename PoliticMethod>
			void ParseAction::applyMethod( const std::string methodname, const Object::MethodInputCont& method_input, vectorVar& localvar, const std::set<std::string>& kwsource, FEModel* femodel, const std::string& kw) { 
				// name of local varialb associate with method to apply
				std::set<std::string> curinput = method_input.at( methodname) ;
				// local variable for method input
				std::vector<VarBase*> loc = localvar.getVar( *curinput.begin());
				// local variable to identify obect to manipualte
				std::string setid="setId";
				std::vector<VarBase*> locidobj = localvar.getVar( *method_input.at(setid).begin());
				vectorVar::VarType type = localvar.getVarType( *method_input.at(setid).begin());
				// iterator on object to manipualte
				std::vector<VarBase*>::const_iterator it_locidobj=locidobj.begin();
				for (std::vector<VarBase*>::const_iterator itv=loc.begin(); itv!=loc.end(); ++itv) {
					PoliticMethod::Apply( type, *it_locidobj, *itv, kwsource, femodel, kw);
					if (locidobj.size() == loc.size()) // if one object for each variable
						++it_locidobj;
				}
			}




			template< typename T, typename typeId>
			bool ParseAction::searchId(Id& idpiper, const typeId& idvendor, const std::set<std::string>& kwsource) {
                for(std::set<std::string>::const_iterator it=kwsource.begin(); it!=kwsource.end(); ++it) {
					if (T::isRegisteredIdFormat(IdFormat(*it, idvendor))) {
						idpiper =  T::getIdfromIdFormat( IdFormat(*it, idvendor));
						return true;
					}
				}
				return false;
			}

			template< typename T, typename typeId>
			bool ParseAction::searchId(Id& idpiper, const typeId& idvendor, const std::string& kwsource) {
				if (T::isRegisteredIdFormat(IdFormat(kwsource, idvendor))) {
					idpiper =  T::getIdfromIdFormat( IdFormat(kwsource, idvendor));
					return true;
				}
				return false;
			}

			template<typename T>
			void ParseAction::setName<T>::Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, FEModel* femodel, const std::string& kw) {
				std::string curname=vb->get<std::string>(0); //get current name to set
				// get id of current object to manipulate
				Id idpiper;
				if (type==vectorVar::VarType::C)
                    searchId<T, std::string>( idpiper, curobj->get<std::string>(0), kw);
				else
					searchId<T, Id>( idpiper,curobj->get<Id>(0), kw);
				femodel->get<T>( idpiper)->setName( curname);
			}

			template<typename T>
			void ParseAction::setType<T>::Apply(vectorVar::VarType type, VarBase* curobj, const std::string&  vb, FEModel* femodel, const std::string& kw) {
				// get id of current object to manipulate
				Id idpiper;
				if (type==vectorVar::VarType::C)
                    searchId<T, std::string>( idpiper, curobj->get<std::string>(0), kw);
				else
					searchId<T, Id>( idpiper,curobj->get<Id>(0), kw);
				femodel->get<T>( idpiper)->setType( vb);
			}


			template<typename T>
			void ParseAction::setCoord<T>::Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, FEModel* femodel, const std::string& kw) {
				// get id of current object to manipulate
				Id idpiper;
				if (type==vectorVar::VarType::C)
                    searchId<T, std::string>( idpiper, curobj->get<std::string>(0), kw);
				else
					searchId<T, Id>( idpiper,curobj->get<Id>(0), kw);
                std::vector<double> coord =vb->get<double>(); //get coord
				femodel->get<T>( idpiper)->setCoord( coord[0], coord[1], coord[2]);
			}




			template<typename T, typename Tadd>
			void ParseAction::addInGroup<T, Tadd>::Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, const std::set<std::string>& kwsource, FEModel* femodel, const std::string& kw) {
				std::vector<Id> addvendorid = vb->get<Id>();  //get current Idvendor to apply
				// get id of current object to manipulate
				Id idpiper;
				if (type==vectorVar::VarType::C)
                    searchId<T, std::string>( idpiper, curobj->get<std::string>(0), kw);
				else
					searchId<T, Id>( idpiper,curobj->get<Id>(0), kw);
				for (std::vector<Id>::const_iterator iti=addvendorid.begin(); iti!=addvendorid.end(); ++iti) {
					Id idpiperadd;
					if(searchId<Tadd>(idpiperadd, *iti, kwsource))
						femodel->get<T>( idpiper)->addInGroup( idpiperadd);
				}
			}

			template<typename T, typename Tadd>
			void ParseAction::setElemDef<T, Tadd>::Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, const std::set<std::string>& kwsource, FEModel* femodel, const std::string& kw) {
				std::vector<Id> elemVendor = vb->get<Id>();  //get elem def (vector of nid)
				// get id of current object to manipulate
				Id idpiper;
				if (type==vectorVar::VarType::C)
                    searchId<T, std::string>( idpiper, curobj->get<std::string>(0), kw);
				else
					searchId<T, Id>( idpiper,curobj->get<Id>(0), kw);
				//determine type of element for number of unique nid
				int n=uniqueValue<Id>(elemVendor);
				femodel->get<T>( idpiper)->setType( T::getTypeFromN( n));
				std::vector<Id> elemdef; //nid piper for eleme def
				for (std::vector<Id>::const_iterator iti=elemVendor.begin(); iti!=elemVendor.end(); ++iti) {
					Id idpiperadd;
					if(searchId<Tadd>(idpiperadd, *iti, kwsource))
						elemdef.push_back( idpiperadd);
					else {
						// register new node id
						Id curid= *iti;
						elemdef.push_back( Tadd::getIdfromIdFormat( *kwsource.begin(), *iti));
					}
				}
				if (elemdef.size() == elemVendor.size())
					femodel->get<T>( idpiper)->set( elemdef);
			}

			template<typename T, typename Tadd>
			void ParseAction::addNode<T, Tadd>::Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, const std::set<std::string>& kwsource, FEModel* femodel, const std::string& kw) {
				std::vector<Id> addvendorid = vb->get<Id>();  //get current Idvendor to apply
				// get id of current object to manipulate
				Id idpiper;
				if (type==vectorVar::VarType::C)
                    searchId<T, std::string>( idpiper, curobj->get<std::string>(0), kw);
				else
					searchId<T, Id>( idpiper,curobj->get<Id>(0), kw);
				for (std::vector<Id>::const_iterator iti=addvendorid.begin(); iti!=addvendorid.end(); ++iti) {
					Id idpiperadd;
					if(searchId<Tadd>(idpiperadd, *iti, kwsource))
						femodel->get<T>( idpiper)->addNodeDef( idpiperadd);
				}
			}

			template<typename T, typename Tadd>
			void ParseAction::setOriginNode<T, Tadd>::Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, const std::set<std::string>& kwsource, FEModel* femodel, const std::string& kw) {
				// get id of current object to manipulate
				Id idpiper;
				if (type==vectorVar::VarType::C)
                    searchId<T, std::string>( idpiper, curobj->get<std::string>(0), kw);
				else
					searchId<T, Id>( idpiper,curobj->get<Id>(0), kw);
				Id idVendor = vb->get<Id>( 0);  //get id  that  defines origin
				// get idf for origin
				Id idpiperadd;
				if(searchId<Tadd>(idpiperadd, idVendor, kwsource))
					femodel->get<T>( idpiper)->setOrigin( idpiperadd);
			}

			template<typename T, typename Tadd>
			void ParseAction::setOriginCoord<T, Tadd>::Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, const std::set<std::string>& kwsource, FEModel* femodel, const std::string& kw) {
				// get id of current object to manipulate
				Id idpiper;
				if (type==vectorVar::VarType::C)
                    searchId<T, std::string>( idpiper, curobj->get<std::string>(0), kw);
				else
					searchId<T, Id>( idpiper,curobj->get<Id>(0), kw);
				std::vector<double> coord = vb->get<double>( );  //get coord  that  defines origin
				// create id for origin node to be created
				Id idorg=Tadd::getIdfromIdFormat( IdFormat("NotModelNode",femodel->getNodes().getMaxId()+1));
				//add node for origin
				Tadd* ndorg=new Tadd(idorg,coord[0],coord[1],coord[2]);
				femodel->set( ndorg);
				femodel->get<T>( idpiper)->setOrigin( idorg);
			}



		}
	}

}
