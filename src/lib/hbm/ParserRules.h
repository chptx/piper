#ifndef PARSERRULES__H
#define PARSERRULES__H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "IMeshComponent.h"
#include "Landmark.h"


#include <map>
#include <vector>
#include <string>
#include <set>
#include <sstream>

#include <tinyxml/tinyxml2.h>

namespace piper {
	namespace hbm {
		//forward declaration
		class FEModel;
		class Metadata;
		namespace parser {
			class Object {
				
			public:
				typedef std::map<std::string,std::set<std::string>> MethodInputCont;


				Object() {}
				std::string m_object;
				MethodInputCont m_method_input;
				std::vector<std::string> m_method_order;		

			};

			template <typename T>
			class Var;

			template<typename T>
			std::istream& operator>> (std::istream& is, Var<T>& obj);

			template<typename T>
			std::ostream& operator<< (std::ostream& is, const Var<T>& obj);


			class VarBase
			{
			public:
				virtual ~VarBase() {}
				template<class T> const T& get(const int& n) const;
				template<class T> const std::vector<T>& get( ) const;
				template<class T, class U> void setValue( const U& rhs); 
				virtual VarBase* clone() const=0;
			};



			template<typename T>
			class Var: public VarBase {
			public:
				Var() {};

				virtual VarBase* clone() const {return(new Var<T>(*this));};

				const T& get( const int& n) const {return m_var[n];}
				const std::vector<T>& get() const {return m_var;}
				void setValue(const T& var) {m_var.push_back(var);} 
				size_t size() const {return m_var.size();}


				template <typename TT>
				friend std::istream& operator>> (std::istream& is, Var<TT>* obj);
				template <typename TT>
				friend std::ostream& operator<< (std::ostream& is, const Var<TT>* obj);

			private:
				std::vector<T> m_var;
			};

			template<class T> const T& VarBase::get( const int& n) const
			{ return dynamic_cast<const Var<T>&>(*this).get(n); }
			template<class T> const std::vector<T>& VarBase::get( ) const
			{ return dynamic_cast<const Var<T>&>(*this).get( ); }
			template<class T, class U> void VarBase::setValue( const U& rhs)
			{ return dynamic_cast<Var<T>&>(*this).setValue( rhs); }

			class vectorVar {

			public:
				enum VarType {UNDEFINED, UIpos, UI, F, C};
				typedef std::map<std::string, std::vector<VarBase*>> varCont;
				typedef std::map<std::string, VarType> varTypeCont;

				vectorVar() {}
				~vectorVar();
				vectorVar(const vectorVar &other);
				vectorVar& operator= (const vectorVar &other);


				std::vector<VarBase*> getVar( const std::string varname) const;
				VarType getVarType( const std::string varname) const;
				void setVar( const std::string varname, VarBase* value, VarType type);
				bool varExist( const std::string& key) const;
				void clear();
			private:
				varCont map_var;
				varTypeCont map_vartype;
			};

			void clear( std::vector<VarBase*> vbase);
			std::vector<VarBase*> deepCopyVptr( const std::vector<VarBase*>& v);



			class Parser;
			class ParseLine {
			public:
				ParseLine() {}
				void parseXml(tinyxml2::XMLElement* element);
				const std::string& var() const {return m_var;}
				const std::string& type() const {return m_type;}
				int length() const {return m_length;}
				int offset() const {return m_offset;}
				int repeat() const {return m_repeat;}
				const std::string& separator() const {return m_sep;}

			private:
				bool m_parseline; //true parse current line, else parse local string variable
				std::string m_type;
				int m_length;
				int m_offset;
				int m_repeat;
				std::string m_sep;
				std::string m_var;
				std::string m_parsestr;
			};

			class ParsingRule {
				typedef std::map<std::string, ParseLine> ParseLineCont;
			public:
				enum CondRule {NOT, FIND, NOTFIND};

				ParsingRule(): m_cond(NOT) {}
				explicit ParsingRule( CondRule cond): m_cond(cond) {}
				virtual bool applyRule( Parser* p,  vectorVar& localvar, std::string end) const {return true;}
				virtual ParsingRule* Clone() const  = 0;
			protected:
				struct CondFind {
					CondFind(): strvar(""), strcond("") {}
					std::string strvar;
					std::string strcond;
				};

				CondFind m_condvar;
				CondRule m_cond;
				ParseLineCont m_var;
				std::vector<std::string> m_order;
			};

			class ParsingRuleSKip: public ParsingRule {
			public:
				ParsingRuleSKip(): ParsingRule( NOT) {}
				virtual bool applyRule(  Parser* p,  vectorVar& localvar, std::string end) const;
				virtual ParsingRule* Clone() const {return (new ParsingRuleSKip(*this));}
			};

			class ParsingRuleLine: public ParsingRule  {

			public:
				ParsingRuleLine() {}
				explicit ParsingRuleLine(CondRule cond): ParsingRule(cond) {}
				void parseXml(tinyxml2::XMLElement* element);
				bool addParseLine( const ParseLine& pl); 
				virtual bool applyRule( Parser* p,  vectorVar& localvar, std::string end) const;
				virtual ParsingRule* Clone() const {return (new ParsingRuleLine(*this));}
			};

					
			class ParseAction {
			public:
				// block management
				enum BLOCK_TYPE{END_BLOCK, REPETITION, NONE};
				ParseAction(): m_block(BLOCK_TYPE::REPETITION), m_repeat(1), m_endblock("") {}
				~ParseAction();

				ParseAction(const ParseAction &other);
				ParseAction& operator= (const ParseAction &other);

				ParseAction( const int& repeat): m_block(BLOCK_TYPE::REPETITION), m_repeat(repeat) {}
				ParseAction( const std::string& end): m_block(BLOCK_TYPE::END_BLOCK), m_repeat(0), m_endblock(end) {}

				void parseXml(tinyxml2::XMLElement* element);

				void addParsingRule( ParsingRule* pr);
				bool applyAction(Parser* p,  vectorVar& localvar, std::string end="") const;
				std::vector<std::string> manipulateObject(Parser* p, FEModel* femodel,  vectorVar& localvar, std::string& kw) const;

				BLOCK_TYPE getBlockType() const {return m_block;}
				int getRepeat() const  {return m_repeat;}
				std::string getEndBlock() const  {return m_endblock;}
			private:
				BLOCK_TYPE m_block;
				int m_repeat;
				std::string m_endblock;
				//
				std::vector<ParsingRule*> m_rule;
				std::vector<Object> m_object;

				template<typename T>
				static void setId( std::set<std::string>& method_input, vectorVar& localvar, FEModel* femodel, std::string& kw);


				template<typename PoliticMethod>
				static void applyMethod( const std::string methodname, const Object::MethodInputCont& method_input, vectorVar& localvar, FEModel* femodel, const std::string& kw, const  std::string& extvar);

				template<typename PoliticMethod>
				static void applyMethod( const std::string methodname, const Object::MethodInputCont& method_input, vectorVar& localvar, FEModel* femodel, const std::string& kw);

				template<typename PoliticMethod>
				static void applyMethod( const std::string methodname, const Object::MethodInputCont& method_input, 
					vectorVar& localvar, const std::set<std::string>& kwsource, FEModel* femodel, const std::string& kw);

				template< typename T, typename typeId>
				static bool searchId(Id& idpiper, const typeId& idvendor, const std::set<std::string>& kwsource);

				template< typename T, typename typeId>
				static bool searchId(Id& idpiper, const typeId& idvendor, const std::string& kwsource);



				template<typename T>
				struct setName {
					static void Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, FEModel* femodel, const std::string& kw);
				};

				template<typename T>
				struct setType {
					static void Apply(vectorVar::VarType type, VarBase* curobj, const std::string&  vb, FEModel* femodel, const std::string& kw);
				};

				template<typename T>
				struct setCoord {
					static void  Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, FEModel* femodel, const std::string& kw);
				};

				template<typename T, typename Tadd>
				struct addInGroup {
					static void Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, const std::set<std::string>& kwsource, FEModel* femodel, const std::string& kw);
				};

				template<typename T, typename Tadd>
				struct setElemDef {
					static void Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, const std::set<std::string>& kwsource, FEModel* femodel, const std::string& kw);
				};


				template<typename T, typename Tadd>
				struct addNode {
					static void Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, const std::set<std::string>& kwsource, FEModel* femodel, const std::string& kw);
				};

				template<typename T, typename Tadd>
				struct setOriginNode {
					static void Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, const std::set<std::string>& kwsource, FEModel* femodel, const std::string& kw);
				};


				template<typename T, typename Tadd>
				struct setOriginCoord {
					static void Apply(vectorVar::VarType type, VarBase* curobj, VarBase* vb, const std::set<std::string>& kwsource, FEModel* femodel, const std::string& kw);
				};

			};


			class KeywordParser {

			public:
				KeywordParser(): m_haslnk(false), m_haslnkauto(false)   {}

				void parseXml(tinyxml2::XMLElement* element);

				std::string getKeyword() const {return m_keyword;}

				std::vector<std::string> applyRules(Parser* p, FEModel* femodel);


			private:
				//		
				bool m_haslnk;
				bool m_haslnkauto;
				std::string m_linkvarname;
				std::string m_linkvarautoname;

				//
				std::string m_keyword;
				std::vector<ParseAction> m_action;
				//std::vector<Object> m_object;			
			};




			class Association;
			class HBM_EXPORT Parser {
			public:
				enum OPTION{MESH_ONLY, DECLA_ONLY};
				enum MESHCOMP{NODE, ELEMENT1D, ELEMENT2D, ELEMENT3D, GNODE, GELEMENT1D, GELEMENT2D, GELEMENT3D, GGROUP, FRAME, JOINT};
				enum ELT_TYPE{ELT_HEXA, ELT_TETRA, ELT_PENTA, ELT_PYRA, ELT_QUAD, ELT_TRI, ELT_BAR};

				typedef std::map<std::string, KeywordParser> KeywordParserCont;
				typedef std::vector< Association*> AssociationCont;
				typedef std::map<MESHCOMP, std::set< std::string>> MeshCompCont;
				typedef std::map<ELT_TYPE, std::vector< Id>> ElementOrdering;
				typedef std::set<std::string> keywordcont;

				explicit Parser(const std::string filename);
				~Parser();
				//\TODO_EJ to be really clear
				//Parser(const Parser &other);
				//Parser& operator= (const Parser &other);

				bool addKeywordParser( const KeywordParser kp);
				const KeywordParser* getKeywordParser( const std::string& str) const;

				std::vector<std::string> parsefile(  FEModel* femodel, const std::string filename, OPTION option);
				void fillMetadata( FEModel* femodel, Metadata& metadata) ;

				bool getnextkeyword();
				void nextlineSkip();
				bool isRequestedkeyword();
				bool findInCurrentLine(std::string& str) const;
				std::string getCurLine() const {return m_line;};
				void clearCurLine() {m_line.clear();}
				const std::string& getCurKeyword() const {return m_curkw;};

				//
				MeshCompCont meshcomp;
				bool hasmesh;
				ElementOrdering elementordering;

				struct formatInfo {
					formatInfo() : format("undefined"), commcar("none"), inckw("none"), separator("none") {}
					std::string format;
					std::string commcar;
					std::string inckw;
					std::string separator;
				};
				formatInfo formatinfo;

				//bool hasAssociation(const std::string& kw) const;
				void addAssociation( Association* ass);
				MESHCOMP getMeshComp(const std::string& kw) const;

				struct autoAss {
					std::map<std::string, std::vector<VarBase*>> m_linkvar;
					std::map<std::string, std::vector<VarBase*>> m_linkvarauto;
					void clear();
				};
				void addAutoAss( const std::string& kw, const std::vector<VarBase*>& var, const std::vector<VarBase*>& varauto);
			private:
				std::string m_parserPath;
				std::string m_parserfile;
				//map to store rules for each keyword
				KeywordParserCont m_keywordrules;
				keywordcont keywordlist;
				AssociationCont m_ass;
				autoAss m_autoass;
				//parser utilities
				std::ifstream* m_stream;
				std::string m_line;
				std::string m_curkw;



			};

			//Parser::MESHCOMP getMeshComp( const Parser& p,const std::string& kw);

			class Association {

			public:
				enum TYPE {ENTITY, FRAME, JOINT, CONTACT, LANDMARK};
				Association(): m_auto(false) {}
				//Association(TYPE vtype, const std::string& vkw): type(vtype), kw(vkw), m_auto(false) {}

				void setAuto() {m_auto=true;}
				bool isAuto() {return m_auto;}
				void setId(const std::set<Id>& id);
				std::set<Id> getId() const {return m_id;};
				void setMeshComp( Parser::MESHCOMP comp) {meshcomp=comp;}
				virtual void parseXml( tinyxml2::XMLElement* element)=0;
				virtual void fillMetadata( Metadata& metadata, FEModel* femodel)=0;

				TYPE type;
				std::string kw;
				std::string name;
				Parser::MESHCOMP meshcomp;
			protected:
				bool m_auto; //for auto association with a dictionnaire
				std::set<Id> m_id;
			};

			class AssociationEntity: public Association {
			public:
				AssociationEntity(){}
				//AssociationEntity(TYPE vtype, const std::string& vkw): Association(vtype, vkw) {}
				virtual void parseXml( tinyxml2::XMLElement* element);
				virtual void fillMetadata( Metadata& metadata, FEModel* femodel);

			};

			class AssociationLandmarks: public Association {
			public:

				AssociationLandmarks(){}
				virtual void parseXml( tinyxml2::XMLElement* element);
				virtual void fillMetadata( Metadata& metadata, FEModel* femodel);
			protected:
				Landmark::LandmarkType m_typelandmark;

			};


			void catchParameterValue( const ParseLine& pl, std::stringstream& ss, vectorVar& local);

			template<class T>
			void catchParameterValueinLineFixeFormat( std::stringstream& ss, Var<T>* var, const unsigned int& offset, const unsigned int& length, const unsigned int& repeat);

			template<class T>
			void catchParameterValueinLineSeparatorFormat(std::stringstream& ss, Var<T>* var, const unsigned  int& offset, std::string& sep, const unsigned int& repeat);



			template<typename T>
			struct FixedWidth {
				T content;
				int size;
				FixedWidth(T content, int size) : content(content), size(size) {}
				template<typename charT, typename traits>
				friend std::basic_istream<charT, traits>& operator >>(std::basic_istream<charT, traits>& in, FixedWidth<T> x) {
					std::streamsize dig=x.size+1;
					char c[250];
					in.get( c, dig);
					std::basic_stringstream<charT, traits> os(c);
					if (!(os >> x.content))
						in.setstate(std::ios_base::failbit);
					//in.width(orig_w);
					return in;
				}
			};

			template<typename T>
			FixedWidth<T> fixedwidth_read(T content, int size) {return FixedWidth<T>(content, size);}

		}//parser
	}//hbm
}//piper
#include "ParserRules.inl"
#endif
