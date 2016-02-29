#ifndef PARSERFORMATRULE__H
#define PARSERFORMATRULE__H


#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "ParserHelper.h"
#include "ParserContext.h"

#include <map>
#include <set>
#include <string>

namespace piper {
	namespace hbm {
		namespace parser {



			class ParserFormatRule: public Term {
			public:
                ParserFormatRule() {}
				ParserFormatRule(const std::string& file, ParserContext& context);

			};


			class formatInformation: public Term {
			public:
				virtual bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
				void eval( ParserContext* p);
                Term* Clone() const {return new formatInformation(*this);}
			private:
				std::string m_format;
			};

			class comment: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
				void eval( ParserContext* p);
                Term* Clone() const {return new comment(*this);}
			private:
				std::vector<std::string> m_comment;	
			};

			class include: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
				void eval( ParserContext* p);
                Term* Clone() const {return new include(*this);}
			private:
				std::set<std::string> m_include;
			};

			class separator: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
				void eval( ParserContext* p);
                Term* Clone() const {return new separator(*this);}
			private:
				std::string m_sep;
			};

			class meshComponent: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                void eval( ParserContext* p){}
                Term* Clone() const {return new meshComponent(*this);}
			};



			class elementOrdering: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                void eval( ParserContext* p){}
                Term* Clone() const {return new elementOrdering(*this);}
			};

			class rule: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new rule(*this);}
				void eval( ParserContext* p);
			};

			class Condition: public Term {
			public:
                Term* Clone() const {return new Condition(*this);}
				bool getConditionValue(  ParserContext* p);
			private:
			};


			class body: public Term {
			public:
                Term* Clone() const {return new body(*this);}
			};

			class TermWithCondition: public Term {
			public:
				TermWithCondition();
				~TermWithCondition();
				virtual bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
			protected:
				Condition* condition;
				Term* body;
			};



			class notfind: public Condition {
			public:
				notfind();
				void eval( ParserContext* p);
                Term* Clone() const {return new notfind(*this);}
				virtual bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
			private:
				std::string m_val;
				std::string pos;
			};

			class find: public Condition {
			public:
				find();
				void eval( ParserContext* p);
                Term* Clone() const {return new find(*this);}
				virtual bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
			private:
				std::string m_val;
				std::string pos;
			};

			class equal: public Condition {
			public:
				void eval( ParserContext* p);
                Term* Clone() const {return new equal(*this);}
				virtual bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
			private:
				std::string m_val;
			};





			class doWhile: public TermWithCondition {
			public:
                Term* Clone() const {return new doWhile(*this);}
				void eval( ParserContext* p);
			};


			class doIf: public TermWithCondition {
			public:
                Term* Clone() const {return new doIf(*this);}
				void eval( ParserContext* p);
			};


			class forEach: public Term {
			public:
				forEach(): body(nullptr)  {}
				~forEach();
                Term* Clone() const {return new forEach(*this);}
				void eval( ParserContext* p);
				virtual bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
			protected:
				Term* body;
				std::string m_varfor;
				std::string m_variter;
			};

			class nextLine: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new nextLine(*this);}
				void eval( ParserContext* p);
			};


			class curLine: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new curLine(*this);}
				void eval( ParserContext* p);
			};

			class parse: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new parse(*this);}
				void eval( ParserContext* p);

            private:
				Type m_type;
				ParseParam param;
				std::string m_var;

				Type getTypefromStr( const std::string& typestr);

			};

            class parsedVar {
            public:
                parsedVar() : var(nullptr), varType(Type::UNDEF) {}
                ~parsedVar() {
                    if (var != nullptr)
                        delete var;
                }

                Type varType;
                VarBase* var;
            };
            
            class parseRule : public Term {
			public:
                bool parseXml(tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new parseRule(*this);}

                struct catchParam {
                    catchParam(std::string name, unsigned int startval, unsigned int lengthval)
                        : varname(name)
                        , start(startval)
                        , length(lengthval) {}
                    catchParam(std::string name, unsigned int startval)
                        : varname(name)
                        , start(startval)
                        , length(0) {}
                    std::string varname;
                    unsigned int start;
                    unsigned int length;

                };
            private:
                static Type getTypefromStr(const std::string& typestr);

                typedef std::unordered_map<std::string, ParseParam> paramParseCont;
                typedef std::unordered_map<std::string, VarBase*> varCont;
                typedef std::vector<catchParam> catchParamCont;

                varCont m_var;
                paramParseCont m_paramparse;
                catchParamCont m_catchparam;

                void generateCatchParam();

			};

            struct OrdercatchParamCont {
                inline bool operator () (const parseRule::catchParam &_left, const unsigned int &start) {
                    return _left.start < start;
                }
                inline bool operator () (const unsigned int &start, const parseRule::catchParam &_right) {
                    return start < _right.start;
                }
            };

            inline bool ComparatorContainer(const parseRule::catchParam& pair1, const parseRule::catchParam& pair2)
            {
                return pair1.start < pair2.start;
            }

			class variableAssign: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new variableAssign(*this);}
				void eval( ParserContext* p);
			};

			class variable: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new variable(*this);}
				void eval( ParserContext* p);
			private:
				std::string m_var;
			};


			class generateId: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new generateId(*this);}
				void eval( ParserContext* p);
			protected:
				std::string m_start;
				std::string m_end;
				std::string m_var;
			};
			
			class append: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new append(*this);}
				void eval( ParserContext* p);
			protected:
				std::string m_value;
				std::string m_varassign;
				std::string m_var;
			};

			class clearVar: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new clearVar(*this);}
				void eval( ParserContext* p);
			protected:
				std::vector<std::string> m_var;
			};

			class assign: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new assign(*this);}
				void eval( ParserContext* p);
			protected:
				std::string m_varassign;
				std::string m_var;
				std::string m_value;
			};


			class object: public Term {
			public:
				object() {}
				object( const std::string type):m_type(type) {}
                Term* Clone() const {return new object(*this);}
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
				void eval( ParserContext* p);
			protected:
				std::string m_type;
			};

			class objectModelFile: public object {
			public:
				objectModelFile(): object("Model") {}
                Term* Clone() const {return new objectModelFile(*this);}
			};

			class objectNode: public object {
			public:
				objectNode(): object("Node") {}
                Term* Clone() const {return new objectNode(*this);}
			};


			class objectElement3D: public object {
			public:
				objectElement3D(): object("Element3D") {}
                Term* Clone() const {return new objectElement3D(*this);}
			};


			class objectElement2D: public object {
			public:
				objectElement2D(): object("Element2D") {}
                Term* Clone() const {return new objectElement2D(*this);}
			};

			class objectElement1D: public object {
			public:
				objectElement1D(): object("Element1D") {}
                Term* Clone() const {return new objectElement1D(*this);}
			};

			class objectGroup: public object {
			public:
				virtual bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new objectGroup(*this);}
			};

			class objectFrame: public object {
			public:
				objectFrame(): object("Frame") {}
                Term* Clone() const {return new objectFrame(*this);}
			};

			class objectJoint: public object {
			public:
				objectJoint(): object("Joint") {}
                Term* Clone() const {return new objectJoint(*this);}
			};


			class objectParameter: public object {
			public:
				objectParameter(): object("Parameter") {}
                Term* Clone() const {return new objectParameter(*this);}
			};



			class Method: public Term {
			public:
				virtual bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
				virtual void eval( ParserContext* p);
			protected:
				std::vector<std::string> m_input;
				std::vector<methodContext::MethodInputType> m_inputType;
				std::string m_methodname;
			};

			class setFile: public Method {
			public:
                Term* Clone() const {return new setFile(*this);}
				void eval( ParserContext* p);
			};


			class setId: public Method {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                void eval(ParserContext* p);
                Term* Clone() const { return new setId(*this); }
			};


			class setCenter: public Method {
			public:
                Term* Clone() const {return new setCenter(*this);}
			};

			class setAxis: public Method {
			public:
                Term* Clone() const {return new setAxis(*this);}
			};

            class setName : public Method {
			public:
                Term* Clone() const {return new setName(*this);}
			};

            class setPart : public Method {
            public:
                Term* Clone() const { return new setPart(*this); }
            };
            
            class setType : public Method {
			public:
                Term* Clone() const {return new setType(*this);}
			};

			class setCoord: public Method {
			public:
                Term* Clone() const {return new setCoord(*this);}
			};


			class setElemDef: public Method {
			public:
                Term* Clone() const {return new setElemDef(*this);}
			};

            class addInGroup : public Method {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new addInGroup(*this);}
				void eval( ParserContext* p);
			};


			class sourceId: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new sourceId(*this);}
				void eval( ParserContext* p);
			private:
				std::set<std::string> m_source;
			};

            class setOrigin : public Method {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new setOrigin(*this);}
			};

            class setFirstAxis : public Method {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new setFirstAxis(*this);}
			};

            class setPlane : public Method {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new setPlane(*this);}
			};

			class setFirstDirection: public Method {
			public:
                Term* Clone() const {return new setFirstDirection(*this);}
			};


			class setSecondDirection: public Method {
			public:
                Term* Clone() const {return new setSecondDirection(*this);}
			};

			class addNode: public Method {
			public:
                Term* Clone() const {return new addNode(*this);}
			};

			class setFrame: public Method {
			public:
                Term* Clone() const {return new setFrame(*this);}
			};

			class setDof: public Method {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new setDof(*this);}
			private:
				std::vector<bool> dof;
			};

			class setValue: public Method {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
                Term* Clone() const {return new setValue(*this);}
			};



		}
	}
}

#endif
