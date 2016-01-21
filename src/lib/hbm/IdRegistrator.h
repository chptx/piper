#ifndef IDREGISTATOR__H
#define IDREGISTATOR__H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "xmlTools.h"
#include "types.h"

#include <iostream>
#include <string>
#include <unordered_map>
#include <boost/functional/hash.hpp>
#include <boost/unordered_map.hpp>
namespace piper {
	namespace hbm {
		namespace detail {
			/**
			* @brief The IdVendor defines an id by  pair <int,string> from FE format
			*
			* @author Erwan Jolivet @date 2015
			* \ingroup libhbm
			*/
			class IdVendor {

			public:
				IdVendor();
				IdVendor(const int& id);
				IdVendor(const std::string& idstr);
				IdVendor(const int& id, const std::string& idstr);

				bool operator <(const IdVendor& other) const;
				bool operator ==(const IdVendor& other) const;
				bool operator !=(const IdVendor& other) const;
				std::string infoId() const;

				std::string idstr;
				int id;

			};

			/**
			* @brief The IdFormat associate and IdVendor with a keyword
			*
			* @author Erwan Jolivet @date 2015
			* \ingroup libhbm
			*/
			class IdFormat {


			public:
				IdFormat();
				IdFormat(const std::string& k, const int& idv, const std::string& idstr = "none");
				IdFormat(const std::string& k, const std::string& idstr, const int& idv = -1);
				IdFormat(const std::string& k, const IdVendor& idv);

				bool operator <(const IdFormat& other) const;

				bool operator ==(const IdFormat& other) const;

				bool operator !=(const IdFormat& other) const;

				std::string infoId() const;

				std::string k;
				IdVendor idv;

			};


			struct IdFormatCompare {
				bool operator() (const IdFormat& first, const IdFormat& second) const{
					if (first < second) return true;
					else return false;
				}
			};




			struct KwHasher
			{
				std::size_t operator()(const std::string& kw) const
				{
					using boost::hash_value;
					using boost::hash_combine;

					// Start with a hash value of 0    .
					std::size_t seed = 0;

					// Modify 'seed' by XORing and bit-shifting in
					// one member of 'Key' after the other:
					hash_combine(seed, hash_value(kw));

					// Return the result.
					return seed;
				}
			};

			struct IdVendorHasher
			{
				std::size_t operator()(const IdVendor& idv) const
				{
					using boost::hash_value;
					using boost::hash_combine;

					// Start with a hash value of 0    .
					std::size_t seed = 0;

					// Modify 'seed' by XORing and bit-shifting in
					// one member of 'Key' after the other:
					hash_combine(seed, hash_value(idv.id));
					hash_combine(seed, hash_value(idv.idstr));

					// Return the result.
					return seed;
				}
			};

		}

		/**
		* @brief The IdRegistrator register a piper Id with an IdFormat
		*
		* @author Erwan Jolivet @date 2015
		* \ingroup libhbm
		*/
		namespace parser {
			class Associationparameter;
		}


		template <typename T, typename TT>
		class HBM_EXPORT IdRegistrator {

			friend class FEModel;
			friend class piper::hbm::parser::Associationparameter; //\todo erwan: bad design....
			typedef boost::unordered_map<detail::IdVendor, TT*, detail::IdVendorHasher> map_idv;
			typedef boost::unordered_map<std::string, map_idv, detail::KwHasher> map_kw;
			//typedef std::unordered_map<int, detail::IdFormat> map_id;


		public:
			IdRegistrator() {}
            ~IdRegistrator() {}




		private:
			map_kw m_registered;
			//map_id m_map_id_idf;
			std::string infoIds() const;
			std::string infoId(Id const& id) const;

			void clear();

			/// serialize register id
			void serializeIdXml(tinyxml2::XMLElement* element);
			/// serialize  register only ids in vid
			void parseIdXml(tinyxml2::XMLElement* element, VId& vid, std::vector<detail::IdFormat>& vidf);

			/// register a id component associated with Key (can be a module, a FE keyword...)
			void registerId(TT* idcomp, const std::string& key);
			/// register a id component associated with Key (can be a module, a FE keyword...), a integer Id and a string name
			void registerId(TT* idcomp, const std::string& key, const int& id, const std::string& idstr = "none");
			/// register a id component associated with Key (can be a module, a FE keyword...), a integer Id and a string name
			void registerId(TT* idcomp, const std::string& key, const std::string& idstr, const Id& id = -1);
			void registerId(TT* idcomp, detail::IdFormat& idf);

			TT* get(const detail::IdFormat& idf);
			TT* get(const std::string& key, const Id& id, const std::string& idstr = "none");
			TT* get(const std::string& key, const std::string& idstr, const Id& id = -1);

			const TT* get(const detail::IdFormat& idf) const;
			const TT* get(const std::string& key, const Id& id, const std::string& idstr = "none") const;
			const TT* get(const std::string& key, const std::string& idstr, const Id& id = -1) const;

			VId getIdfromIdFormat( const std::string& key);
			bool getIdfromIdFormat(Id& idpiper, const detail::IdFormat& idf);
			bool getIdfromIdFormat(Id& idpiper, const std::string& key, const int& id, const std::string& idstr = "none");
			bool getIdfromIdFormat(Id& idpiper, const std::string& key, const std::string& idstr, const Id& id = -1);

			VId getIdfromIdFormat( const std::string& key) const;
			bool getIdfromIdFormat(Id& idpiper, const detail::IdFormat& idf) const;
			bool getIdfromIdFormat(Id& idpiper, const std::string& key, const int& id, const std::string& idstr = "none") const;
			bool getIdfromIdFormat(Id& idpiper, const std::string& key, const std::string& idstr, const Id& id = -1) const;

            void getId_FE(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const;
            void getId_FE(const Id& idpiper, std::string& key, std::string& idstr, Id& id) const;

			void unregisteredId(const std::vector<Id>& vid);
			void unregisteredId(const Id& vid);

			void registerIdf(const detail::IdFormat& idf, TT* id);

		};

	}
}
#endif
