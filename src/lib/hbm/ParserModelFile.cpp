#include "ParserModelFile.h"

#include "FEModel.h"


#include <stack>

#include <boost/filesystem.hpp>

using namespace std;
namespace piper {
	namespace hbm {
		namespace parser {

			ParserModelFile::ParserModelFile( string const& formatrulesFile, string const& modelrulesFile) {
				m_context.init();
				m_formatrules = ParserFormatRule( formatrulesFile, m_context);
				m_modeldescription = ParserModelDescription( modelrulesFile, m_context);
			}

			void ParserModelFile::doParsing( FEModel* femodel, string const& modelfile, bool whole) {
				m_context.femodel = femodel;
				m_context.setParsgingMode_Mesh();
				stack<string> incfile;
				vector<string> incfilecur;
				//this->parse( filename);
				incfilecur = this->parsefile( femodel, modelfile);
				for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
					incfile.push( *itv);
				while (incfile.size() > 0) {
					std::string curfile=incfile.top();
					incfile.pop();
					incfilecur = this->parsefile( femodel, curfile);
					for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
						incfile.push( *itv);
				}

				if (whole) {
					// second: parse other model features (groups, frames...)
					m_context.setParsgingMode_Association();
					stack<string> incfile;
					vector<string> incfilecur;
					//this->parse( filename);
					incfilecur = this->parsefile( femodel, modelfile);
					for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
						incfile.push( *itv);
					while (incfile.size() > 0) {
						std::string curfile=incfile.top();
						incfile.pop();
						incfilecur = this->parsefile( femodel, curfile);
						for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
							incfile.push( *itv);
					}
				}
				// clean empty, some format produces empty with parsing rule (more easier to manage)
				femodel->cleanEmptyGroups();
				// keep only parameter required by user in parsing rule file
				//cleanParameter( femodel);
				//
			}

			void ParserModelFile::fillMetadata( FEModel* femodel, Metadata& metadata) {
				metadata.setNameFormat( m_context.m_format.format);
				m_modeldescription.fillmetadata( femodel, metadata);
				//for (vector< Association*>::const_iterator it=m_context.association.begin(); it!=m_context.association.end(); ++it) {
				//		(*it)->fillMetadata( metadata, femodel);
				//}
			}

			void ParserModelFile::doUpdating( FEModel* femodel, const string& filename, const string& targetdirectory, vector<string> const& msg) {
				m_context.setUpdatingMode();
				namespace fs=boost::filesystem;
				// first: copy model file in target directory
				fs::path sourcefilePath(filename);
				string sourcefile = sourcefilePath.filename().string();

				fs::path targetfilePath(targetdirectory);
				if (!fs::exists( targetfilePath))
					fs::create_directory( targetfilePath);
				fs::path fulltargetfilePath = targetfilePath / sourcefile;

				//prevent to export in the same diretory of the original FE files
				if (sourcefilePath.parent_path() == fulltargetfilePath.parent_path())
					return;
				if(fs::exists(  fulltargetfilePath))
					remove( fulltargetfilePath);

				stack<string> incfile;
				vector<string> incfilecur;
				//
				incfilecur = this->updatefile( femodel, sourcefilePath.string(), fulltargetfilePath.string(), msg);
				for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
					incfile.push( *itv);
				while (incfile.size() > 0) {
					std::string curfile=incfile.top();
					incfile.pop();
					// copy current include file
					fs::path fullsourceincfilePath( curfile);
					fs::path fulltargetincfilePath = targetfilePath / fullsourceincfilePath.filename();

					if(fs::exists(  fulltargetincfilePath))
						remove( fulltargetincfilePath);
					incfilecur = this->updatefile( femodel, curfile, fulltargetincfilePath.string(), msg);
					for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
						incfile.push( *itv);
				}
			}


			vector<string> ParserModelFile::parsefile(  FEModel* femodel, const string filename) {
				m_context.contextReset();
				vector<string> incfiles;
				ifstream file;
				m_context.incfiles.clear();
				m_context.curfile = filename;
				m_context.femodel=femodel;
				boost::filesystem::path modelFilePath(m_context.curfile);
				file.open(modelFilePath.string(), ios::in);
				if(!file.is_open())	{
					stringstream str;
					str << "[FAILED] Parse model file: " << endl;
					str << "Can not open model file: " << modelFilePath.string() << endl;
					throw std::runtime_error(str.str().c_str());
					return m_context.incfiles;
				}
				//m_context.checkKwList();
				m_context.stream=&file;
				//m_context.defineKwList();

				while (m_context.getnextkeyword()) {
					//cout << modelFilePath.filename() <<  m_context.curkw <<endl;
					m_context.keywordrules[m_context.curkw]->eval( &m_context);
				}

				if (m_context.incfiles.size()>0) {
					vector<string> incfiles;
					for(vector<string>::const_iterator it=m_context.incfiles.begin(); it!=m_context.incfiles.end(); ++it) {
						boost::filesystem::path modelIncPath(*it);
						string tmp;
						if (!modelIncPath.has_parent_path())
							tmp = modelFilePath.parent_path().string() + "/" + *it;
						else tmp=*it;
						incfiles.push_back( tmp);
					}
					m_context.incfiles = incfiles;
				}
				file.close();
				return m_context.incfiles;
			}

			vector<string> ParserModelFile::updatefile( FEModel* femodel, const string& source, const string& target, vector<string> const& msg) {
				vector<string> incfiles;
				m_context.incfiles.clear();

				m_context.curfile = source;
				m_context.femodel=femodel;
				boost::filesystem::path modelFilePath(m_context.curfile);
				ifstream file(modelFilePath.string(), ios::in);
				if(!file.is_open())
				{
					cerr << "[FAILED] Update model file: " << endl;
					cerr << "Can not open model file: " << modelFilePath.string() << endl;
				}
				m_context.stream=&file;

				// open outputfile
				boost::filesystem::path targetFilePath(target);
				ofstream foutfile(targetFilePath.string(), ios::out | ios::trunc);
				m_context.outstream = &foutfile;
				//m_context.checkKwList();
				//m_context.defineKwList();

				// add msg
				if (msg.size() > 0) {
					for (vector<string>::const_iterator it=msg.begin(); it!=msg.end(); ++it)
						*(m_context.outstream) << m_context.m_format.commcar[0] << " " << *it << endl;
					// add local time
					time_t rawtime;
					struct tm * timeinfo;
					time (&rawtime);
					timeinfo = localtime (&rawtime);
					*(m_context.outstream) << m_context.m_format.commcar[0] << " " << asctime(timeinfo) << endl;
				}

				getline( *(m_context.stream), m_context.curline);
				while (m_context.copykeyword( )) {
					m_context.updatecontext.reset();
					m_context.updatecontext.inkw = true;
					m_context.keywordrules[m_context.curkw]->eval( &m_context);
					copyline( *(m_context.outstream), m_context.updatecontext.updatelinekw);
					m_context.updatecontext.reset();
					m_context.updatecontext.inkw = false;
				}

				if (m_context.incfiles.size()>0) {
					vector<string> incfiles;
					for(vector<string>::const_iterator it=m_context.incfiles.begin(); it!=m_context.incfiles.end(); ++it) {
						boost::filesystem::path modelIncPath(*it);
						string tmp;
						if (!modelIncPath.has_parent_path())
							tmp = modelFilePath.parent_path().string() + "/" + *it;
						else tmp=*it;
						incfiles.push_back( tmp);
					}
					m_context.incfiles = incfiles;
				}
				file.close();
				foutfile.close();
				return m_context.incfiles;
			}

			//void ParserModelFile::cleanParameter(  FEModel* femodel) {
			//	//
			//	std::map<std::string, VId> parameterRequired;
			//	for(ParserContext::parameterContextCont::const_iterator it=m_context.parametercontext.begin(); it!=m_context.parametercontext.end(); ++it) {
			//		string paramname = it->first;
			//		std::transform(paramname.begin(), paramname.end(), paramname.begin(), ::tolower);
			//		vector<IdFormat> vidf=it->second;
			//		VId vid;
			//		for (vector<IdFormat>::const_iterator itt=vidf.begin(); itt!=vidf.end(); ++itt) {
			//			if (FEModelParameter::isRegisteredIdFormat( *itt))
			//				vid.push_back( FEModelParameter::getIdfromIdFormat( *itt));
			//		}
			//		parameterRequired[paramname] = vid;
			//	}
			//	//
			//	VId paramid=femodel->getParameters().listId();
			//	VId idtodelete;
			//	for (VId::const_iterator it=paramid.begin(); it!=paramid.end(); ++it) {
			//		FEModelParameter* paramcur= femodel->get<FEModelParameter>( *it);
			//		Id curid=*it;
			//		set<string> paramnames = paramcur->getListParameterNames();
			//		for (set<string>::const_iterator itt=paramnames.begin(); itt!=paramnames.end(); ++itt) {
			//			string curname=*itt;
			//			// check if this param is required for this id
			//			if (parameterRequired.find( curname) == parameterRequired.end())
			//				paramcur->deleteParam( curname);
			//			else {
			//				if ((parameterRequired[curname].size() != 0) && 
			//					( std::find(parameterRequired[curname].begin(), parameterRequired[curname].end(), curid) ==  parameterRequired[curname].end())) {
			//						paramcur->deleteParam( curname);
			//				}
			//			}
			//		}
			//		if (paramcur->size() == 0)
			//			idtodelete.push_back( curid);
			//	}
			//	if (idtodelete.size() > 0) {
			//		for (VId::const_iterator it = idtodelete.begin(); it!=idtodelete.end(); ++it) {
			//			femodel->getParameters().delEntity( *it);
			//			FEModelParameter::unregisteredId( *it);
			//		}
			//	}
			//}


		}
	}
}
