#ifndef PARSERRULES__H
#define PARSERRULES__H

#include "hbm/IMeshComponent.h"


#include <string>
#include <sstream>
#include <set>


#include <tinyxml/tinyxml2.h>

namespace piper {
	namespace hbm {
		//forward declaration
		class FEModel;
		namespace parser {
			enum OPTION{MESH_ONLY, DECLA_ONLY};

			//-------------------------------------------------------------------------------------------//
			//------------------ LOCAL VAR---------------------------------------------------------------//
			//-------------------------------------------------------------------------------------------//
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


			template <class T> class Prototype
			{
			public:
				virtual ~Prototype(){}        
				virtual T* Clone() const =0 ;
			};

			void clear( std::vector<VarBase*> vbase);
			std::vector<VarBase*> deepCopyVptr( const std::vector<VarBase*>& v);




			//small factory for Term
			template<typename T>
			class Factory 
			{
			public:
				static std::map<std::string,T*> m_map;
				static void clear();
			public:
				//associate key<=> prototype
				static void Register(const std::string& key,T* obj);
				//create instance
				T* Create(const std::string& key) const;
			};


			struct formatinfo {
				formatinfo() : format("undefined"), commcar("none"), inckw("none"), separator("none") {}
				std::string format;
				std::string commcar;
				std::string inckw;
				std::string separator;
			};


			class ParserInfo;
			class Term: public Prototype<Term> {
			public:
				Term() {}
				virtual void eval( ParserInfo* p);
				void addTerm( Term* t);
				void clear();
				virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				virtual Term* Clone() const {return new Term(*this);};
			protected:
				std::vector<Term*> children;
			};


			class Condition: public Term {
			public:
				Term* Clone() const {return new Condition(*this);};
				bool getConditionValue(  ParserInfo* p);
			};


			class TermWithCondition: public Term {
			public:
				TermWithCondition(): condition(nullptr), block(nullptr)  {}
				~TermWithCondition();
				virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
			protected:
				Condition* condition;
				Term* block;
			};



			class notfind: public Condition {
			public:
				void eval( ParserInfo* p);
				Term* Clone() const {return new notfind(*this);};
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
			private:
				std::string m_val;
			};


			class block: public Term {
			public:
				Term* Clone() const {return new block(*this);};
			};


			class doWhile: public TermWithCondition {
			public:
				Term* Clone() const {return new doWhile(*this);};
				void eval( ParserInfo* p);
			};




			//class TermRule;
			class ParserInfo {
			public:

				ParserInfo(): stream(nullptr), femodel(nullptr) {}
				~ParserInfo();
				//factory term
				Factory<Term> facTerm;

				// Mesh componenent
				typedef std::string Kw;
				enum MESHCOMP{componentNode, componentElement1D, componentElement2D, componentElement3D, 
					componentGNode, componentGElement1D, componentGElement2D, componentGElement3D, componentGGroup,
					componentFrame, componentJoint};
				typedef std::map<std::string, MESHCOMP> Map_Comp_String;
				static Map_Comp_String m_mapCompstr;
				static Map_Comp_String create_mapCompstr(); 
				typedef std::map<MESHCOMP, std::set< std::string>> MeshCompCont;

				//rules
				typedef std::map<std::string, Term*> KeywordParserCont;
				typedef std::set<std::string> keywordcont;

				//inc files
				std::vector<std::string> incfiles;
				// format info
				formatinfo formatinfo;
				// container de component Kw
				MeshCompCont meshcomp;
				//container for rule keyword and list of keyword to parse
				KeywordParserCont keywordrules;
				keywordcont keywordlist;
				bool defineKwList( OPTION opt);
				//
				std::ifstream* stream;
				std::string strtoparse;
				bool getnextkeyword();
				void nextlineSkip();
				std::string curline;
				Kw curkw;
				//
				vectorVar localvar;
				bool condstatus;
				std::string curobjtype;
				Id curobjidpiper;
				std::string curobjmethod;
				std::string curobjmethod_input;
				FEModel* femodel;
				std::set<std::string> sourceId;

			private:				
				bool isRequestedkeyword();
			};


			class Parser: public Term {
			public:

				Parser() {};
				Parser(const std::string file);
				~Parser();
				std::vector<std::string> parsefile(  FEModel* femodel, const std::string filename, OPTION option);
				Term* Clone() const {return new Parser(*this);};
				void init();
				std::string getFormat() const {return p.formatinfo.format;};

			private:
				std::string m_filename;
				OPTION m_option;
				ParserInfo p;
			};




			//class TermRule: public Prototype<TermRule> {
			//public:
			//	TermRule(): m_femodel(nullptr) {}
			//	virtual void eval( ParserInfo* p);
			//	void clear( );
			//	void addTerm( TermRule* t);
			//	virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
			//protected:
			//	Factory<TermRule> m_facRule;
			//	std::vector<TermRule*> children;
			//	FEModel* m_femodel;
			//};


			class formatInformation: public Term {
			public:

				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				void eval( ParserInfo* p){};
				Term* Clone() const {return new formatInformation(*this);};
			};


			class comment: public Term {
			public:

				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				void eval( ParserInfo* p){};
				Term* Clone() const {return new comment(*this);};
			};

			class include: public Term {
			public:

				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				void eval( ParserInfo* p){};
				Term* Clone() const {return new include(*this);};
			};

			class separator: public Term {
			public:

				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				void eval( ParserInfo* p){};
				Term* Clone() const {return new separator(*this);};
			};

			class meshComponent: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				void eval( ParserInfo* p){};
				Term* Clone() const {return new meshComponent(*this);};
			};

			class rule: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new rule(*this);};
				void eval( ParserInfo* p);
			};

			class parseRule: public Term {
			public:
				enum Type{UNDEF, UIpos, UI, F, C};

				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new parseRule(*this);};
				void eval( ParserInfo* p);

			private:
			};

			class nextLine: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new nextLine(*this);};
				void eval( ParserInfo* p);
			};


			class curLine: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new curLine(*this);};
				void eval( ParserInfo* p);
			};

			class parse: public Term {
			public:
				enum Type{UNDEF, UIpos, UI, F, C};

				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new parse(*this);};
				void eval( ParserInfo* p);


			private:
				Type m_type;
				int m_length;
				int m_offset;
				int m_repeat;
				std::string m_sep;
				std::string m_var;
				Type getTypefromStr( const std::string& typestr);
			};

			class variableAssign: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {};
				Term* Clone() const {return new variableAssign(*this);};
				void eval( ParserInfo* p){};
			};

			class variable: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {};
				Term* Clone() const {return new variable(*this);};
				void eval( ParserInfo* p){};
			};



			class object: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new object(*this);};
				void eval( ParserInfo* p);
			private:
				std::string m_type;
			};


			class setFile: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new setFile(*this);};
				void eval( ParserInfo* p);
			private:
				std::string m_var;
			};


			class setId: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new setId(*this);};
				void eval( ParserInfo* p);
			private:
				std::string m_input;
			};


			class setCoord: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new setCoord(*this);};
				void eval( ParserInfo* p);
			private:
				std::string m_input;
			};


			class setElemDef: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new setElemDef(*this);};
				void eval( ParserInfo* p);
			private:
				std::string m_input;
			};

			class addInGroup: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new addInGroup(*this);};
				void eval( ParserInfo* p);
			private:
				std::string m_input;
			};


			class SourceId: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new SourceId(*this);};
				void eval( ParserInfo* p);
			private:
				std::set<std::string> m_source;
			};


			template<class T>
			void catchValue( std::stringstream& ss, Var<T>* var, const unsigned int& offset, const unsigned int& length, const std::string& sep, const unsigned int& repeat);


			template<class T>
			void catchParameterValueinLineFixeFormat( std::stringstream& ss, Var<T>* var, const unsigned int& offset, const unsigned int& length, const unsigned int& repeat);

			template<class T>
			void catchParameterValueinLineSeparatorFormat(std::stringstream& ss, Var<T>* var, const unsigned  int& offset,const std::string& sep, const unsigned int& repeat);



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





			void applyObjectMethod(  ParserInfo* p);

			template< typename T, typename typeId>
			static bool searchId(Id& idpiper, const typeId& idvendor, const std::set<std::string>& kwsource);

			template< typename T, typename typeId>
			static bool searchId(Id& idpiper, const typeId& idvendor, const std::string& kwsource);

			template<typename T>
			static Id apply_setId( const std::string& method_input, const vectorVar& localvar, FEModel* femodel, const std::string& kw);

			template<typename PoliticMethod>
			static void applyMethod( const Id id, const std::string& methodname, const std::string& method_input, const vectorVar& localvar, FEModel* femodel);

			template<typename PoliticMethod>
			static void applyMethod( const Id id, const std::string& methodname, const std::string& method_input, const vectorVar& localvar, const std::set<std::string>& kwsource, FEModel* femodel);



			template<typename T>
			struct apply_setCoord {
				static void  Apply( const Id id, const VarBase* vb, FEModel* femodel);
			};

			template<typename T>
			struct apply_setElemDef {
				static void Apply( const Id id, const VarBase* vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};

			template<typename T, typename Tadd>
			struct  apply_addInGroup {
				static void Apply( const Id id, const VarBase* vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};


		}//Parser
	}//hbm
}//piper
#include "ParserRules.inl"
#endif
