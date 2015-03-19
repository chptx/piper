#ifndef MESHCOMPONENT__H
#define MESHCOMPONENT__H


#include "IMeshComponent.h"


#include<iostream>

namespace piper { 
	namespace hbm {

		class FEModel;

		class IdVendor {
		public:
			IdVendor(): idstr("none"), id(-1) {};
			IdVendor ( const unsigned int& id): idstr("none"), id(id) {}
			IdVendor ( const std::string& idstr): idstr(idstr), id(-1) {}


			const bool operator <(const IdVendor& other) const {
				if (idstr.compare(other.idstr)==0)
					return id<other.id;
				return idstr.compare(other.idstr)<0;
			}
			int m_id() const {return id;};
			std::string m_idstr() const {return idstr;};
		protected:
			std::string idstr;
			int id;

		};

		struct IdVendorCompare {
			bool operator() (const IdVendor& first, const IdVendor& second){
				if(first < second) return true;
				else return false;
			}
		};


		class IdFormat: public IdVendor {
		public:
			IdFormat():IdVendor () {};
			IdFormat (const std::string& k, const unsigned int& id): IdVendor(id), k(k) {}
			IdFormat (const std::string& k, const std::string& idstr): IdVendor(idstr), k(k) {}

			const bool operator <(const IdFormat& other) const {
				if (k.compare(other.k)==0)
					return IdVendor::operator<( other);
				return k.compare(other.k)<0;
			}
			std::string m_k() const {return k;};
		protected:
			std::string k;
		};


		struct IdFormatCompare {
			bool operator() (const IdFormat& first, const IdFormat& second){
				if(first < second) return true;
				else return false;
			}
		};


		template <typename T>
		class IdGenerator {
			static unsigned cs_count_;
			static std::map<IdFormat, unsigned int, IdFormatCompare> m_map_idf_id;
			static std::map<unsigned int, IdFormat> m_map_id_idf;
		public:
			IdGenerator( const std::string& k, const unsigned int& id) {
				++cs_count_;
				// register idFormat
				IdFormat idf(k, id);
				registerIdf( idf, count());
			}
			IdGenerator( const std::string& k, const std::string& id) {
				++cs_count_;
				// register idFormat
				IdFormat idf(k, id);
				registerIdf( idf, count());
			}
			IdGenerator() {
				//++cs_count_; 
			}
			IdGenerator( IdGenerator const& other) {
				//++cs_count_; 
			}
			static void registerIdf( const IdFormat& idf, const unsigned int& id) {
				m_map_idf_id[idf] = id;
				m_map_id_idf[m_map_idf_id[idf]] = idf;
			}
			virtual ~IdGenerator() {
				int t = 1 ;
			
			}

			static unsigned int count() { return cs_count_; }
			static IdFormat getIdFormat(const unsigned int& id) {return m_map_id_idf[id];}
			static unsigned int getIdfromIdFormat( const IdFormat& idf) {
				if ( !isRegisteredIdFormat( idf)) {
					++cs_count_;
					registerIdf( idf, count());
				}
				return m_map_idf_id[idf];
			}
			static unsigned int getIdfromIdFormat( const std::string& key, const unsigned int& id) {
				return getIdfromIdFormat( IdFormat( key, id)); 
			}
			static unsigned int getIdfromIdFormat( const std::string& key, const std::string& name) {
				return getIdfromIdFormat( IdFormat( key, name)); 
			}
			static std::vector<unsigned int> getIdfromIdFormat( const std::string& key);

			//void printIdf( const unsigned int& id) const {
			//	std::cout << " IdFormat= ";
			//	m_map_id_idf[id].print();
			//	std::cout << std::endl;					
			//}

			bool static isRegisteredIdFormat( const IdFormat& idf) {
				return m_map_idf_id.find(idf)!=m_map_idf_id.end();
			}
			bool static isRegisteredIdFormat( const std::string& key, const unsigned int& id) {
				return IdGenerator<T>::isRegisteredIdFormat( IdFormat( key, id));
			}
			bool static isRegisteredIdFormat( const std::string& key, const std::string& name) {
				return IdGenerator<T>::isRegisteredIdFormat( IdFormat( key, name));
			}
			static bool isValidId(const unsigned int& id) {
				return m_map_id_idf.find(id)!=m_map_id_idf.end();
			}
		};

		template <typename T>
		unsigned int IdGenerator<T>::cs_count_ =-1;
		template <typename T>
		std::map<IdFormat, unsigned int, IdFormatCompare > IdGenerator<T>::m_map_idf_id;
		template <typename T>
		std::map<unsigned int, IdFormat> IdGenerator<T>::m_map_id_idf;



		template< typename Tdef>
		class MeshComponent: public IBase, public IMeshComponent, public IMeshComponentIO {
		public:
			// ------------- constructor --------------
			MeshComponent(): m_id(0) {};
			explicit MeshComponent(const Id id): m_id(id) {};
			// ------------- interface --------------
			//virtual void print() const;
			virtual void convId( std::map<Id,Id>& map_id) {};
			//TOFIX: determine defaut behavior here but problem on cyclic inclusion with template implementation in inl file of h
			//virtual void set(Mesh* mesh) {
			//	mesh->set( *this);
			//}; 
			//virtual void read(IReader* reader, Mesh* mesh) {
			//	reader->read(this);
			//	this->set( mesh);
			//}; //TOFIX: determine defaut behavior here
			// ------------- uitilities Id --------------
			const Id& getId() const {return m_id;};
			Id& getId() {return m_id;};
			void setId( const Id& id) {m_id=id;};
			// ------------- utilities --------------
			// ------------- uitilities Def --------------
			Tdef& get() {return m_def;};
			const Tdef& get() const {return m_def;};
			void set( const Tdef& def) {m_def=def;};
			size_t size() const {return m_def.size();}
		protected:
			Id m_id;
			Tdef m_def;

		};



	}
}

#include "MeshComponent.inl"
#endif

