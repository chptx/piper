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
#include "Metadata.h"


#include <string>
#include <sstream>
#include <fstream>
#include <set>
#include <utility>

#include <tinyxml/tinyxml2.h>

namespace piper {
	namespace hbm {
		//forward declaration
		class FEModel;
		namespace parser {
			enum OPTION{MESH_ONLY, UPDATE_FILES, DECLA_ONLY};
			struct ParseParam {
				ParseParam(): m_offset(0), m_length(0), m_sep("none"), m_repeat(0), m_offrepeat(0) {}
				ParseParam( unsigned int offset, unsigned int length, std::string sep, unsigned int repeat, unsigned int offrepeat ): 
					m_offset(offset), m_length(length), m_sep(sep), m_repeat(repeat), m_offrepeat(offrepeat) {}
				unsigned int m_offset;
				unsigned int m_length;
				std::string m_sep;
				unsigned int m_repeat;
				unsigned int m_offrepeat;
			};
			//-------------------------------------------------------------------------------------------//
			//------------------ LOCAL VAR---------------------------------------------------------------//
			//-------------------------------------------------------------------------------------------//
			class VarBase
			{
			public:
				enum TypeVar {UNDEFINED, UIpos, UI, F, C};
				VarBase( TypeVar type): m_type(type) {}
				virtual ~VarBase() {}
				template<class T> const T& get(const int& n) const;
				template<class T> const std::vector<T>& get( ) const;
				template<class T, class U> void setValue( const U& rhs); 
				virtual VarBase* clone() const=0;
				virtual void convertIdVendor( std::vector<IdVendor>& idv) const=0;
				TypeVar getType() const {return m_type;};
				ParseParam getParam() const {return m_param;};
				void setParam( const ParseParam& param) { m_param=param;};
			protected:
				TypeVar m_type;
				ParseParam m_param;
			};

			template<typename T>
			class Var: public VarBase {
			public:
				Var(TypeVar type ):VarBase(type)  {};

				virtual VarBase* clone() const {return(new Var<T>(*this));};

				const T& get( const int& n) const {return m_var[n];}
				const std::vector<T>& get() const {return m_var;}
				void setValue(const T& var) {m_var.push_back(var);} 
				size_t size() const {return m_var.size();}
				void convertIdVendor( std::vector<IdVendor>& idv) const;

				template <typename TT>
				friend std::istream& operator>> (std::istream& is, Var<TT>* obj);
				template <typename TT>
				friend std::ostream& operator<< (std::ostream& is, const Var<TT>* obj);

			private:
				std::vector<T> m_var;
			};



			class vectorVar {

			public:
				typedef std::map<std::string, std::vector<VarBase*>> varCont;

				vectorVar() {}
				~vectorVar();
				vectorVar(const vectorVar &other);
				vectorVar& operator= (const vectorVar &other);


				std::vector<VarBase*> getVar( const std::string varname) const;
				void setVar( const std::string varname, VarBase* value);
				void delVar( const std::string varname);
				bool varExist( const std::string& key) const;
				void clear();
			private:
				varCont map_var;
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
				formatinfo() : format("undefined"), inckw("none"), separator("none") {}
				std::string format;
				std::vector<std::string> commcar;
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
			private:
			};


			class TermWithCondition: public Term {
			public:
				TermWithCondition(): condition(nullptr), body(nullptr)  {}
				~TermWithCondition();
				virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
			protected:
				Condition* condition;
				Term* body;
			};



			class notfind: public Condition {
			public:
				notfind();
				void eval( ParserInfo* p);
				Term* Clone() const {return new notfind(*this);};
				virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
			private:
				std::string m_val;
				std::string pos;
			};

			class find: public Condition {
			public:
				find();
				void eval( ParserInfo* p);
				Term* Clone() const {return new find(*this);};
				virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
			private:
				std::string m_val;
				std::string pos;
			};

			class equal: public Condition {
			public:
				void eval( ParserInfo* p);
				Term* Clone() const {return new equal(*this);};
				virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
			private:
				std::string m_val;
			};


			class body: public Term {
			public:
				Term* Clone() const {return new body(*this);};
			};


			class doWhile: public TermWithCondition {
			public:
				Term* Clone() const {return new doWhile(*this);};
				void eval( ParserInfo* p);
			};


			class doIf: public TermWithCondition {
			public:
				Term* Clone() const {return new doIf(*this);};
				void eval( ParserInfo* p);
			};


			class forEach: public Term {
			public:
				forEach(): body(nullptr)  {}
				~forEach();
				Term* Clone() const {return new forEach(*this);};
				void eval( ParserInfo* p);
				virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
			protected:
				Term* body;
				std::string m_varfor;
				std::string m_variter;
			};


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

			class elementOrdering: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				void eval( ParserInfo* p){};
				Term* Clone() const {return new elementOrdering(*this);};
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


			class generateId: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new generateId(*this);};
				void eval( ParserInfo* p);
			protected:
				std::string m_start;
				std::string m_end;
				std::string m_var;
			};
			
			class append: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new append(*this);};
				void eval( ParserInfo* p);
			protected:
				std::string m_value;
				std::string m_varassign;
				std::string m_var;
			};

			class clearVar: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new clearVar(*this);};
				void eval( ParserInfo* p);
			protected:
				std::vector<std::string> m_var;
			};

			class assign: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new assign(*this);};
				void eval( ParserInfo* p);
			protected:
				std::string m_varassign;
				std::string m_var;
				std::string m_value;
			};

			class parse: public Term {
			public:
				enum Type{UNDEF, UIpos, UI, F, C};

				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new parse(*this);};
				void eval( ParserInfo* p);


			private:
				Type m_type;
				ParseParam param;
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
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new variable(*this);};
				void eval( ParserInfo* p);
			private:
				std::string m_var;
			};



			class object: public Term {
			public:
				object() {}
				object( const std::string type):m_type(type) {}
				Term* Clone() const {return new object(*this);};
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				void eval( ParserInfo* p);
			protected:
				std::string m_type;
			};

			class objectModelFile: public object {
			public:
				objectModelFile(): object("Model") {}
				//virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new objectModelFile(*this);};
			};

			class objectNode: public object {
			public:
				objectNode(): object("Node") {}
				//virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new objectNode(*this);};
			};


			class objectElement3D: public object {
			public:
				objectElement3D(): object("Element3D") {}
				//virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new objectElement3D(*this);};
			};


			class objectElement2D: public object {
			public:
				objectElement2D(): object("Element2D") {}
				//virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new objectElement2D(*this);};
			};

			class objectElement1D: public object {
			public:
				objectElement1D(): object("Element1D") {}
				//virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new objectElement1D(*this);};
			};

			class objectGroup: public object {
			public:
				virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new objectGroup(*this);};
			};

			class objectFrame: public object {
			public:
				objectFrame(): object("Frame") {}
				//virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new objectFrame(*this);};
			};

			class objectJoint: public object {
			public:
				objectJoint(): object("Joint") {}
				virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new objectJoint(*this);};
				void eval( ParserInfo* p);
			};


			class objectParameter: public object {
			public:
				objectParameter(): object("Parameter") {}
				//virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new objectParameter(*this);};
			};

			class Method: public Term {
			public:
				enum MethodInputType {Parsed, User};
				virtual void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				virtual void eval( ParserInfo* p);
			protected:
				std::vector<std::string> m_input;
				std::vector<MethodInputType> m_inputType;
				std::string m_methodname;
			protected:
				virtual void setupdateInfo( ParserInfo* p);
			};


			class setFile: public Method {
			public:
				Term* Clone() const {return new setFile(*this);};
				void eval( ParserInfo* p);
			};


			class setId: public Method {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new setId(*this);};
			};


			class setCenter: public Method {
			public:
				Term* Clone() const {return new setCenter(*this);};
			};

			class setAxis: public Method {
			public:
				Term* Clone() const {return new setAxis(*this);};
			};

			class setName: public Method {
			public:
				Term* Clone() const {return new setName(*this);};
			};

			class setType: public Method {
			public:
				Term* Clone() const {return new setType(*this);};
			};

			class setCoord: public Method {
			public:
				Term* Clone() const {return new setCoord(*this);};
			};


			class setElemDef: public Method {
			public:
				Term* Clone() const {return new setElemDef(*this);};
			};

			class addInGroup: public Method {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new addInGroup(*this);};
				void eval( ParserInfo* p);
			};


			class sourceId: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new sourceId(*this);};
				void eval( ParserInfo* p);
			private:
				std::set<std::string> m_source;
			};

			class setOrigin: public Method {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new setOrigin(*this);};
			};

			class setFirstAxis: public Method {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new setFirstAxis(*this);};
			};

			class setPlane: public Method {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new setPlane(*this);};
			};

			class setFirstDirection: public Method {
			public:
				Term* Clone() const {return new setFirstDirection(*this);};
			};


			class setSecondDirection: public Method {
			public:
				Term* Clone() const {return new setSecondDirection(*this);};
			};

			class addNode: public Method {
			public:
				Term* Clone() const {return new addNode(*this);};
			};

			class setFrame: public Method {
			public:
				Term* Clone() const {return new setFrame(*this);};
			};

			class setDof: public Method {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new setDof(*this);};
			private:
				std::vector<bool> dof;
			};

			class setValue: public Method {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new setValue(*this);};
			};

			class parameter: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new parameter(*this);};
			};




			enum ActionType {PARSE, UPDATE};

			class Association;
			class ParserInfo {
			public:

				ParserInfo(): stream(nullptr), outstream(nullptr), femodel(nullptr), curnbline(0) {}
				~ParserInfo();
				//factory term
				Factory<Term> facTerm;

				// Mesh componenent
				typedef std::string Kw;
				enum MESHCOMP{UNDEFINED, componentNode, componentElement1D, componentElement2D, componentElement3D, 
					componentGNode, componentGElement1D, componentGElement2D, componentGElement3D, componentGGroup,
					componentFrame, componentJoint, componentModelParameter};
				typedef std::map<std::string, MESHCOMP> Map_Comp_String;
				static Map_Comp_String m_mapCompstr;
				static Map_Comp_String create_mapCompstr(); 
				// parser action
				ActionType actionType;
				//rules
				typedef std::map<std::string, Term*> KeywordParserCont;
				typedef std::set<std::string> keywordcont;
				typedef std::map<MESHCOMP, keywordcont> MeshCompCont;
				//current file parsed
				std::string curfile;
				//inc files
				std::vector<std::string> incfiles;
				// format info
                formatinfo myFormatinfo;
				// container de component Kw
				MeshCompCont meshcomp;
				//container for rule keyword and list of keyword to parse
				KeywordParserCont keywordrules;
				keywordcont keywordlist;
				void defineKwList( );
				void checkKwList();
				OPTION option;
				void contextReset();
				//
				std::ifstream* stream;
				std::ofstream* outstream;
				std::string strtoparse;
				bool getnextkeyword();
				void nextlineSkip();
				void nextlineSkip( ActionType action);
				bool copykeyword( );
				std::string curline;
				unsigned int curnbline;
				std::vector<std::string> updateline;
				Kw curkw;
				//
				vectorVar localvar;
				bool condstatus;
				// curent objet type manipulated
				std::string curobjtype;
				// curent objet id (vectorization)
				std::vector<Id> curobjidpiper;
				// struct to store current mehthod information
				struct methodInfo {
					std::string method_name;
					std::vector<std::string>  method_input;
					std::vector<Method::MethodInputType> input_type;
					void clear();
					std::vector<std::vector<VarBase*>> getInput( vectorVar& var) const;
				};
				methodInfo curobjmethod;
				// strucut to store cuurent update information
				class updateInfo {
				public:
					void clear();
					struct MethodUdpate {
						std::string objectype;
						std::string objectmethod;
						std::string objectmethod_userinput;
					};
					//typedef std::pair<std::string,std::string> mapmethod; //object type, object method
					typedef std::map<std::string,MethodUdpate> mapvariable; //varibale name, associated mapmethod
					void setNewVariable( const std::string& variable, const std::string& objectype, const std::string& objectmethod );
					void setNewVariable( const std::string& variable, const std::string& objectype, const std::string& objectmethod,
						const std::string& userinput);
					bool isVariableDefined( const std::string& variable) const;
					void getVariableUpdateInfo( const std::string& variable, std::string& objectype, std::string& objectmethod ) const;
					bool hasUserInput( const std::string& variable) const;
					const std::string& getUserInput( const std::string& variable) const;
				private:
					mapvariable m_mapvariable;
				};
				typedef std::map<std::string, updateInfo> KeywordUpdateCont;
				KeywordUpdateCont keywordrulesupdate;
				updateInfo curupdateinfo;
				// update context
				struct updateContext {
					bool inkw;
					int count;
					std::vector<bool> isupdateline;
					std::vector<std::string> updatelinekw;
					std::map<int,std::set<std::string>> map_count_var;
					void reset() {count=-1;isupdateline.clear(); updatelinekw.clear();map_count_var.clear();}
				};
				updateContext curupdatecontext;
				// struture to store parameter context
				typedef std::map<std::string, std::vector<IdFormat>> parameterContextCont;
				parameterContextCont parametercontext; // restriction of parameter to keep in FEmodel based on kw
				typedef std::map<std::string, std::set<std::string>> parameterEntityCont;
				parameterEntityCont parameterentity;// restriction of parameter to keep in FEmodel based on kw

				//
				FEModel* femodel;
				std::set<std::string> sourceId;

				//association
				void addAssociation( Association* ass);
				std::vector< Association*> m_ass;
				MESHCOMP getMeshComp(const std::string& kw) const;

			private:				
				bool isRequestedkeyword( std::string& testline);
			};

            class Parser: public Term {
			public:


				Parser() {};
				HBM_EXPORT		Parser(const std::string file);
				Parser(const std::string file, parser::ActionType type);
				~Parser();
				std::vector<std::string> parsefile(  FEModel* femodel, const std::string filename, OPTION option);
				std::vector<std::string> updatefile(  FEModel* femodel, const std::string& source, const std::string& target, std::vector<std::string> const& msg);
				Term* Clone() const {return new Parser(*this);};
				static void init();
                std::string getFormat() const {return p.myFormatinfo.format;};
                void fillMetadata( FEModel* femodel, Metadata& metadata);
				void setTypeAction( parser::ActionType type) {p.actionType=type;};
				void cleanParameter( FEModel* femodel);

			private:
				ParserInfo p;
			};

			template<class T>
			void catchValue( std::stringstream& ss, Var<T>* var, const ParseParam& pp, const std::string& varname);


			template<class T>
			void catchParameterValueinLineFixeFormat( std::stringstream& ss, Var<T>* var, const ParseParam& pp);

			template<class T>
			void catchParameterValueinLineSeparatorFormat(std::stringstream& ss, Var<T>* var, const ParseParam& pp);

			void updateValueCoord( std::string& str, std::stringstream& ss, std::vector<double>& coord, const ParseParam& pp);
			void updateValueinLineFixeFormat( std::string& str, std::stringstream& ss, std::vector<double>& coord, const ParseParam& pp);
			void updateValueinLineSeparatorFormat( std::string& str, std::stringstream& ss, std::vector<double>& coord, const ParseParam& pp);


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
					if (!(os >> x.content)) {
						in.setstate(std::ios_base::failbit);
					}
					//in.width(orig_w);
					return in;
				}
			};

			template<typename T>
			FixedWidth<T> fixedwidth_read(T content, int size) {return FixedWidth<T>(content, size);}


			void applyUpdateObjectMethod( ParserInfo* p);



			void applyObjectMethod(  ParserInfo* p);

			template< typename T>
			static bool searchId(Id& idpiper, const IdVendor& idvendor, const std::set<std::string>& kwsource);

			template< typename T>
			static bool searchId(Id& idpiper, const IdVendor& idvendor, const std::string& kwsource);

			template<typename T>
			static void apply_getId(VId& vid, const ParserInfo::methodInfo& methodinfo, const vectorVar& localvar, FEModel* femodel, const std::string& kw);

			template<typename T>
			static std::vector<Id> apply_setId( const ParserInfo::methodInfo& methodinfo, vectorVar& localvar, FEModel* femodel, const std::string& kw);


			template<typename PoliticMethod>
			static void applyMethod( const std::vector<Id>& id, const ParserInfo::methodInfo& methodinfo, vectorVar& localvar, FEModel* femodel);

			template<typename PoliticMethod>
			static void applyMethod( const  std::vector<Id>& id, const ParserInfo::methodInfo& methodinfo, vectorVar& localvar, const std::set<std::string>& kwsource, FEModel* femodel);



			template<typename T>
			struct apply_setName {
				static void  Apply( const Id id, const std::vector<VarBase*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct apply_setType {
				static void  Apply( const Id id, const std::vector<VarBase*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct apply_setCoord {
				static void  Apply( const Id id, const std::vector<VarBase*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct apply_setElemDef {
				static void Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};

			template<typename T, typename Tadd>
			struct  apply_addInGroup {
				static void Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};


			template<typename T>
			struct  apply_setOrigin {
				static void Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};


			template<typename T>
			struct  apply_setFirstAxis {
				static void Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};

			template<typename T>
			struct  apply_setPlane {
				static void Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};

			template<typename T>
			struct  apply_setFirstDirection {
				static void Apply( const Id id, const std::vector<VarBase*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct  apply_setSecondDirection {
				static void Apply( const Id id, const std::vector<VarBase*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct  apply_setCenter {
				static void Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};

			template<typename T>
			struct  apply_setAxis {
				static void Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};


			template<typename T>
			struct  apply_setFrame {
				static void Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};

			template<typename T>
			struct  apply_setDof {
				static void Apply( const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};

			template<typename T>
			struct  apply_setValue {
				static void Apply( const Id id, const std::vector<VarBase*>& vb, FEModel* femodel);
			};

			// Update method ------------------------------
			template<typename T>
			static std::vector<Id> chekIdtoUpdate( const ParserInfo::methodInfo& methodinfo, const vectorVar& localvar, FEModel* femodel, const std::string& kw);

			//-------------- ASSOCIATION: waiting for metadata module


			class association: public Term {
			public:
				void parseXml( tinyxml2::XMLElement* element, ParserInfo* p);
				Term* Clone() const {return new association(*this);};
				void eval( ParserInfo* p) {};
			private:
			};



			class Association {

			public:
				enum TYPE {ENTITY, JOINT, LANDMARK, CONTROLPOINT};
				Association(): m_auto(false) {}

				void setAuto() {m_auto=true;}
				bool isAuto() {return m_auto;}
				virtual void parseXml( tinyxml2::XMLElement* element)=0;
				virtual void fillMetadata( Metadata& metadata, FEModel* femodel)=0;

				TYPE type;
				std::string name;
			protected:
				bool m_auto; //for auto association with a dictionnaire
			};

			class AssociationEntity: public Association {
			public:
				AssociationEntity(){}
				virtual void parseXml( tinyxml2::XMLElement* element);
				virtual void fillMetadata( Metadata& metadata, FEModel* femodel);
			protected:
				std::vector<IdFormat> entity_idf;


			};


			class AssociationLandmarks: public Association {
			public:

				AssociationLandmarks(){}
				virtual void parseXml( tinyxml2::XMLElement* element);
				virtual void fillMetadata( Metadata& metadata, FEModel* femodel);
			protected:
				Landmark::LandmarkType m_typelandmark;
				std::vector<IdFormat> entity_idf;
			};

            class AssociationControlPoint: public Association {
			public:

				AssociationControlPoint(){}
				virtual void parseXml( tinyxml2::XMLElement* element);
				virtual void fillMetadata( Metadata& metadata, FEModel* femodel);
			protected:
                std::string _ctrlPtRole;
                hbm::Id _id;
                std::vector<IdFormat> entity_idf;
                //nugget ? TODO

			};

			class AssociationJoint: public Association {
			public:

				AssociationJoint(): hasKJointid(false), hasFrameid(false), hasCenterid(false), hasDof(false) {}
				virtual void parseXml( tinyxml2::XMLElement* element);
				virtual void fillMetadata( Metadata& metadata, FEModel* femodel);

			protected:
				std::string entityA;
				std::string entityB;
				bool hasKJointid;
				bool hasFrameid;
				bool hasCenterid;
				bool hasDof;
				std::vector<bool> dof;
				std::vector<IdFormat> idf_KJoint;
				std::vector<IdFormat> idf_Frame;
				std::vector<IdFormat> idf_Center;
			};

			std::vector<IdFormat> keywordParseXml( tinyxml2::XMLElement* element);

		}//Parser
	}//hbm
}//piper
#include "ParserRules.inl"
#endif
