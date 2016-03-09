#include "ParserContext.h"

#include "ParserFormatRule.h"
#include "ParserModelDescription.h"
#include "Helper.h"

#include <fstream>
#include <iostream>

using namespace std;
namespace piper {
    namespace hbm {
        namespace parser {

            fileRessource::~fileRessource() {
                if (isOpen())
                    m_file.close();
            }

            bool fileRessource::isOpen() const {
                return m_file.is_open();
            }

            void fileRessource::close() {
                if (m_file.is_open()){
                    m_file.close();
                    m_filename.clear();
                }
                m_counter = 0;
            }

            std::string const& fileRessource::getFilename() {
                return m_filename;
            }

            unsigned int fileRessource::getCounterLine() const {
                return m_counter;
            }

            std::string const& fileRessourceParse::getCurLine() const {
                return m_line;
            }

            std::string& fileRessourceParse::getCurLine() {
                return m_line;
            }

            void fileRessourceParse::open(std::string const&  filename) {
                boost::filesystem::path modelFilePath(filename);
                m_file.open(modelFilePath.string(), ios::in);
                if (!m_file.is_open())	{
                    stringstream str;
                    str << "Parse model file: " << endl;
                    str << "Can not open model file: " << modelFilePath.string() << endl;
                    throw std::runtime_error(str.str().c_str());
                }
                m_filename = modelFilePath.string();
                m_file >> std::noskipws;
            }

            void fileRessourceParse::setSearchInfo(std::vector<int> const& commentcar) {
                m_commentcar = commentcar;
            }

            bool fileRessourceParse::getnextkeyword(ParserFormatRule::keywordcont const& listKw) {
                if (!isRequestedkeyword(listKw)) {
                    bool iscomment;
                    while (!safeGetlineAndKeywords(iscomment).eof()) {
                        if (!iscomment) {
                            if (isRequestedkeyword(listKw))
                                return true;
                        }
                    }
                }
                else return true;
                return false;
            }

            bool fileRessourceParse::isRequestedkeyword(ParserFormatRule::keywordcont const& listKw) const {
                ParserFormatRule::keywordcont::const_iterator itk;
                itk = listKw.find(m_kw);
                return (itk != listKw.end());
            }

            std::istream& fileRessourceParse::safeGetlineAndKeywordsNoSkip(bool& iscomment) {
                m_line.clear();
                m_kw.clear();
                // The characters in the stream are read one-by-one using a std::streambuf.
                // That is faster than reading them one-by-one using the std::istream.
                // Code that uses streambuf this way must be guarded by a sentry object.
                // The sentry object performs various tasks,
                // such as thread synchronization and updating the stream state.
                std::istream::sentry se(m_file, true);
                std::streambuf* sb = m_file.rdbuf();
                m_counter++;
                int c = sb->sbumpc();
                bool firstwordend = false;
                bool firstwordendok = false;
                iscomment = false;
                // first caractere is a comment
                if (std::find(m_commentcar.begin(), m_commentcar.end(), c) != m_commentcar.end()) {
                    iscomment = true;
                    firstwordend = true;
                    m_line += (char)c;
                }
                else {
                    if (!firstwordend) {
                        if (c == ' ' || c == '\t')
                            firstwordend = true;
                    }
                    switch (c) {
                    case '\n':
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    case '\r':
                        if (sb->sgetc() == '\n')
                            sb->sbumpc();
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    case EOF:
                        // Also handle the case when the last line has no line ending
                        if (m_line.empty())
                            m_file.setstate(std::ios::eofbit);
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    default:
                        if (firstwordend && !firstwordendok) {
                            m_kw = m_line;
                            firstwordendok = true;
                        }
                        if (!iscomment)
                            m_line += (char)c;
                    }
                }
                for (;;) {
                    int c = sb->sbumpc();
                    if (!firstwordend) {
                        if (c == ' ' || c == '\t')
                            firstwordend = true;
                    }
                    switch (c) {
                    case '\n':
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    case '\r':
                        if (sb->sgetc() == '\n')
                            sb->sbumpc();
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    case EOF:
                        // Also handle the case when the last line has no line ending
                        if (m_line.empty())
                            m_file.setstate(std::ios::eofbit);
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    default:
                        if (firstwordend && !firstwordendok) {
                            m_kw = m_line;
                            firstwordendok = true;
                        }
                        if (!iscomment)
                            m_line += (char)c;
                    }
                }
            }

            std::istream& fileRessourceParse::safeGetlineAndKeywords(bool& iscomment) {
                m_line.clear();
                m_kw.clear();
                // The characters in the stream are read one-by-one using a std::streambuf.
                // That is faster than reading them one-by-one using the std::istream.
                // Code that uses streambuf this way must be guarded by a sentry object.
                // The sentry object performs various tasks,
                // such as thread synchronization and updating the stream state.
                std::istream::sentry se(m_file, true);
                std::streambuf* sb = m_file.rdbuf();
                m_counter++;
                int c = sb->sbumpc();
                bool firstwordend = false;
                bool firstwordendok = false;
                iscomment = false;
                // first caractere is a comment
                if (std::find(m_commentcar.begin(), m_commentcar.end(), c) != m_commentcar.end()) {
                    iscomment = true;
                    firstwordend = true;
                }
                else {
                    if (!firstwordend) {
                        if (c == ' ' || c == '\t')
                            firstwordend = true;
                    }
                    switch (c) {
                    case '\n':
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    case '\r':
                        if (sb->sgetc() == '\n')
                            sb->sbumpc();
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    case EOF:
                        // Also handle the case when the last line has no line ending
                        if (m_line.empty())
                            m_file.setstate(std::ios::eofbit);
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    default:
                        if (firstwordend && !firstwordendok) {
                            m_kw = m_line;
                            firstwordendok = true;
                        }
                        if (!iscomment)
                            m_line += (char)c;
                    }
                }
                for (;;) {
                    int c = sb->sbumpc();
                    if (!firstwordend) {
                        if ((c == ' ' || c == '\t'))
                            firstwordend = true;
                    }
                    switch (c) {
                    case '\n':
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    case '\r':
                        if (sb->sgetc() == '\n')
                            sb->sbumpc();
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    case EOF:
                        // Also handle the case when the last line has no line ending
                        if (m_line.empty())
                            m_file.setstate(std::ios::eofbit);
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    default:
                        if (firstwordend && !firstwordendok) {
                            m_kw = m_line;
                            firstwordendok = true;
                        }
                        if (!iscomment)
                            m_line += (char)c;
                    }
                }
            }

            std::istream& fileRessourceParse::safeGetline() {
                m_line.clear();
                m_kw.clear();
                // The characters in the stream are read one-by-one using a std::streambuf.
                // That is faster than reading them one-by-one using the std::istream.
                // Code that uses streambuf this way must be guarded by a sentry object.
                // The sentry object performs various tasks,
                // such as thread synchronization and updating the stream state.
                std::istream::sentry se(m_file, true);
                std::streambuf* sb = m_file.rdbuf();
                m_counter++;
                int c = sb->sbumpc();
                bool firstwordend = false;
                bool firstwordendok = false;
                // first caractere is a comment
                if (std::find(m_commentcar.begin(), m_commentcar.end(), c) != m_commentcar.end()) {
                    m_line += (char)c; 
                    firstwordend = true;
                }
                else {
                    if (!firstwordend) {
                        if (c == ' ' || c == '\t')
                            firstwordend = true;
                    }
                    switch (c) {
                    case '\n':
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    case '\r':
                        if (sb->sgetc() == '\n')
                            sb->sbumpc();
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    case EOF:
                        // Also handle the case when the last line has no line ending
                        if (m_line.empty())
                            m_file.setstate(std::ios::eofbit);
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    default:
                        if (firstwordend && !firstwordendok) {
                            m_kw = m_line;
                            firstwordendok = true;
                        }
                        m_line += (char)c;
                    }
                }

                for (;;) {
                    int c = sb->sbumpc();
                    if (!firstwordend) {
                        if (c == ' ' || c == '\t')
                            firstwordend = true;
                    }
                    switch (c) {
                    case '\n':
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    case '\r':
                        if (sb->sgetc() == '\n')
                            sb->sbumpc();
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    case EOF:
                        // Also handle the case when the last line has no line ending
                        if (m_line.empty())
                            m_file.setstate(std::ios::eofbit);
                        if (!firstwordendok)
                            m_kw = m_line;
                        return m_file;
                    default:
                        if (firstwordend && !firstwordendok) {
                            m_kw = m_line;
                            firstwordendok = true;
                        }
                        m_line += (char)c;
                    }
                }
            }


            void fileRessourceUpdate::open(std::string const&  filename) {
                boost::filesystem::path modelFilePath(filename);
                m_file.open(modelFilePath.string(), ios::out | ios::trunc);
                if (!m_file.is_open())	{
                    stringstream str;
                    str << "Parse model file: " << endl;
                    str << "Can not open model file: " << modelFilePath.string() << endl;
                    throw std::runtime_error(str.str().c_str());
                }
                m_filename = modelFilePath.string();
                m_file >> std::noskipws;
            }


            void fileRessourceUpdate::write(std::string const& line) {
                m_file << line << std::endl;
            }

            ParserFormatRule::Kw const& fileRessourceParse::getCurrentLineKeyword() const {
                return m_kw;
            }

            bool fileRessourceParse::copykeyword(fileRessourceUpdate& target, ParserFormatRule::keywordcont const& listKw) {
                if (isRequestedkeyword(listKw))
                    return true;
                else
                    if (m_counter!=0)
                        target.write(m_line);
                bool iscomment = false;
                while (!safeGetline().eof()) {
                    if (!isRequestedkeyword(listKw))
                        target.write(m_line);
                    else
                        return true;
                }
                target.write(m_line);
                return false;
            }

            void fileRessourceParse::nextLine() {
                bool iscommentline = true;
                while (iscommentline) {
                    if (safeGetlineAndKeywords(iscommentline).eof())
                        return;
                }
                m_line.erase(m_line.find_last_not_of(" \r\t") + 1);
            }

            bool fileRessourceParse::nextLineNoSkipComment() {
                bool iscommentline = true;
                if (!safeGetlineAndKeywordsNoSkip(iscommentline).eof())
                    return iscommentline;
                else
                    return false;
            }


            ParserContext::ParserContext(std::string const& formatrulesFile, std::string const& modelrulesFile)
                : femodel(nullptr)
                , m_formatrules(formatrulesFile)
                , m_modeldescription(modelrulesFile) {}

            ParserContext::ParserContext(std::string const& formatrulesFile)
                : femodel(nullptr)
                , m_formatrules(formatrulesFile) {}

            //void ParserContext::initFormatrule(string const& formatrulesFile) {
            //    m_formatrules = ParserFormatRule(formatrulesFile);
            //}

            //void ParserContext::initModelDescription(std::string const& modelrulesFile) {
            //    m_modeldescription = ParserModelDescription(modelrulesFile);
            //}

            ParserContext::~ParserContext() {
            }

            void ParserContext::setFEModel(FEModel* femodelset) {
                femodel = femodelset;
            }

            void ParserContext::parsing() {
                m_formatrules.setActionType(ParserFormatRule::ActionType::PARSE);
            }


            void ParserContext::updating() {
                m_formatrules.setActionType(ParserFormatRule::ActionType::UPDATE);
            }

            void ParserContext::parseOnlyMeshComponent() {
                m_formatrules.setOption(ParserFormatRule::OPTION::EVAL);
            }

            void ParserContext::parseOnlyNonMeshComponent() {
                m_formatrules.setOption(ParserFormatRule::OPTION::EVALSECOND);
            }

            void ParserContext::freeRessources() {
                m_file.close();
                m_fileoutput.close();
            }

            fileRessourceParse& ParserContext::getFileRessourceParse() {
                return m_file;
            }

            fileRessourceUpdate& ParserContext::getFileRessourceUpdate() {
                return m_fileoutput;
            }

            ParserFormatRule const& ParserContext::getParserFormatRule() const {
                return m_formatrules;
            }

            ParserModelDescription const& ParserContext::getModelDescription() const {
                return m_modeldescription;
            }

            std::vector<std::string> const& ParserContext::getIncfiles() const {
                return incfiles;
            }

            void ParserContext::addIncFiles(std::string const& file) {
                boost::filesystem::path modelFilePath(getFileRessourceParse().getFilename());
                boost::filesystem::path modelIncPath(file);
                string tmp;
                if (!modelIncPath.has_parent_path())
                    tmp = modelFilePath.parent_path().string() + "/" + file;
                else
                    tmp = file;
                incfiles.push_back(tmp);
            }

            void ParserContext::incFileReset() {
                incfiles.clear();
            }


            void ParserContext::applyObjectMethod() {
                if (curobjtype == "ObjectGroup") {
                    if (methodcontext.method_name == "setId") {
                        // the group exist already
                        VId id;
                        if (apply_getId<GroupNode>(id, methodcontext, localvar, femodel, vsourceId))
                            curobjidpiper = id;
                        else if (apply_getId<GroupElements1D>(id, methodcontext, localvar, femodel, vsourceId))
                            curobjidpiper = id;
                        else if (apply_getId<GroupElements2D>(id, methodcontext, localvar, femodel, vsourceId))
                            curobjidpiper = id;
                        else if (apply_getId<GroupElements3D>(id, methodcontext, localvar, femodel, vsourceId))
                            curobjidpiper = id;
                        else if (apply_getId<GroupGroups>(id, methodcontext, localvar, femodel, vsourceId))
                            curobjidpiper = id;
                    }
                    else if (methodcontext.method_name == "setName") {
                        if (femodel->get<GroupNode>(curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setName<GroupNode>>(curobjidpiper, methodcontext, localvar, femodel);
                        else if (femodel->get<GroupElements1D>(curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setName<GroupElements1D>>(curobjidpiper, methodcontext, localvar, femodel);
                        else if (femodel->get<GroupElements2D>(curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setName<GroupElements2D>>(curobjidpiper, methodcontext, localvar, femodel);
                        else if (femodel->get<GroupElements3D>(curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setName<GroupElements3D>>(curobjidpiper, methodcontext, localvar, femodel);
                        else if (femodel->get<GroupGroups>(curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setName<GroupGroups>>(curobjidpiper, methodcontext, localvar, femodel);
                    }
                    else if (methodcontext.method_name == "setPart") {
                        if (femodel->get<GroupElements1D>(curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setPartFlag<GroupElements1D>>(curobjidpiper, methodcontext, localvar, femodel);
                        else if (femodel->get<GroupElements2D>(curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setPartFlag<GroupElements2D>>(curobjidpiper, methodcontext, localvar, femodel);
                        else if (femodel->get<GroupElements3D>(curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setPartFlag<GroupElements3D>>(curobjidpiper, methodcontext, localvar, femodel);
                    }
                }
                else if (curobjtype == "Parameter") {
                    if (methodcontext.method_name == "setId") {
                        curobjidpiper = apply_setId<FEModelParameter>(methodcontext, localvar, femodel, getParsedKw());
                    }
                    else if (methodcontext.method_name == "setValue") {
                        applyMethod< apply_setValue< FEModelParameter>>(curobjidpiper, methodcontext, localvar, femodel);
                    }
                }

                else if (curobjtype == "Node") {
                    if (methodcontext.method_name == "setId") {
                        curobjidpiper = apply_setId<Node>(methodcontext, localvar, femodel, getParsedKw());
                    }
                    else if (methodcontext.method_name == "setCoord") {
                        applyMethod< apply_setCoord< Node>>(curobjidpiper, methodcontext, localvar, femodel);
                    }
                }

                else if (curobjtype == "GroupNode") {
                    if (methodcontext.method_name == "setId") {
                        curobjidpiper = apply_setId<GroupNode>(methodcontext, localvar, femodel, getParsedKw());
                    }
                    else if (methodcontext.method_name == "setName") {
                        applyMethod< apply_setName<GroupNode>>(curobjidpiper, methodcontext, localvar, femodel);
                    }
                    else if (methodcontext.method_name == "addInGroup") {
                        ParserFormatRule::keywordcont kwsource = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentNode);
                        applyMethod< apply_addInGroup<GroupNode, Node>>(curobjidpiper, methodcontext, localvar, kwsource, femodel);
                    }
                }


                else if (curobjtype == "Element3D") {
                    if (methodcontext.method_name == "setId") {
                        curobjidpiper = apply_setId<Element3D>(methodcontext, localvar, femodel, getParsedKw());
                    }
                    else if (methodcontext.method_name == "setElemDef") {
                        ParserFormatRule::keywordcont kwsource = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentNode);
                        applyMethod< apply_setElemDef<Element3D>>(curobjidpiper, methodcontext, localvar, kwsource, femodel);
                    }

                }

                else if (curobjtype == "Element2D") {
                    if (methodcontext.method_name == "setId") {
                        curobjidpiper = apply_setId<Element2D>(methodcontext, localvar, femodel, getParsedKw());
                    }
                    else if (methodcontext.method_name == "setElemDef") {
                        ParserFormatRule::keywordcont kwsource = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentNode);
                        applyMethod< apply_setElemDef<Element2D>>(curobjidpiper, methodcontext, localvar, kwsource, femodel);
                    }
                }

                else if (curobjtype == "Element1D") {
                    if (methodcontext.method_name == "setId") {
                        curobjidpiper = apply_setId<Element1D>(methodcontext, localvar, femodel, getParsedKw());
                    }
                    else if (methodcontext.method_name == "setElemDef") {
                        ParserFormatRule::keywordcont kwsource = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentNode);
                        applyMethod< apply_setElemDef<Element1D>>(curobjidpiper, methodcontext, localvar, kwsource, femodel);
                    }
                }

                else if (curobjtype == "GroupElements1D") {
                    if (methodcontext.method_name == "setId") {
                        curobjidpiper = apply_setId<GroupElements1D>(methodcontext, localvar, femodel, getParsedKw());
                    }
                    else if (methodcontext.method_name == "setName") {
                        applyMethod< apply_setName<GroupElements1D>>(curobjidpiper, methodcontext, localvar, femodel);
                    }
                    else if (methodcontext.method_name == "addInGroup") {
                        ParserFormatRule::keywordcont kwsource;
                        if (vsourceId.size() == 0)
                            kwsource = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentElement1D);
                        else
                            kwsource = vsourceId;
                        applyMethod< apply_addInGroup<GroupElements1D, Element1D>>(curobjidpiper, methodcontext, localvar, kwsource, femodel);
                    }
                }

                else if (curobjtype == "GroupElements2D") {
                    if (methodcontext.method_name == "setId") {
                        curobjidpiper = apply_setId<GroupElements2D>(methodcontext, localvar, femodel, getParsedKw());
                    }
                    else if (methodcontext.method_name == "setName") {
                        applyMethod< apply_setName<GroupElements2D>>(curobjidpiper, methodcontext, localvar, femodel);
                    }
                    else if (methodcontext.method_name == "addInGroup") {
                        ParserFormatRule::keywordcont kwsource;
                        if (vsourceId.size() == 0)
                            kwsource = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentElement2D);
                        else
                            kwsource = vsourceId;
                        applyMethod< apply_addInGroup<GroupElements2D, Element2D>>(curobjidpiper, methodcontext, localvar, kwsource, femodel);
                    }
                }

                else if (curobjtype == "GroupElements3D") {
                    if (methodcontext.method_name == "setId") {
                        curobjidpiper = apply_setId<GroupElements3D>(methodcontext, localvar, femodel, getParsedKw());
                    }
                    else if (methodcontext.method_name == "setName") {
                        applyMethod< apply_setName<GroupElements3D>>(curobjidpiper, methodcontext, localvar, femodel);
                    }
                    else if (methodcontext.method_name == "addInGroup") {
                        ParserFormatRule::keywordcont kwsource;
                        if (vsourceId.size() == 0)
                            kwsource = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentElement3D);
                        else
                            kwsource = vsourceId;
                        applyMethod< apply_addInGroup<GroupElements3D, Element3D>>(curobjidpiper, methodcontext, localvar, kwsource, femodel);
                    }
                }

                else if (curobjtype == "GroupGroups") {
                    if (methodcontext.method_name == "setId") {
                        curobjidpiper = apply_setId<GroupGroups>(methodcontext, localvar, femodel, getParsedKw());
                    }
                    else if (methodcontext.method_name == "setName") {
                        applyMethod< apply_setName<GroupGroups>>(curobjidpiper, methodcontext, localvar, femodel);
                    }
                    else if (methodcontext.method_name == "addInGroup") {
                        ParserFormatRule::keywordcont kwsource;
                        if (vsourceId.size() == 0) {
                            kwsource = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentGElement1D);
                            ParserFormatRule::keywordcont kwsourcetmp = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentGElement2D);
                            kwsource.insert(kwsourcetmp.begin(), kwsourcetmp.end());
                            kwsourcetmp = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentGElement3D);
                            kwsource.insert(kwsourcetmp.begin(), kwsourcetmp.end());
                            kwsourcetmp = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentGNode);
                            kwsource.insert(kwsourcetmp.begin(), kwsourcetmp.end());
                        }
                        else
                            kwsource = vsourceId;
                        applyMethod< apply_addInGroup<GroupGroups, Group>>(curobjidpiper, methodcontext, localvar, kwsource, femodel);
                    }
                }

                else if (curobjtype == "Frame") {
                    if (methodcontext.method_name == "setId") {
                        curobjidpiper = apply_setId<Frame>(methodcontext, localvar, femodel, getParsedKw());
                    }
                    else if (methodcontext.method_name == "setName") {
                        applyMethod< apply_setName<Frame>>(curobjidpiper, methodcontext, localvar, femodel);
                    }
                    else if (methodcontext.method_name == "setOrigin") {
                        ParserFormatRule::keywordcont kwsource = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentNode);
                        applyMethod< apply_setOrigin<Frame>>(curobjidpiper, methodcontext, localvar, kwsource, femodel);
                    }
                    else if (methodcontext.method_name == "setFirstAxis") {
                        ParserFormatRule::keywordcont kwsource = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentNode);
                        applyMethod< apply_setFirstAxis<Frame>>(curobjidpiper, methodcontext, localvar, kwsource, femodel);
                    }
                    else if (methodcontext.method_name == "setPlane") {
                        ParserFormatRule::keywordcont kwsource = getParserFormatRule().getKeywordsComponents(MESHCOMP::componentNode);
                        applyMethod< apply_setPlane<Frame>>(curobjidpiper, methodcontext, localvar, kwsource, femodel);
                    }
                    else if (methodcontext.method_name == "setFirstDirection") {
                        applyMethod< apply_setFirstDirection<Frame>>(curobjidpiper, methodcontext, localvar, femodel);
                    }
                    else if (methodcontext.method_name == "setSecondDirection") {
                        applyMethod< apply_setSecondDirection<Frame>>(curobjidpiper, methodcontext, localvar, femodel);
                    }
                }

            }

            void ParserContext::applyUpdateObjectMethod() {
                if (curobjtype == "Parameter") {
                    if (methodcontext.method_name == "setId") {
                        VId id;
                        apply_getId<FEModelParameter>(id, methodcontext, localvar, femodel, getParsedKw());
                        curobjidpiper.clear();
                        curobjidpiper = id;

                        //curobjidpiper = apply_getId<FEModelParameter>(methodcontext, localvar, femodel, curkw);
                    }
                    else if (methodcontext.method_name == "setValue") {
                        if (curobjidpiper.size()>0) {
                            VId::const_iterator itvid = curobjidpiper.begin();
                            vector<string>::iterator itstr = updatecontext.updatelinekw.begin();
                            vector<bool>::const_iterator itbool;
                            //
                            vector<vector<VarBase*>> vloc = methodcontext.getInput(localvar);
                            vector<VarBase*> loc = vloc[0];
                            ParseParam pp = loc[0]->getParam();
                            string paramname = vloc[1].back()->get<std::string>(0);
                            std::transform(paramname.begin(), paramname.end(), paramname.begin(), ::tolower);
                            int count = 0;
                            for (itbool = updatecontext.isupdateline.begin(); itbool != updatecontext.isupdateline.end(); ++itbool) {
                                if (*itbool) {
                                    if (updatecontext.map_count_var[count].find(methodcontext.method_input[0]) !=
                                        updatecontext.map_count_var[count].end()) {
                                        set<string> listparam = femodel->get<FEModelParameter>(*itvid)->getListParameterNames();
                                        //if (listparam.find( paramname) != listparam.end()) {
                                        stringstream ss;
                                        vector<double> paramvalue = femodel->get<FEModelParameter>(*itvid)->get(paramname);
                                        //
                                        updateValueCoord(*itstr, ss, paramvalue, pp);
                                        *itstr = std::string(ss.str());
                                        //}
                                        //
                                        ++itvid;
                                        ++itstr;
                                        count++;
                                    }
                                    else {
                                        ++itstr;
                                        count++;
                                    }
                                }
                                else {
                                    ++itstr;
                                }
                            }
                        }
                        //copyline( *(outstream), updatecontext.updatelinekw);
                        //updatecontext.reset();
                    }
                }


                else if (curobjtype == "Node") {
                    if (methodcontext.method_name == "setId") {
                        VId id;
                        apply_getId<Node>(id, methodcontext, localvar, femodel, getParsedKw());
                        curobjidpiper.clear();
                        curobjidpiper = id;
                    }
                    else if (methodcontext.method_name == "setCoord") {

                        VId::const_iterator itvid = curobjidpiper.begin();
                        vector<string>::iterator itstr = updatecontext.updatelinekw.begin();
                        vector<bool>::const_iterator itbool;
                        //
                        vector<vector<VarBase*>> vloc = methodcontext.getInput(localvar);
                        vector<VarBase*> loc = vloc[0];
                        ParseParam pp = loc[0]->getParam();
                        //
                        for (itbool = updatecontext.isupdateline.begin(); itbool != updatecontext.isupdateline.end(); ++itbool) {
                            if (*itbool) {
                                stringstream ss;
                                Coord coord = femodel->getNode(*itvid).get();
                                vector<double> newcoord;
                                newcoord.push_back(coord[0]);
                                newcoord.push_back(coord[1]);
                                newcoord.push_back(coord[2]);
                                //
                                updateValueCoord(*itstr, ss, newcoord, pp);
                                *itstr = std::string(ss.str());
                                //
                                ++itvid;
                                ++itstr;
                            }
                            else {
                                ++itstr;
                            }
                        }
                        //copyline( *(outstream), updatecontext.updatelinekw);
                        //updatecontext.reset();
                    }
                }
            }


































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













            void ParserContext::contextReset() {
                updateline.clear();
                localvar.clear();
                strconditiontest.clear();
                vsourceId.clear();
                updatecontext.reset();
                resultcondition = false;
            }




        }//parser
    }//hbm
}//piper
