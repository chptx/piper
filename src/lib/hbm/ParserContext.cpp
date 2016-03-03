#include "ParserContext.h"

#include "ParserFormatRule.h"
#include "ParserModelDescription.h"
#include "Helper.h"


using namespace std;
namespace piper {
    namespace hbm {
        namespace parser {

            //            void fileReader::init(ifstream &file, std::vector<std::string> const& comments) {
            //                stream = &file;
            //                long long BUF_SIZE = 1024 /*40000*/;
            //                this->stream->seekg(0, ios::end);
            //                std::ifstream::pos_type p = this->stream->tellg();
            //#ifdef WIN32
            //                fileSize = *(__int64*)(((char*)&p) + 8);
            //#else
            //                fileSize = p;
            //#endif
            //                this->stream->seekg(0, ios::beg);
            //                BUF_SIZE = std::min(BUF_SIZE, fileSize);
            //                buf = new char[BUF_SIZE];
            //                bufLength = BUF_SIZE;
            //                this->stream->read(buf, bufLength);
            //                std::cout << std::string(buf, bufLength) << "+" << std::endl;
            //
            //                strEnd = -1;
            //                strStart;
            //                bufPosInFile = 0;
            //                comment = comments;
            //                test_eof = false;
            //            }
            //
            //            void fileReader::lineHandler(char*buf, int l, __int64 pos){
            //                if (buf == 0) return;
            //                this->m_str = std::string(buf, l-1);
            //            }
            //
            //            void fileReader::bufferScroll() {
            //                if (strStart == -1) {
            //                    lineHandler(buf + strStart + 1, bufLength, bufPosInFile + strStart + 1);
            //                    bufPosInFile += bufLength;
            //                    bufLength = std::min((long long)bufLength, fileSize - bufPosInFile);
            //                    delete[]buf;
            //                    buf = new char[bufLength];
            //                    this->stream->read(buf, bufLength);
            //                }
            //                else {
            //                    int movedLength = bufLength - strStart - 1;
            //                    memmove(buf, buf + strStart + 1, movedLength);
            //                    bufPosInFile += strStart + 1;
            //                    int readSize = std::min((long long)(bufLength - movedLength), fileSize - bufPosInFile - (long long)movedLength);
            //
            //                    if (readSize != 0) {//can fill the buffer with remaining caracter in file
            //                        this->stream->read(buf + movedLength, readSize);
            //                        std::string strr = std::string(buf + movedLength, readSize);
            //                        std::cout << strr.size() << std::endl;
            //
            //                        std::cout << std::string(buf + movedLength, readSize) << "+" << std::endl;
            //
            //                        if (movedLength + readSize < bufLength) {
            //                            char *tmpbuf = new char[movedLength + readSize];
            //                            memmove(tmpbuf, buf, movedLength + readSize);
            //                            delete[]buf;
            //                            buf = tmpbuf;
            //                            bufLength = movedLength + readSize;
            //
            //                        }
            //                    }
            //                    strEnd = -1;
            //
            //                }
            //            }
            //
            //            std::string& fileReader::readLine() {
            //                if (bufLength > 0) {
            //                    int i = strEnd + 1;
            //                    strStart = strEnd;
            //                    strEnd = -1;
            //                    for (; i < bufLength && i + bufPosInFile < fileSize; i++) {
            //                        if (buf[i] == '\n') {
            //                            strEnd = i;
            //                            break;
            //                        }
            //                    }
            //
            //                    if (strEnd == -1) { // need to scroll buffer to have a whole line
            //                        bufferScroll();
            //                        int i = strEnd + 1;
            //                        strStart = strEnd;
            //                        strEnd = -1;
            //                        for (; i < bufLength && i + bufPosInFile < fileSize; i++) {
            //                            if (buf[i] == '\n') {
            //                                strEnd = i;
            //                                break;
            //                            }
            //                        }
            //                    }
            //                }
            //                if (bufLength > 0) {
            //                    lineHandler(buf + strStart + 1, strEnd - strStart, bufPosInFile + strStart + 1);
            //                }
            //                else {
            //                    lineHandler(0, 0, 0);
            //                    test_eof = true;
            //                }
            //
            //
            //                if (m_str == "*END")
            //                    int a = 1;
            //                return m_str;
            //            }

            void methodContext::clear() {
                method_name.clear();
                method_input.clear();
                input_type.clear();
            }

            vector<vector<VarBase*>> methodContext::getInput(vectorVar& var) const{
                vector<vector<VarBase*>> vloc;
                for (size_t n = 0; n < input_type.size(); n++) {
                    vector<VarBase*> loc;
                    if (input_type[n] != MethodInputType::Parsed) {
                        Var<string>* curvar = new Var<string>(Type::C);
                        curvar->setValue(method_input[n]);
                        var.setVar(method_input[n], curvar);
                    }
                    loc = var.getVar(method_input[n]);
                    vloc.push_back(loc);
                }
                return vloc;
            }


            ParserContext::ParserContext() : stream(nullptr), outstream(nullptr), femodel(nullptr), m_countline(0) {
                initFactory();
            }
            ParserContext::~ParserContext() {
                facTerm.clear();
            }


            ParserContext::Map_Comp_String ParserContext::create_mapCompstr() {
                ParserContext::Map_Comp_String m;
                m["componentNode"] = MESHCOMP::componentNode;
                m["componentElement1D"] = MESHCOMP::componentElement1D;
                m["componentElement2D"] = MESHCOMP::componentElement2D;
                m["componentElement3D"] = MESHCOMP::componentElement3D;
                m["componentGNode"] = MESHCOMP::componentGNode;
                m["componentGElement1D"] = MESHCOMP::componentGElement1D;
                m["componentGElement2D"] = MESHCOMP::componentGElement2D;
                m["componentGElement3D"] = MESHCOMP::componentGElement3D;
                m["componentGGroup"] = MESHCOMP::componentGGroup;
                m["componentFrame"] = MESHCOMP::componentFrame;
                m["componentJoint"] = MESHCOMP::componentJoint;
                m["componentModelParameter"] = MESHCOMP::componentModelParameter;
                return m;
            }

            ParserContext::Map_Comp_String ParserContext::m_mapCompstr = ParserContext::create_mapCompstr();

            void ParserContext::initFactory() {
                resultcondition = false;

                Factory<Term>::Register("formatInformation", new formatInformation);
                Factory<Term>::Register("comment", new comment);
                Factory<Term>::Register("include", new include);
                Factory<Term>::Register("separator", new separator);
                Factory<Term>::Register("meshComponent", new meshComponent);
                Factory<Term>::Register("elementOrdering", new elementOrdering);
                Factory<Term>::Register("rule", new rule);

                // cond
                Factory<Term>::Register("doIf", new doIf);
                Factory<Term>::Register("doWhile", new doWhile);
                Factory<Term>::Register("condition", new Condition);
                Factory<Term>::Register("notfind", new notfind);
                Factory<Term>::Register("find", new find);
                Factory<Term>::Register("equal", new equal);
                Factory<Term>::Register("body", new body);
                Factory<Term>::Register("forEach", new forEach);

                //parse action
                Factory<Term>::Register("nextLine", new nextLine);
                Factory<Term>::Register("parseRule", new parseRule);
                Factory<Term>::Register("curLine", new curLine);
                Factory<Term>::Register("parse", new parse);
                Factory<Term>::Register("variableAssign", new variableAssign);
                Factory<Term>::Register("variable", new variable);

                //utility
                Factory<Term>::Register("generateId", new generateId);
                Factory<Term>::Register("append", new append);
                Factory<Term>::Register("assign", new assign);
                Factory<Term>::Register("clearVar", new clearVar);


                //object 
                Factory<Term>::Register("objectModelFile", new objectModelFile);
                Factory<Term>::Register("objectNode", new objectNode);
                Factory<Term>::Register("objectElement3D", new objectElement3D);
                Factory<Term>::Register("objectElement2D", new objectElement2D);
                Factory<Term>::Register("objectElement1D", new objectElement1D);
                Factory<Term>::Register("objectGroup", new objectGroup);
                Factory<Term>::Register("objectFrame", new objectFrame);
                Factory<Term>::Register("objectJoint", new objectJoint);
                Factory<Term>::Register("objectParameter", new objectParameter);


                // object method
                Factory<Term>::Register("setFile", new setFile);
                Factory<Term>::Register("setId", new setId);
                Factory<Term>::Register("setType", new setType);
                Factory<Term>::Register("setName", new setName);
                Factory<Term>::Register("setPart", new setPart);
                Factory<Term>::Register("setCoord", new setCoord);
                Factory<Term>::Register("setElemDef", new setElemDef);
                Factory<Term>::Register("addInGroup", new addInGroup);
                Factory<Term>::Register("sourceId", new sourceId);
                Factory<Term>::Register("setOrigin", new setOrigin);
                Factory<Term>::Register("setFirstAxis", new setFirstAxis);
                Factory<Term>::Register("setPlane", new setPlane);
                Factory<Term>::Register("setFirstDirection", new setFirstDirection);
                Factory<Term>::Register("setSecondDirection", new setSecondDirection);
                Factory<Term>::Register("setCenter", new setCenter);
                Factory<Term>::Register("setAxis", new setAxis);
                Factory<Term>::Register("setFrame", new setFrame);
                Factory<Term>::Register("setDof", new setDof);
                Factory<Term>::Register("setValue", new setValue);

                // description
                Factory<TermDescription>::Register("genericmetadata", new AssociationGenericMetadata);
                Factory<TermDescription>::Register("entity", new AssociationEntity);
                Factory<TermDescription>::Register("landmarks", new AssociationLandmarks);
                Factory<TermDescription>::Register("joint", new AssociationJoint);
                Factory<TermDescription>::Register("controlpoint", new AssociationControlPoint);
                Factory<TermDescription>::Register("hbm_parameter", new Associationparameter);
                Factory<TermDescription>::Register("contact", new AssociationContact);

            }



            void ParserContext::nextlineSkip() {
                if (isParsing())
                    getline_skipcomments(*stream, curline, m_format.commcar, m_countline);
                else if (isUpdating()) {

                    while (safeGetline(*stream, curline)) {
                        if (isComment(curline, m_format.commcar)){
                            curline.erase(curline.find_last_not_of(" \r\t") + 1);
                            updatecontext.updatelinekw.push_back(curline);
                            updatecontext.isupdateline.push_back(false);
                        }
                        else  {
                            return;
                        }

                    }
                }

            }

            //void ParserContext::nextlineSkip() {
            //	getline_skipcomments(*stream, curline, m_format.commcar, countline);
            //}


            void ParserContext::checkKwList() {
                // check if al required rules a re described
                m_keywordlist.clear();
                m_keywordlist.insert(m_format.inckw.begin(), m_format.inckw.end());

                m_keywordlist.insert(meshcomp[MESHCOMP::componentNode].begin(), meshcomp[MESHCOMP::componentNode].end());
                m_keywordlist.insert(meshcomp[MESHCOMP::componentElement1D].begin(), meshcomp[MESHCOMP::componentElement1D].end());
                m_keywordlist.insert(meshcomp[MESHCOMP::componentElement2D].begin(), meshcomp[MESHCOMP::componentElement2D].end());
                m_keywordlist.insert(meshcomp[MESHCOMP::componentElement3D].begin(), meshcomp[MESHCOMP::componentElement3D].end());

                m_keywordlist.insert(meshcomp[MESHCOMP::componentGNode].begin(), meshcomp[MESHCOMP::componentGNode].end());
                m_keywordlist.insert(meshcomp[MESHCOMP::componentGElement1D].begin(), meshcomp[MESHCOMP::componentGElement1D].end());
                m_keywordlist.insert(meshcomp[MESHCOMP::componentGElement2D].begin(), meshcomp[MESHCOMP::componentGElement2D].end());
                m_keywordlist.insert(meshcomp[MESHCOMP::componentGElement3D].begin(), meshcomp[MESHCOMP::componentGElement3D].end());
                m_keywordlist.insert(meshcomp[MESHCOMP::componentGGroup].begin(), meshcomp[MESHCOMP::componentGGroup].end());
                m_keywordlist.insert(meshcomp[MESHCOMP::componentFrame].begin(), meshcomp[MESHCOMP::componentFrame].end());
                m_keywordlist.insert(meshcomp[MESHCOMP::componentJoint].begin(), meshcomp[MESHCOMP::componentJoint].end());
                m_keywordlist.insert(meshcomp[MESHCOMP::componentModelParameter].begin(), meshcomp[MESHCOMP::componentModelParameter].end());
                //
                //check if rules exist for all keywords to parse
                for (set<string>::const_iterator it = m_keywordlist.begin(); it != m_keywordlist.end(); ++it) {
                    if (keywordrules.find(*it) == keywordrules.end()) {
                        stringstream str;
                        str << "[FAILED] Definition of parsing rules: " << endl;
                        str << "Missing rules for Keyword: " << *it << endl;
                        m_keywordlist.clear();
                        throw std::runtime_error(str.str().c_str());
                        return;
                    }
                }
                m_keywordlist.clear();
            }

            void ParserContext::defineKwList() {
                // get keyword to parser regarding option
                m_keywordlist.clear();
                if (m_option == OPTION::EVAL) {
                    m_keywordlist.insert(m_format.inckw.begin(), m_format.inckw.end());
                    m_keywordlist.insert(meshcomp[MESHCOMP::componentNode].begin(), meshcomp[MESHCOMP::componentNode].end());
                    m_keywordlist.insert(meshcomp[MESHCOMP::componentElement1D].begin(), meshcomp[MESHCOMP::componentElement1D].end());
                    m_keywordlist.insert(meshcomp[MESHCOMP::componentElement2D].begin(), meshcomp[MESHCOMP::componentElement2D].end());
                    m_keywordlist.insert(meshcomp[MESHCOMP::componentElement3D].begin(), meshcomp[MESHCOMP::componentElement3D].end());
                    //m_keywordlist.insert(meshcomp[MESHCOMP::componentGNode].begin(), meshcomp[MESHCOMP::componentGNode].end());
                    //m_keywordlist.insert(meshcomp[MESHCOMP::componentGElement1D].begin(), meshcomp[MESHCOMP::componentGElement1D].end());
                    //m_keywordlist.insert(meshcomp[MESHCOMP::componentGElement2D].begin(), meshcomp[MESHCOMP::componentGElement2D].end());
                    //m_keywordlist.insert(meshcomp[MESHCOMP::componentGElement3D].begin(), meshcomp[MESHCOMP::componentGElement3D].end());
                    //m_keywordlist.insert(meshcomp[MESHCOMP::componentGGroup].begin(), meshcomp[MESHCOMP::componentGGroup].end());
                    //m_keywordlist.insert(meshcomp[MESHCOMP::componentFrame].begin(), meshcomp[MESHCOMP::componentFrame].end());
                    //m_keywordlist.insert(meshcomp[MESHCOMP::componentJoint].begin(), meshcomp[MESHCOMP::componentJoint].end());
                    m_keywordlist.insert(meshcomp[MESHCOMP::componentModelParameter].begin(), meshcomp[MESHCOMP::componentModelParameter].end());
                }
                if (m_option == OPTION::UPDATE_FILES) {
                    m_keywordlist.insert(m_format.inckw.begin(), m_format.inckw.end());
                    m_keywordlist.insert(meshcomp[MESHCOMP::componentNode].begin(), meshcomp[MESHCOMP::componentNode].end());
                    m_keywordlist.insert(meshcomp[MESHCOMP::componentModelParameter].begin(), meshcomp[MESHCOMP::componentModelParameter].end());
                }
                else if (m_option == OPTION::EVALSECOND) { // TODO: here emulate file with metadata in Vendorformat
                    m_keywordlist.insert(m_format.inckw.begin(), m_format.inckw.end());
                    m_keywordlist.insert(meshcomp[MESHCOMP::componentGNode].begin(), meshcomp[MESHCOMP::componentGNode].end());
                    m_keywordlist.insert(meshcomp[MESHCOMP::componentGElement1D].begin(), meshcomp[MESHCOMP::componentGElement1D].end());
                    m_keywordlist.insert(meshcomp[MESHCOMP::componentGElement2D].begin(), meshcomp[MESHCOMP::componentGElement2D].end());
                    m_keywordlist.insert(meshcomp[MESHCOMP::componentGElement3D].begin(), meshcomp[MESHCOMP::componentGElement3D].end());
                    m_keywordlist.insert(meshcomp[MESHCOMP::componentGGroup].begin(), meshcomp[MESHCOMP::componentGGroup].end());
                    m_keywordlist.insert(meshcomp[MESHCOMP::componentFrame].begin(), meshcomp[MESHCOMP::componentFrame].end());
                    // remove kw already parse in mesh_only
                    keywordcont tmp;
                    set_difference(m_keywordlist.begin(), m_keywordlist.end(),
                        meshcomp[MESHCOMP::componentNode].begin(), meshcomp[MESHCOMP::componentNode].end(), inserter(tmp, tmp.begin()));
                    m_keywordlist.clear();
                    m_keywordlist = tmp;
                    tmp.clear();
                    set_difference(m_keywordlist.begin(), m_keywordlist.end(),
                        meshcomp[MESHCOMP::componentElement1D].begin(), meshcomp[MESHCOMP::componentElement1D].end(), inserter(tmp, tmp.begin()));
                    m_keywordlist.clear();
                    m_keywordlist = tmp;
                    tmp.clear();
                    set_difference(m_keywordlist.begin(), m_keywordlist.end(),
                        meshcomp[MESHCOMP::componentElement2D].begin(), meshcomp[MESHCOMP::componentElement2D].end(), inserter(tmp, tmp.begin()));
                    m_keywordlist.clear();
                    m_keywordlist = tmp;
                    tmp.clear();
                    set_difference(m_keywordlist.begin(), m_keywordlist.end(),
                        meshcomp[MESHCOMP::componentElement3D].begin(), meshcomp[MESHCOMP::componentElement3D].end(), inserter(tmp, tmp.begin()));
                    m_keywordlist.clear();
                    m_keywordlist = tmp;
                    tmp.clear();
                }
            }

            void ParserContext::contextReset() {
                updateline.clear();
                localvar.clear();
                strconditiontest.clear();
                vsourceId.clear();
                updatecontext.reset();
            }

            void ParserContext::ClearIncfiles() {
                this->incfiles.clear();
            }

            bool ParserContext::copykeyword() {
                while (!stream->eof()) {
                    if (!isRequestedkeyword(curline)) {
                        *outstream << curline << endl;
                        safeGetline(*stream, curline);
                    }
                    else
                        return true;
                }
                *outstream << curline << endl;
                return false;
            }

            MESHCOMP ParserContext::getMeshCompfromString(const string& str) {
                return m_mapCompstr[str];
            }

            ParserContext::keywordcont ParserContext::getKeywords(MESHCOMP meshcomponent) const {
                keywordcont kwsource = meshcomp.at(meshcomponent);
                return kwsource;
            }

            void ParserContext::setKeywords(std::string const& str, ParserContext::keywordcont const setkw) {
                meshcomp[getMeshCompfromString(str)] = setkw;
            }

        }
    }
}
