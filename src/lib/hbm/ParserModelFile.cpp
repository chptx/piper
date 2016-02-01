#include "ParserModelFile.h"

#include "FEModel.h"
#include "Helper.h"


#include <stack>

#include <boost/filesystem.hpp>

using namespace std;
namespace piper {
	namespace hbm {
		namespace parser {

			ParserModelFile::ParserModelFile(string const& formatrulesFile) {
				m_formatrules = ParserFormatRule(formatrulesFile, m_context);
			}

			ParserModelFile::ParserModelFile(string const& formatrulesFile, string const& modelrulesFile) {
				m_formatrules = ParserFormatRule( formatrulesFile, m_context);
				m_modeldescription = ParserModelDescription( modelrulesFile, m_context);
			}

			void ParserModelFile::doParsing( FEModel* femodel, string const& modelfile, bool whole) {
                // first check that all required rules are defined
                m_context.checkKwList();
                m_context.femodel = femodel;
                m_context.setParsgingMode_EVAL();

				stack<string> incfile;
                this->parsefile(femodel, modelfile);
                for (vector<string>::const_iterator itv = m_context.getIncfiles().begin(); itv != m_context.getIncfiles().end(); ++itv)

                const ParserContext::keywordcont& listkw = m_context.getListKeywords();
                for (auto it = listkw.begin(); it != listkw.end(); ++it) {
                    m_context.keywordrulesCounter[*it] = 0;
                }

                    incfile.push(*itv);
                while (incfile.size() > 0) {
                    std::string curfile = incfile.top();
                    incfile.pop();
                    this->parsefile(femodel, curfile);
                    for (vector<string>::const_iterator itv = m_context.getIncfiles().begin(); itv != m_context.getIncfiles().end(); ++itv)
                        incfile.push(*itv);
                }

				if (whole) {
                    // second: parse other model features (groups, frames...)
                    m_context.setParsgingMode_EVALSECOND();
                    // apply second evaluation on keyword rules
                    const ParserContext::keywordcont& listkw = m_context.getListKeywords();
                    this->parsefile(femodel, modelfile);
                    for (vector<string>::const_iterator itv = m_context.getIncfiles().begin(); itv != m_context.getIncfiles().end(); ++itv)
                        incfile.push(*itv);
                    while (incfile.size() > 0) {
                        std::string curfile = incfile.top();
                        incfile.pop();
                        this->parsefile(femodel, curfile);
                        for (vector<string>::const_iterator itv = m_context.getIncfiles().begin(); itv != m_context.getIncfiles().end(); ++itv)
                            incfile.push(*itv);
                    }


					//stack<string> incfile;
					//vector<string> incfilecur;
					////this->parse( filename);
					//incfilecur = this->parsefile( femodel, modelfile);
					//for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
					//	incfile.push( *itv);
					//while (incfile.size() > 0) {
					//	std::string curfile=incfile.top();
					//	incfile.pop();
					//	incfilecur = this->parsefile( femodel, curfile);
					//	for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
					//		incfile.push( *itv);
					//}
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
				this->updatefile( femodel, sourcefilePath.string(), fulltargetfilePath.string(), msg);
                for (vector<string>::const_iterator itv = m_context.getIncfiles().begin(); itv != m_context.getIncfiles().end(); ++itv)
					incfile.push( *itv);
				while (incfile.size() > 0) {
					std::string curfile=incfile.top();
					incfile.pop();
					// copy current include file
					fs::path fullsourceincfilePath( curfile);
					fs::path fulltargetincfilePath = targetfilePath / fullsourceincfilePath.filename();

					if(fs::exists(  fulltargetincfilePath))
						remove( fulltargetincfilePath);
					 this->updatefile( femodel, curfile, fulltargetincfilePath.string(), msg);
                     for (vector<string>::const_iterator itv = m_context.getIncfiles().begin(); itv != m_context.getIncfiles().end(); ++itv)
						incfile.push( *itv);
				}
			}


			void ParserModelFile::parsefile(  FEModel* femodel, const string filename) {
                m_context.resetCounterLine();
                m_context.ClearIncfiles();
                m_context.setCurrentfile(filename);
                vector<string> incfiles;
                ifstream file;
                boost::filesystem::path modelFilePath(m_context.getCurrentfile());
				file.open(modelFilePath.string(), ios::in);
				if(!file.is_open())	{
					stringstream str;
                    str << "Parse model file: " << endl;
					str << "Can not open model file: " << modelFilePath.string() << endl;
					throw std::runtime_error(str.str().c_str());
				}
				//m_context.checkKwList();
				m_context.stream=&file;
				//m_context.defineKwList();


				while (m_context.getnextkeyword()) {
					//cout << modelFilePath.filename() <<  m_context.curkw <<endl;
                    m_context.keywordrules[m_context.getCurKw()]->eval(&m_context);
                    m_context.keywordrulesCounter[m_context.getParsedKw()]++;
				}

                if (m_context.getIncfiles().size()>0) {
					vector<string> incfiles;
                    for (vector<string>::iterator it = m_context.getIncfiles().begin(); it != m_context.getIncfiles().end(); ++it) {
						boost::filesystem::path modelIncPath(*it);
						string tmp;
                        if (!modelIncPath.has_parent_path()) {
                            tmp = modelFilePath.parent_path().string() + "/" + *it;
                            *it = tmp;
                        }
						else tmp=*it;
						incfiles.push_back( tmp);
					}
				}
				file.close();
			}

			void ParserModelFile::updatefile( FEModel* femodel, const string& source, const string& target, vector<string> const& msg) {
                vector<string> incfiles;
                m_context.ClearIncfiles();

                m_context.setCurrentfile(source);
                m_context.femodel = femodel;
                boost::filesystem::path modelFilePath(m_context.getCurrentfile());
                ifstream file(modelFilePath.string(), ios::in);
                if (!file.is_open())
                {
                    cerr << "[FAILED] Update model file: " << endl;
                    cerr << "Can not open model file: " << modelFilePath.string() << endl;
                }
                m_context.stream = &file;

                // open outputfile
                boost::filesystem::path targetFilePath(target);
                ofstream foutfile(targetFilePath.string(), ios::out | ios::trunc);
                m_context.outstream = &foutfile;
                //m_context.checkKwList();
                //m_context.defineKwList();

                // add msg
                if (msg.size() > 0) {
                    for (vector<string>::const_iterator it = msg.begin(); it != msg.end(); ++it)
                        *(m_context.outstream) << m_context.m_format.commcar[0] << " " << *it << endl;
                    // add local time
                    time_t rawtime;
                    struct tm * timeinfo;
                    time(&rawtime);
                    timeinfo = localtime(&rawtime);
                    *(m_context.outstream) << m_context.m_format.commcar[0] << " " << asctime(timeinfo);
                }

                getline(*(m_context.stream), m_context.curline);
                m_context.updatecontext.reset();
                while (m_context.copykeyword()) {
                    m_context.keywordrules[m_context.getCurKw()]->eval(&m_context);
                    copyline(*(m_context.outstream), m_context.updatecontext.updatelinekw);
                    m_context.updatecontext.reset();
                }

                if (m_context.getIncfiles().size()>0) {
                    vector<string> incfiles;
                    for (vector<string>::iterator it = m_context.getIncfiles().begin(); it != m_context.getIncfiles().end(); ++it) {
                        boost::filesystem::path modelIncPath(*it);
                        string tmp;
                        if (!modelIncPath.has_parent_path())
                            tmp = modelFilePath.parent_path().string() + "/" + *it;
                        else tmp = *it;
                        incfiles.push_back(tmp);
                        *it = tmp;
                    }
                }
                file.close();
                foutfile.close();
            }

		}
	}
}
