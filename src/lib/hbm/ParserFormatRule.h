/*******************************************************************************
* Copyright (C) 2017 CEESAR, FITT, INRIA, UCBL-Ifsttar                         *
* This file is part of the PIPER Framework.                                    *
* Version: 1.0.0                                                               *
*                                                                              *
* The PIPER Framework is free software: you can redistribute it and/or modify  *
* it under the terms of the GNU General Public License as published by the     *
* Free Software Foundation, either version 2 of the License, or (at your       *
* option) any later version.                                                   *
*                                                                              *
* The PIPER Framework is distributed in the hope that it will be useful, but   *
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY   *
* or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License     *
* for more details. You should have received a copy of the GNU General Public  *
* License along with the PIPER Framework.                                      *
* If not, see <http://www.gnu.org/licenses/>.                                  *
*                                                                              *
* Contributors include Erwan Jolivet (CEESAR); Aditya Chhabra, Sachiv          *
* Paruchuri, Dhruv Kaushik, Sukhraj Singh, Kshitij Mishra, Anoop Chawla        *
* (FITT); Thomas Lemaire (INRIA); Tomas Janak, Thomas Dupeux, Matthieu Mear    *
* (UCBL-Ifsttar)                                                               *
*                                                                              *
* This work has received funding from the European Union Seventh Framework     *
* Program ([FP7/2007-2013]) under grant agreement 605544 [PIPER project]).     *
*                                                                              *
*******************************************************************************/
#ifndef PARSERFORMATRULE__H
#define PARSERFORMATRULE__H

#include "ParserHelper.h"

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

namespace piper {
    namespace hbm {
        namespace parser {
            /// enum of piper component type
            enum MESHCOMP{
                UNDEFINED, include, componentNode, componentElement1D, componentElement2D, componentElement3D,
                componentGNode, componentGElement1D, componentGElement2D, componentGElement3D, componentGGroup,
                componentFrame, componentModelParameter
            };

            class ParserContext;
            /*!
            *  \brief struct to store format information shared by all rules
            *
            *  \param component: string that defines the type of component
            *  \param setkw:  set of keywords
            *
            */
            struct formatinfo {
                formatinfo() : format("undefined"), separator("none") {}
                std::string format;
                std::vector<int> commcar;
                std::set<std::string> inckw;
                std::string separator;
            };

            class ParserFormatRule;

            class HBM_EXPORT TermParserFormatRule : public Prototype<TermParserFormatRule> {
            public:
                TermParserFormatRule() {}
                virtual ~TermParserFormatRule();
                virtual void addTerm(TermParserFormatRule* t);
                virtual bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                virtual TermParserFormatRule* Clone() const = 0;
                virtual void eval(ParserContext* p);
                virtual void evalUpdate(ParserContext* p);
                //virtual void clear();
                std::vector<TermParserFormatRule*> children;
            protected:
                static Factory<TermParserFormatRule> facTermParserFormatRule;
            private:
                virtual void evalUpdateSpecial(ParserContext* p){};

            };


            class rule;
            class HBM_EXPORT ParserFormatRule : public TermParserFormatRule {
            public:
                enum ActionType { PARSE, UPDATE };
                enum OPTION{ EVAL, EVAL_NODES, EVALSECOND, UPDATE_FILES };

                ParserFormatRule() {};
                ParserFormatRule(const std::string& file);
                virtual ~ParserFormatRule();
                virtual TermParserFormatRule* Clone() const { return nullptr; }

                typedef std::string Kw;
                typedef std::set<Kw> keywordcont;

                /*!
                *  \brief add new set of keywords for a mesh component, a rule must be defined for this keywords
                *
                *  \param component: string that defines the type of component
                *  \param setkw:  set of keywords
                *
                */
                void addrequiredKeywords(std::string const& component, keywordcont const& setkw);


                void setKeywordrule(std::string const& Kw, rule * setrule);

                keywordcont const& getKeywordsComponents(MESHCOMP const& meshcomp) const;

                void setActionType(ActionType action);


                void setOption(OPTION option) { m_option = option; }

                keywordcont const getListKeywords() const;

                void applyrules(ParserContext* p) const;

                /// container of format information
                formatinfo m_format;

            private:
                typedef std::map<MESHCOMP, keywordcont> MeshCompCont;
                typedef std::map<Kw, rule*> KeywordParserCont;
                typedef std::map<Kw, MESHCOMP> Map_Comp_String;

                static Map_Comp_String m_mapFormatRule;
                static Map_Comp_String create_mapFormatRule();

                /// container of keyword registered for each piper component				
                MeshCompCont m_meshcomp;
                ///container of keyword parsing rule for each registered keyword
                KeywordParserCont keywordrules;
                // apply rule for parsing or updating 
                ActionType m_actionType;
                // option: identify which keywords will be parser or update
                OPTION m_option;


                // get MeshComp from string
                MESHCOMP getMeshCompfromString(const std::string& str);
                // chack that all rules are define for all required keywords
                void checkKwList() const;
                //register TermParserFormatRule
                void initFactory();
                //
                keywordcont const defineKwList() const;



            };


            class formatInformation : public TermParserFormatRule {
            public:
                virtual bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new formatInformation(*this); }
            };

            class comment : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new comment(*this); }
            };

            class includeFile : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new includeFile(*this); }
            };

            class separator : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new separator(*this); }
            };

            class meshComponent : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new meshComponent(*this); }
            };



            class elementOrdering : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                void eval(ParserContext* p){}
                TermParserFormatRule* Clone() const { return new elementOrdering(*this); }
            };

            class rule : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new rule(*this); }
                void eval(ParserContext* p);
                void evalUpdate(ParserContext* p);
            };

            class Condition : public TermParserFormatRule {
            public:
                TermParserFormatRule* Clone() const { return new Condition(*this); }
                bool getConditionValue(ParserContext* p);
            private:
            };


            class body : public TermParserFormatRule {
            public:
                TermParserFormatRule* Clone() const { return new body(*this); }
            };

            class TermWithCondition : public TermParserFormatRule {
            public:
                TermWithCondition();
                ~TermWithCondition();
                virtual bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);

            protected:
                Condition* condition;
                TermParserFormatRule* body;
            };



            class notfind : public Condition {
            public:
                notfind();
                void eval(ParserContext* p);
                TermParserFormatRule* Clone() const { return new notfind(*this); }
                virtual bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
            private:
                std::string m_val;
                std::string pos;
            };

            class find : public Condition {
            public:
                find();
                void eval(ParserContext* p);
                TermParserFormatRule* Clone() const { return new find(*this); }
                virtual bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
            private:
                std::string m_val;
                std::string pos;
            };

            class equal : public Condition {
            public:
                void eval(ParserContext* p);
                TermParserFormatRule* Clone() const { return new equal(*this); }
                virtual bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
            private:
                std::string m_val;
            };





            class doWhile : public TermWithCondition {
            public:
                TermParserFormatRule* Clone() const { return new doWhile(*this); }
                void eval(ParserContext* p);
                void evalUpdate(ParserContext* p);
            };


            class doIf : public TermWithCondition {
            public:
                TermParserFormatRule* Clone() const { return new doIf(*this); }
                void eval(ParserContext* p);
                void evalUpdate(ParserContext* p);
            };


            class forEach : public TermParserFormatRule {
            public:
                forEach() : body(nullptr)  {}
                ~forEach();
                TermParserFormatRule* Clone() const { return new forEach(*this); }
                void evalUpdate(ParserContext* p);
                void eval(ParserContext* p);
                virtual bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
            protected:
                TermParserFormatRule* body;
                std::string m_varfor;
                std::string m_variter;
            };

            class nextLine : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new nextLine(*this); }
                void eval(ParserContext* p);
                void evalUpdate(ParserContext* p);
            protected:
                void evalUpdateSpecial(ParserContext* p);
            };


            class curLine : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new curLine(*this); }
                void eval(ParserContext* p);
            };

            class parse : public TermParserFormatRule {
            public:
                TermParserFormatRule* Clone() const { return new parse(*this); }
            };

            //class parsedVar {
            //public:
            //    parsedVar() : var(nullptr), varType(Type::UNDEF) {}
            //    ~parsedVar() {
            //        if (var != nullptr)
            //            delete m_var;
            //    }

            //    Type varType;
            //    var* m_var;
            //};

            class parseRule : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new parseRule(*this); }
                void eval(ParserContext* p);
                void evalUpdate(ParserContext* p);
            protected:
                void evalUpdateSpecial(ParserContext* p);
            private:
                bool parsevar;
                static Type getTypefromStr(const std::string& typestr);
                //varCont m_var;
                paramParseCont m_paramparse;
                catchParamCont m_catchparam;
                void generateCatchParam();
            };

            struct OrdercatchParamCont {
                inline bool operator () (const catchParam &_left, const int &start) {
                    return _left.start < start;
                }
                inline bool operator () (const int &start, const catchParam &_right) {
                    return start < _right.start;
                }
            };

            inline bool ComparatorContainer(const catchParam& pair1, const catchParam& pair2)
            {
                return pair1.start < pair2.start;
            }

            class variableAssign : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new variableAssign(*this); }
                void eval(ParserContext* p);
            };

            class variable : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new variable(*this); }
                void eval(ParserContext* p);
            private:
                std::string m_var;
            };


            class generateId : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new generateId(*this); }
                void eval(ParserContext* p);
            protected:
                std::string m_start;
                std::string m_end;
                std::string m_var;
            };

            class append : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new append(*this); }
                void eval(ParserContext* p);
            protected:
                std::string m_value;
                std::string m_varassign;
                std::string m_var;
            };

            class clearVar : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new clearVar(*this); }
                void eval(ParserContext* p);
            protected:
                std::vector<std::string> m_var;
            };

            //class assign : public TermParserFormatRule {
            //public:
            //    bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
            //    TermParserFormatRule* Clone() const { return new assign(*this); }
            //    void eval(ParserContext* p);
            //protected:
            //    std::string m_varassign;
            //    std::string m_var;
            //    std::string m_value;
            //};


            class object : public TermParserFormatRule {
            public:
                object() {}
                object(const std::string type) :m_type(type) {}
                TermParserFormatRule* Clone() const { return new object(*this); }
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                void eval(ParserContext* p);
                void evalUpdate(ParserContext* p);
            protected:
                std::string m_type;
            };

            class objectModelFile : public object {
            public:
                objectModelFile() : object("Model") {}
                TermParserFormatRule* Clone() const { return new objectModelFile(*this); }
            };

            class objectNode : public object {
            public:
                objectNode() : object("Node") {}
                TermParserFormatRule* Clone() const { return new objectNode(*this); }
            };


            class objectElement3D : public object {
            public:
                objectElement3D() : object("Element3D") {}
                TermParserFormatRule* Clone() const { return new objectElement3D(*this); }
            };


            class objectElement2D : public object {
            public:
                objectElement2D() : object("Element2D") {}
                TermParserFormatRule* Clone() const { return new objectElement2D(*this); }
            };

            class objectElement1D : public object {
            public:
                objectElement1D() : object("Element1D") {}
                TermParserFormatRule* Clone() const { return new objectElement1D(*this); }
            };

            class objectGroup : public object {
            public:
                virtual bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new objectGroup(*this); }
            };

            class objectFrame : public object {
            public:
                objectFrame() : object("Frame") {}
                TermParserFormatRule* Clone() const { return new objectFrame(*this); }
            };

            class objectJoint : public object {
            public:
                objectJoint() : object("Joint") {}
                TermParserFormatRule* Clone() const { return new objectJoint(*this); }
            };


            class objectParameter : public object {
            public:
                objectParameter() : object("Parameter") {}
                TermParserFormatRule* Clone() const { return new objectParameter(*this); }
            };



            class Method : public TermParserFormatRule {
            public:
                virtual bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                virtual void eval(ParserContext* p);
                virtual void evalUpdate(ParserContext* p);
            protected:
                std::vector<std::string> m_input;
                std::vector<methodContext::MethodInputType> m_inputType;
                std::string m_methodname;

                void evalUpdateSpecial(ParserContext* p);
            };

            class setFile : public Method {
            public:
                TermParserFormatRule* Clone() const { return new setFile(*this); }
                void eval(ParserContext* p);
                void evalUpdate(ParserContext* p);
            protected:
                void evalUpdateSpecial(ParserContext* p);

            };


            class setId : public Method {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                void eval(ParserContext* p);
                TermParserFormatRule* Clone() const { return new setId(*this); }
            };


            class setCenter : public Method {
            public:
                TermParserFormatRule* Clone() const { return new setCenter(*this); }
            };

            class setAxis : public Method {
            public:
                TermParserFormatRule* Clone() const { return new setAxis(*this); }
            };

            class setName : public Method {
            public:
                TermParserFormatRule* Clone() const { return new setName(*this); }
            };

            class setPart : public Method {
            public:
                TermParserFormatRule* Clone() const { return new setPart(*this); }
            };

            class setType : public Method {
            public:
                TermParserFormatRule* Clone() const { return new setType(*this); }
            };

            class setCoord : public Method {
            public:
                TermParserFormatRule* Clone() const { return new setCoord(*this); }
            };


            class setElemDef : public Method {
            public:
                TermParserFormatRule* Clone() const { return new setElemDef(*this); }
            };

            class addInGroup : public Method {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new addInGroup(*this); }
                void eval(ParserContext* p);
            };


            class sourceId : public TermParserFormatRule {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new sourceId(*this); }
                void eval(ParserContext* p);
            private:
                std::set<std::string> m_source;
            };

            class setOrigin : public Method {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new setOrigin(*this); }
            };

            class setFirstAxis : public Method {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new setFirstAxis(*this); }
            };

            class setPlane : public Method {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new setPlane(*this); }
            };

            class setFirstDirection : public Method {
            public:
                TermParserFormatRule* Clone() const { return new setFirstDirection(*this); }
            };


            class setSecondDirection : public Method {
            public:
                TermParserFormatRule* Clone() const { return new setSecondDirection(*this); }
            };

            class addNode : public Method {
            public:
                TermParserFormatRule* Clone() const { return new addNode(*this); }
            };

            class setFrame : public Method {
            public:
                TermParserFormatRule* Clone() const { return new setFrame(*this); }
            };

            class setDof : public Method {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new setDof(*this); }
            private:
                std::vector<bool> dof;
            };

            class setValue : public Method {
            public:
                bool parseXml(tinyxml2::XMLElement* element, ParserFormatRule* p);
                TermParserFormatRule* Clone() const { return new setValue(*this); }
            };



        }
    }
}

#endif
