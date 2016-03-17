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



            ///fast string to int conversion
            //http://stackoverflow.com/questions/16826422/c-most-efficient-way-to-convert-string-to-int-faster-than-atoi
            unsigned int stringToUnsignedInt(const char *str);

            class ParserContext;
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

            enum Type{ UNDEF, UIpos, UI, F, C };

            /// struct to store parse parameter for a variable
            class ParseParam {
            private:
                std::vector<bool> isParsed;
            public:
                ParseParam();
                ParseParam(Type type,
                    int offset,
                    int length,
                    std::string const& sep,
                    unsigned int repeat,
                    unsigned int offrepeat,
                    std::string const& defaultstr,
                    bool hasDefault);

                Type m_type;
                unsigned int m_offset;
                int m_length;
                std::string m_sep;
                unsigned int m_repeat;
                unsigned int m_offrepeat;
                std::string m_default;
                bool hasDefault;
            };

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
            typedef std::vector<catchParam> catchParamCont;


            class varInterface{
            public:
                virtual ~varInterface() {}
                template<class T> void get(T& var, const int& n)const;
                template<class T> void get(std::vector<T>&)const;
                virtual size_t size() { return 0; };
                template<class T, class U> void setValue(U const& value);
                template<class T, class U> void setValue(std::vector<U> const& value);
                virtual void convertIdKey(std::vector<IdKey>& idv) const{};
                virtual void reserve(size_t const& n) {};
                virtual varInterface* clone() const = 0;
            };

            template<typename T>
            class VarBase : public varInterface {
            public:
                VarBase() {}
                ~VarBase() {}
                VarBase(const VarBase &other) = default;
                VarBase& operator= (const VarBase &other) = default;
                void reserve(size_t const& n);
                void get(T& var, const int& n) const;
                void get(std::vector<T>& var) const;
                size_t size() const;
                void setValue(T const& value);
                void setValue(std::vector<T> const& value);
                void convertIdKey(std::vector<IdKey>& idv) const;
                varInterface* clone() const;
            private:
                std::vector<T> m_var;

            };

            template<class T> void varInterface::get(T& var, const int& n) const {
                return dynamic_cast<const VarBase<T>&>(*this).get(var, n);
            }
            template<class T> void varInterface::get(std::vector<T>& var) const {
                return dynamic_cast<const VarBase<T>&>(*this).get(var);
            }
            template<class T, class U> void varInterface::setValue(const U& value) {
                return dynamic_cast<VarBase<T>&>(*this).setValue(value);
            }
            template<class T, class U> void varInterface::setValue(const std::vector<U>& value) {
                return dynamic_cast<VarBase<T>&>(*this).setValue(value);
            }

            class var {
            public:
                var() : myinterface(nullptr) {}
                explicit var(Type const& type, unsigned int const& value);
                explicit var(Type const& type, double const& value);
                explicit var(Type const& type, std::string const& value);
                explicit var(Type const& type, std::vector<unsigned int> const& value);
                explicit var(Type const& type, std::vector<double> const& value);
                explicit var(Type const& type, std::vector<std::string> const& value);
                explicit var(Type const& type);
                ~var();
                // prevent copy
                var(const var &other) = delete;
                var& operator= (const var &other) = delete;
                //
                template<typename T> 
                void get(T& var, const int& n) const;
                template<typename T>
                void get(std::vector<T>& var) const;
                size_t size() const;
                template<typename T>
                void pushValue(T const& value);
                void convertIdKey(std::vector<IdKey>& idv) const;
                void reserve(size_t const& n);
            private:
                varInterface* myinterface;
            };

            class vectorVar {
            public:
                vectorVar();
                template<typename T> explicit vectorVar(Type const& type, T const& value);
                template<typename T> explicit vectorVar(Type const& type, std::vector<T> const& value);
                vectorVar(ParseParam const& parseparam);
                vectorVar(Type& type);
                ~vectorVar();

                //  prevent copy
                vectorVar(const vectorVar &other) = delete;
                vectorVar& operator= (const vectorVar &other) = delete;

                void initVar(ParseParam const& parseparam);
                void initVar(Type& type);
                void pushValue(std::string const& varname, const char *str);
                void clearVar();
                size_t size() const;
                var const* getLast() const;
                var* get(size_t const& n) const;
                ParseParam const& getParseParam() const;
                template<typename T>
                void setValue(T const& value);
                template<typename T>
                void setValue(Type type, std::vector<T> const& value);

                typedef std::vector<var*>::iterator iterator;
                typedef std::vector<var*>::const_iterator const_iterator;

                iterator begin();
                const_iterator begin() const;
                iterator end();
                const_iterator end() const;


            private:
                Type m_type;
                ParseParam m_param;
                std::vector<var*> m_var;

            };

            class localVar {
                //typedef boost::unordered_map<std::string, vectorVar, boost::hash<std::string>> varCont;
                typedef std::unordered_map<std::string, vectorVar*> varCont;

            public:
                localVar();
                ~localVar();
                // prevent copy
                localVar(const localVar &other) = delete;
                localVar& operator= (const localVar &other) = delete;

                void clear();
                void clearVar(const std::string& varname);
                template<typename T>
                void getLastValue(T& output, const std::string& varname) const;
                template<typename T>
                void getLastValue(std::vector<T>& output, const std::string& varname) const;
                template<typename T>
                void setVar(const std::string& varname, T const& value);
                template<typename T>
                void setVar(const std::string& varname, Type type, std::vector<T> const& value);
                void initVar(const std::string& varname, ParseParam const& parseparam);
                void initVar(const std::string& varname, Type type);
                void pushValue(std::string const& varname, const char *str);
                void catchValues(std::string& ss, paramParseCont const& paramparse, catchParamCont const& catchparam);
                vectorVar const* getVar(std::string const& varname) const;
            private:
                varCont map_var;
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

			/// struct to store current method information
			struct methodContext {
				enum MethodInputType { Parsed, User };
				std::string method_name;
				std::vector<std::string>  method_input;
				std::vector<MethodInputType> input_type;
                size_t getNumberInputs() const { return method_input.size(); }
				void clear();
                vectorVar const* getInput(localVar& var, size_t const&) const;
			};

            void updateValueCoord(std::string& str, std::stringstream& ss, std::vector<double>& coord, const ParseParam& pp);

			void updateValueinLineFixeFormat(std::string& str, std::stringstream& ss, std::vector<double>& coord, const ParseParam& pp);

			void updateValueinLineSeparatorFormat(std::string& str, std::stringstream& ss, std::vector<double>& coord, const ParseParam& pp);

			template<typename T>
            static bool apply_getId(VId& vid, const methodContext& methodinfo, const localVar& localvar, FEModel* femodel, const std::string& kw);

			template<typename T>
            static bool apply_getId(VId& vid, const methodContext& methodinfo, const localVar& localvar, FEModel* femodel, const std::set<std::string>& kw);

			template<typename T>
            static std::vector<Id> apply_setId(const methodContext& methodinfo, localVar& localvar, FEModel* femodel, const std::string& kw);

			template<typename T>
            static std::vector<Id> apply_setId(const methodContext& methodinfo, localVar& localvar, FEModel* femodel, const std::set<std::string>& kwsource);

			template<typename PoliticMethod>
            static void applyMethod(const std::vector<Id>& id, const methodContext& methodinfo, localVar& localvar, FEModel* femodel);

			template<typename PoliticMethod>
            static void applyMethod(const  std::vector<Id>& id, const methodContext& methodinfo, localVar& localvar, const std::set<std::string>& kwsource, FEModel* femodel);



			template<typename T>
			struct apply_setName {
                static void  Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct apply_setType {
                static void  Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct apply_setPartFlag {
                static void  Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct apply_setCoord {
                static void  Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct apply_setElemDef {
                static void Apply(const Id id, const std::vector<var*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};

			template<typename T, typename Tadd>
			struct  apply_addInGroup {
                static void Apply(const Id id, const std::vector<var*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};


			template<typename T>
			struct  apply_setOrigin {
                static void Apply(const Id id, const std::vector<var*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};


			template<typename T>
			struct  apply_setFirstAxis {
                static void Apply(const Id id, const std::vector<var*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};

			template<typename T>
			struct  apply_setPlane {
                static void Apply(const Id id, const std::vector<var*>& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			};

			template<typename T>
			struct  apply_setFirstDirection {
                static void Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel);
			};

			template<typename T>
			struct  apply_setSecondDirection {
                static void Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel);
			};

			//template<typename T>
			//struct  apply_setFrame {
			//	static void Apply(const Id id, const vectorVar& vb, const std::set<std::string>& kwsource, FEModel* femodel);
			//};


			template<typename T>
			struct  apply_setValue {
                static void Apply(const Id id, const std::vector<var*>& vb, FEModel* femodel);
			};

            void keywordParseXml(tinyxml2::XMLElement* element, std::vector<std::string>& vkey, std::vector<std::vector<IdKey>>& vidkey);


		}//Parser
	}//hbm
}//piper
#include "ParserHelper.inl"
#endif
