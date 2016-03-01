#ifndef PARSERHELPER__H
#define PARSERHELPER__H


#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif


#include "Helper.h"
#include "FEModel.h"
#include "IdRegistrator.h"
#include "tinyxml/tinyxml2.h"

#include <vector>
#include <map>
#include <unordered_map>
#include <string>
#include <set>
#include <iostream>
#include <iomanip>
#include <sstream>


namespace piper {
	namespace hbm {
		class Metadata;
		namespace parser {

            // enum of type for parser variable
            enum Type{ UNDEF, UIpos, UI, F, C };

            /// struct to store parse parameter for a variable
            class ParseParam {
            private:
                std::vector<bool> isParsed;
            public:
                ParseParam();
                ParseParam(Type& type,
                    int& offset,
                    int& length,
                    std::string& sep,
                    unsigned int& repeat,
                    unsigned int& offrepeat,
                    std::string& default,
                    bool& hasDefault);

                Type m_type;
                unsigned int m_offset;
                int m_length;
                std::string m_sep;
                unsigned int m_repeat;
                unsigned int m_offrepeat;
                std::string m_default;
                bool hasDefault;
            };



            class VarBase
            {
            public:
                //enum Type { UNDEFINED, UIpos, UI, F, C };
                VarBase(Type type) : m_type(type) {}
                virtual ~VarBase() {}
                template<class T> T& get(const int& n);
                template<class T> std::vector<T>& get();
                template<class T, class U> void setValue(const U& rhs);
                virtual size_t size()const=0;
                virtual VarBase* clone() const = 0;
                virtual void convertIdKey(std::vector<IdKey>& idv) const = 0;
                Type getType() const { return m_type; }
                const ParseParam& getParam() const { return m_param; }
                void setParam(const ParseParam& param) { m_param = param; }
            protected:
                Type m_type;
                ParseParam m_param;
            };

            template<typename T>
            class Var : public VarBase {
            public:
                Var(Type type) :VarBase(type)  {};

                virtual VarBase* clone() const { return(new Var<T>(*this)); }

                T& get(const int& n) { return m_var[n]; }
                std::vector<T>& get() { return m_var; }
                //std::vector<T>& get() { return m_var; }
                void setValue(const T& var) { m_var.push_back(var); }
                size_t size() const { return m_var.size(); }
                void convertIdKey(std::vector<IdKey>& idv) const {
                    for (typename std::vector<T>::const_iterator it = m_var.begin(); it != m_var.end(); ++it) {
                        //if (m_type != Type::F)
                        idv.push_back(IdKey((*it)));
                    }
                }

                template <typename TT>
                friend std::istream& operator>> (std::istream& is, Var<TT>* obj);
                template <typename TT>
                friend std::ostream& operator<< (std::ostream& is, const Var<TT>* obj);

            private:
                std::vector<T> m_var;
            };

            template<class T>
            std::istream& operator>>(std::istream& is, Var<T>* obj)
            {
                // read obj from stream
                T tmp;
                if (is >> tmp)
                    obj->m_var.push_back(tmp);
                //obj.setValue( tmp);
                return is;
            }

            template<class T>
            std::ostream& operator<<(std::ostream& is, const Var<T>* obj)
            {
                // read obj from stream
                for (size_t s = 0; s < obj.size(); s++) {
                    is << obj->m_var[s];
                }
                return is;
            }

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
                int start;
                int length;

            };

            typedef std::unordered_map<std::string, ParseParam> paramParseCont;
            typedef std::unordered_map<std::string, VarBase*> varCont;
            typedef std::vector<catchParam> catchParamCont;



			/// enum of piper component type
			enum MESHCOMP{
				UNDEFINED, componentNode, componentElement1D, componentElement2D, componentElement3D,
				componentGNode, componentGElement1D, componentGElement2D, componentGElement3D, componentGGroup,
				componentFrame, componentJoint, componentModelParameter
			};







			template< typename T>
			T* searchId(FEModel* fem, const std::set<std::string>& key, const IdKey& id) {
				for (std::set<std::string>::const_iterator it = key.begin(); it != key.end(); ++it) {
					T* cur = fem->get<T>(*it, id);
					if (cur != nullptr)
						return cur;
				}
				return nullptr;
			}

			template <class T> class Prototype
			{
			public:
				virtual ~Prototype(){}
				virtual T* Clone() const = 0;
			};


			//small factory for Term
			template<typename T>
			class Factory {
			public:
				static std::map<std::string, T*> m_map;
				static void clear();
			public:
				//associate key<=> prototype
				static void Register(const std::string& key, T* obj);
				//create instance
				T* Create(const std::string& key) const;
			};


			class ParserContext;
			class Term : public Prototype<Term> {
			public:
				Term() {}
				virtual void addTerm(Term* t);
				virtual bool parseXml(tinyxml2::XMLElement* element, ParserContext* p);
				virtual Term* Clone() const { return new Term(*this); }
				virtual void eval(ParserContext* p);
                virtual void evalSecond(ParserContext* p);
				virtual void clear();
			protected:
				std::vector<Term*> children;
			};

			class TermDescription : public Prototype<TermDescription> {
			public:
				TermDescription() {}
				virtual void addTerm(TermDescription* t);
				virtual bool parseXml(tinyxml2::XMLElement* element);
				virtual TermDescription* Clone() const { return new TermDescription(*this); }
				virtual void fillmetadata(FEModel* femodel, Metadata& metadata);
				virtual void clear();
			protected:
				std::string name;
				Factory<TermDescription> facTermDescription;
				std::vector<TermDescription*> children;
			};




			//-------------------------------------------------------------------------------------------//
			//------------------ LOCAL VAR---------------------------------------------------------------//
			//-------------------------------------------------------------------------------------------//




			//struct StringHasher
			//{
			//	std::size_t operator()(const std::string& kw) const
			//	{
			//		using boost::hash_value;
			//		using boost::hash_combine;

			//		// Start with a hash value of 0    .
			//		std::size_t seed = 0;

			//		// Modify 'seed' by XORing and bit-shifting in
			//		// one member of 'Key' after the other:
			//		hash_combine(seed, hash_value(kw));

			//		// Return the result.
			//		return seed;
			//	}
			//};

			class vectorVar {

			public:
                typedef boost::unordered_map<std::string, std::vector<VarBase*>, boost::hash<std::string>> varCont;

				vectorVar() {}
				~vectorVar();
				vectorVar(const vectorVar &other);
				vectorVar& operator= (const vectorVar &other);


				std::vector<VarBase*> getVar(const std::string& varname) const;
				void setVar(const std::string& varname, VarBase* value);
				void delVar(const std::string& varname);
				bool varExist(const std::string& key) const;
				void clear();
			private:
				varCont map_var;
			};

			/// clear a vector of Varbase pointer
			void clear(std::vector<VarBase*> vbase);

			/// deepcopy a vector of Varbase pointer
			std::vector<VarBase*> deepCopyVptr(const std::vector<VarBase*>& v);


			/// struct to store current method information
			struct methodContext {
				enum MethodInputType { Parsed, User };
				std::string method_name;
				std::vector<std::string>  method_input;
				std::vector<MethodInputType> input_type;
				void clear();
				std::vector<std::vector<VarBase*>> getInput(vectorVar& var) const;
			};

            struct MethodData {
                MethodData(const std::string& type, const methodContext& methcontext, const VId& vid, const vectorVar& curvar) :
                    objet_type(type), methodcontext(methcontext), curobjidpiper(vid), var(curvar) {}
                std::string objet_type;
                methodContext methodcontext;
                VId curobjidpiper;
                vectorVar var;
            };

			//// http://stackoverflow.com/questions/4548629/using-stringstream-instead-of-sscanf-to-parse-a-fixed-format-string
			//template<typename T>
			//struct FixedWidth {
			//	T& content;
			//	int size;
			//	FixedWidth(T& content, int size) : content(content), size(size) {}
			//	template<typename charT, typename traits>
			//	friend std::basic_istream<charT, traits>& operator >>(std::basic_istream<charT, traits>& in, FixedWidth<T>& x) {
			//		//std::string field;
			//		//in >> std::noskipws >> std::setw(x.size) >> field;
			//		//std::basic_stringstream<charT, traits> os(field);

			//		std::streamsize dig = x.size + 1;
			//		char c[250];
			//		in.get(c, dig);
			//		std::basic_stringstream<charT, traits> os(c);
			//		if (!(os >> x.content)) {
			//			in.setstate(std::ios_base::failbit);
			//		}

			//		//in.width(orig_w);
			//		return in;
			//	}
			//};

			//template<typename T>
			//FixedWidth<T> fixedwidth_read(T& content, int size) { return FixedWidth<T>(content, size); }

            ///fast string to int conversion
            //http://stackoverflow.com/questions/16826422/c-most-efficient-way-to-convert-string-to-int-faster-than-atoi

            int stringToUnsignedInt(const char *str);

            //void substrString(char* ret, const char *str, const size_t& lengthstr, const std::size_t& start, const std::size_t& length);

            void catchValues(std::string& ss, varCont& var, paramParseCont const& paramparse, catchParamCont const& catchparam);


            //template<class T>
            //void catchValue(std::string& ss, Var<T>* var, const ParseParam& pp, const std::string& varname);

            //template<>
            //void catchValue(std::string& ss, Var<std::string>* var, const ParseParam& pp, const std::string& varname);

            //template<>
            //void catchValue(std::string& ss, Var<unsigned int>* var, const ParseParam& pp, const std::string& varname);

            void applyUpdateObjectMethod(ParserContext* p);

            void updateValueCoord(std::string& str, std::stringstream& ss, std::vector<double>& coord, const ParseParam& pp);

			void updateValueinLineFixeFormat(std::string& str, std::stringstream& ss, std::vector<double>& coord, const ParseParam& pp);

			void updateValueinLineSeparatorFormat(std::string& str, std::stringstream& ss, std::vector<double>& coord, const ParseParam& pp);

			void applyObjectMethod(ParserContext* p);

            void applyObjectMethodSecond(ParserContext* p);

            void restoreContext(MethodData& methodata, ParserContext* p);

			template<typename T>
			static bool apply_getId(VId& vid, const methodContext& methodinfo, const vectorVar& localvar, FEModel* femodel, const std::string& kw);

			template<typename T>
			static bool apply_getId(VId& vid, const methodContext& methodinfo, const vectorVar& localvar, FEModel* femodel, const std::set<std::string>& kw);

			template<typename T>
			static std::vector<Id> apply_setId(const methodContext& methodinfo, vectorVar& localvar, FEModel* femodel, const std::string& kw);

			template<typename T>
			static std::vector<Id> apply_setId(const methodContext& methodinfo, vectorVar& localvar, FEModel* femodel, const std::set<std::string>& kwsource);

			template<typename PoliticMethod>
			static void applyMethod(const std::vector<Id>& id, const methodContext& methodinfo, vectorVar& localvar, FEModel* femodel);

			template<typename PoliticMethod>
			static void applyMethod(const  std::vector<Id>& id, const methodContext& methodinfo, vectorVar& localvar, const std::set<std::string>& kwsource, FEModel* femodel);



			template<typename T>
			struct apply_setName {
				static void  Apply(const Id id, const std::vector<VarBase*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct apply_setType {
				static void  Apply(const Id id, const std::vector<VarBase*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct apply_setPartFlag {
				static void  Apply(const Id id, const std::vector<VarBase*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct apply_setCoord {
				static void  Apply(const Id id, const std::vector<VarBase*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct apply_setElemDef {
				static void Apply(const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};

			template<typename T, typename Tadd>
			struct  apply_addInGroup {
				static void Apply(const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};


			template<typename T>
			struct  apply_setOrigin {
				static void Apply(const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};


			template<typename T>
			struct  apply_setFirstAxis {
				static void Apply(const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};

			template<typename T>
			struct  apply_setPlane {
				static void Apply(const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};

			template<typename T>
			struct  apply_setFirstDirection {
				static void Apply(const Id id, const std::vector<VarBase*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct  apply_setSecondDirection {
				static void Apply(const Id id, const std::vector<VarBase*>& vb, FEModel* femodel);
			};

			//template<typename T>
			//struct  apply_setFrame {
			//	static void Apply(const Id id, const std::vector<VarBase*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			//};


			template<typename T>
			struct  apply_setValue {
				static void Apply(const Id id, const std::vector<VarBase*>& vb, FEModel* femodel);
			};

            void keywordParseXml(tinyxml2::XMLElement* element, std::vector<std::string>& vkey, std::vector<std::vector<IdKey>>& vidkey);


		}//Parser
	}//hbm
}//piper
#include "ParserHelper.inl"
#endif
