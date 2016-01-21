#ifndef MESH__H
#define MESH__H


#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include <iostream>
#include <map>
#include <array>
#include <string>
#include <set>

#include "MeshDefState.h"
#include "Node.h"
#include "Element.h"
#include "Group.h"
#include "Frame.h"
#include "FEModelParameter.h"
#include "IdRegistrator.h"
#include "types.h"
#include "Metadata.h"
#include "target.h"

namespace piper {
	namespace hbm {
		namespace parser {
			class ParserModelFile;
			class Associationparameter;
		}
		//class ModelWriter;
		//class ModelReader;
        class vtkUnstructuredGridPIPER;
        enum class FE_FORMAT{ UNDEFINED = 0, LS_DYNA, SIZE }; // SIZE must be the last element

        const std::array<std::string,2> FE_FORMAT_str={"undefined", "lsdyna"};


        /**
         * @brief The FEmodel class stores a Finite Element
         * It is composed of nodes, elements and groups.
         *
         * @author Erwan Jolivet @date 2015
         * \ingroup libhbm
         */
        class HBM_EXPORT FEModel {

			friend class MeshDefNID;
			friend class MeshDefINDEX;
			friend class parser::Associationparameter; //\todo erwan: bad design....
            friend vtkUnstructuredGridPIPER;




		public:
			// ------------- Constructor --------------
            FEModel() : m_meshdefnid(MeshDefNID()), m_meshdefindex(MeshDefINDEX()), m_meshdefstate(&m_meshdefnid), m_isFEmodel(false) {}
			// ------------- Copy-constructor --------------

			// ------------- Assignment operator --------------

			// ------------- Destructor --------------
			~FEModel();
	
			/** @brief get a pointer to a model component of type T identified its piper id
			*
			*/
			template< typename T>
            T* get(const Id& id) {assert(sizeof(T) == 0);}
			/** @brief get a pointer to a model component of type T identified by a string key, and int id and string id (optional)
			*
			*/
			template< typename T>
			T* get(const std::string& key, const Id& id, const std::string& idstr="none");
			/** @brief get a pointer to a model component of type T identified by a string key, and string id and int id (optional)
			*
			*/
			template< typename T>
			T* get(const std::string& key, const std::string& idstr, const Id& id=-1);
			/** @brief get a const pointer to a model component of type T identified its id
			*
			*/
			template< typename T>
            const T* get(const Id& id) const {assert(sizeof(T) == 0);}
			/** @brief get a const pointer to a model component of type T identified by a string key, and int id and string id (optional)
			*
			*/
			template< typename T>
			const T* get(const std::string& key, const Id& id, const std::string& idstr="none") const;
			/** @brief get a const pointer to a model component of type T identified by a string key and string id and int id (optional)
			*
			*/
			template< typename T>
			const T* get(const std::string& key, const std::string& idstr, const Id& id=-1) const;
			/** @brief get piper id of a model component of type T from  a string key and int id and string id (optional)
			*
			*  \return true if (key, id, idstr) is registered and a model component of type T exists
			*/
			template< typename T>
			bool getCorrespondingId(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr = "none") const;
			/** @brief get piper id of a model component of type T from  a string key and string id and int id (optional)
			*
			*  \return true if (key, id, idstr) is registered and a model component of type T exists
			*/
			template< typename T>
			bool getCorrespondingId(Id& idcomp, const std::string& key, const std::string& idstr, const Id& id = -1) const;
			/** @brief check if a model component of type T identified by piper id exists
			*
			*  \return true if exists
			*/
			template< typename T>
            bool idExist(const Id& id) const {assert(sizeof(T) == 0);}
			/** @brief check if a model component of type T identified by a string key, and int id and string id (optional)
			*
			*  \return true if exists
			*/
			template< typename T>
			bool idExist(const std::string& key, const Id& id, const std::string& idstr="none") const;
			/** @brief check if a model component of type T identified by a string key, aand string id and int id (optional)
			*
			*  \return true if exists
			*/
			template< typename T>
			bool idExist(const std::string& key, const std::string& idstr, const Id& id=-1) const;
			/** @brief defines a FE Id information for a component of type T identifed by its id 
			*
			*  \return string with id information
			*/
			template< typename T>
            void getInfoId(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const { assert(sizeof(T) == 0); }
            /** @brief defines a string withh all id information for a model component of type T
            *
            *  \return string with id information
            */
            template< typename T>
            std::string infoId(const Id& id) const { assert(sizeof(T) == 0); }
            /** @brief set a model component of type T without registration
			*
			*/
			template< typename T>
			void set(T* component) {assert(sizeof(T) == 0);};
			/** @brief set a model component of type T with registration using a key
			*
			*/
			template< typename T>
            void registerComponent(T* component, const std::string& key) { assert(sizeof(T) == 0); }
			/** @brief set a model component of type T with registration using a key and int id and string id (optional)
			*
			*/
			template< typename T>
            void registerComponent(T* component, const std::string& key, const int& id, const std::string& idstr = "none") { assert(sizeof(T) == 0); }
			/** @brief set a model component of type T with registration using a key and string id and int id (optional)
			*
			*/
			template< typename T>
			void registerComponent(T* component, const std::string& key, const std::string& idstr, const Id& id = -1);

			//
			/** @brief delete a model component of type T and unregistred it if it is necessary
			*
			*/
			template< typename T>
            void deleteComponent( const Id& id) { assert(sizeof(T) == 0); }
            /** @brief returning the current meshdef type used by FEModel
            *
            */
            MeshDefType getMeshDefType();
            /** @brief : returns true is FEmodel is generated after parseing of FE files
            *
            */  
            bool isFEmodel() const { return m_isFEmodel; }
			// ------------- Utilities: Nodes -------------
			std::vector< Id> getListNid() const;
			void delNode(const std::vector<Id>& vnid);
			void delNode(const Id nid);
			// ------------- Utilities: Node -------------
			std::size_t getNbNode() const {return m_nodes.size();}
			const Nodes& getNodes() const {return m_nodes;}
			Nodes& getNodes() {return m_nodes;}
			bool hasNode(const Id& id) const;
            Node const& getNode(const Id& id) const;
            Node& getNode(const Id& id);
            /** @brief : returns the max node id (piper or vendor) currently used in FEModel. 
            *
            * the max node id is relative to the id definition mode set by setMeshDef_TYPE
            */
            Id getMaxNodeId();
			// ------------- Utilities: Elements3D -------------
			std::size_t getNbElement3D() const {return m_elem3D.size();}
			const Elements3D& getElements3D() const {return m_elem3D;}
            Element3D const& getElement3D(const Id& id) const;
			// ------------- Utilities: Elements2D -------------
			std::size_t getNbElement2D() const { return m_elem2D.size(); }
			const Elements2D& getElements2D() const {return m_elem2D;}
            Element2D const& getElement2D(const Id& id) const;
			// ------------- Utilities: Elements1D -------------
			std::size_t getNbElement1D() const { return m_elem1D.size(); }
			const Elements1D& getElements1D() const {return m_elem1D;}
            Element1D const& getElement1D(const Id& id) const;
			// ------------- Utilities: Groups -------------
			void cleanEmptyGroups();
			// ------------- Utilities: GroupElements3D -------------
			std::size_t getNbGroupElements3D() const { return m_gelem3d.size(); }
			const ContGroupElements3D& getGroupElements3D() const {return m_gelem3d;}
			GroupElements3D const& getGroupElements3D(const Id& id) const;
			// ------------- Utilities: GroupElements2D -------------
			std::size_t getNbGroupElements2D() const { return m_gelem2d.size(); }
			const ContGroupElements2D& getGroupElements2D() const {return m_gelem2d;}
			GroupElements2D const& getGroupElements2D(const Id& id) const;
			GroupElements2D& getGroupElements2D(const Id& id);
			// ------------- Utilities: GroupElements1D -------------
			std::size_t getNbGroupElements1D() const { return m_gelem1d.size(); }
			const ContGroupElements1D& getGroupElements1D() const {return m_gelem1d;}
			GroupElements1D const& getGroupElements1D(const Id& id) const;
			// ------------- Utilities: GroupGroups -------------
			std::size_t getNbGroupGroups() const { return m_ggroup.size(); }
			const ContGroupGroups& getGroupGroups() const {return m_ggroup;}
			GroupGroups const& getGroupGroups(const Id& id) const;
			// ------------- Utilities: GroupNode -------------
			std::size_t getNbGroupNode() const { return m_gnodes.size(); }
			const ContGroupNodes& getGroupNodes() const {return m_gnodes;}
			GroupNode const& getGroupNode(const Id& id) const;
			// ------------- Utilities: Frames -------------
			std::size_t getNbFrames() const { return m_frames.size(); }
			const Frames& getFrames() const {return m_frames;}
			Frame const& getFrame(const Id& id) const;
			void normalizedFrame( std::string const& unit);
			void restoreFrame();
			// ------------- Utilities: Parameters -------------
			std::size_t getNbParameters() const { return m_parameters.size(); }
			const FEModelParameters& getParameters() const {return m_parameters;}
			FEModelParameter const& getFEModelParameter(const Id& id) const;
			void setParametersValue( const Id& id, std::string const& name, std::vector<double>const& value);
			void setParameters( const FEModelParameters& p) {
				m_parameters.clear();
				m_parameters=p;};
			/*!
			* \brief Get orientation of the frame identified by its id
			* \param id, id of the frame
			* \return a quaternion
			*/
			Eigen::Quaternion<double> getFrameOrientation( const Id& id) const; 
			/*!
			*  \brief Get origin of the frame
			* \param id, id of the frame
			* \return coordinates of the origin of the frame identified by its id
			*/
			const Coord& getFrameOrigin( const Id& id) const; 
			// ------------- Utilities: Writer/Reader -------------
			/*!
			*  \brief write mesh component of model (nodes and elements) in a VTK fomat 
			* \param filemesh, full path and name of the VTK file
			*/
			void writeModel(const std::string& filemesh);
			/*!
			*  \brief write non mesh component of model (frame, group,..) that are not compatible with VTK fomat in metadata file
			* \param filemetadata, full path and name of the metadata file
			*/
			void writeModelMetadata(const std::string& filemetadata);
			/*!
			*  \brief read mesh component of model (nodes and elements) in a VTK fomat 
			* \param filemesh, full path and name of the VTK file
			*/
			void readModel(const std::string& file);
			/*!
			*  \brief read non mesh component of model (frame, group,..) that are not compatible with VTK fomat in metadata file
			* \param filemetadata, full path and name of the metadata file
			*/
			void readModelMetadata(const std::string& filemetadata);
			// ------------- Interface -------------
			virtual void convMeshDef( std::map<Id,Id>& map_id);
            /// clear the model: nodes, elements,...
            void clear();

			/*!
			*  \brief parse hbm files using information in metdata
			*
			*  \param formatrulesFile:  
			*  \param modelrulesFile:  
			*  \param sourceModelFile:  
			*
			*/
			void parseMesh( Metadata& metadata);

			/*!
			*  \brief parse hbm files using information in metdata
			*
			*  \param formatrulesFile:  
			*  \param modelrulesFile:  
			*  \param sourceModelFile:  
			*
			*/
			void parseMesh( std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, bool whole=true);
			/*!
			*  \brief parse hbm files
			*
			*  \param p:  model file parser
			*  \param filename:  string of hbm model file location
			*  \param whole:  false->only mesh component (nodes and elements), true->all declared component in rule file
			*
			*/
			void parse( parser::ParserModelFile* p, const std::string filename, bool whole=true);

			/*!
			*  \brief update hbm files using information in metdata
			*
			*  \param metadata of hbm
			*  \param targetdirectory:  patho to target directory to write updated model files
			*  \param msg:  string to add at the top of the file as comment
			*
			*/
			void update(const Metadata& metadata, const std::string& targetdirectory, std::vector<std::string> const& msg);

			/*!
			*  \brief update hbm files using information in metdata
			*
			*  \param metadata of hbm
			*  \param targetdirectory:  patho to target directory to write updated model files
			*
			*/
			void update(const Metadata& metadata, const std::string& targetdirectory);

			/*!
			*  \brief fill medata using information in parser rule (waiting medata module)
			*
			*  \param p:  model file parser
			*  \param metadata:  metadata of hbm
			*
			*/
			void fillMetadata(parser::ParserModelFile* p, Metadata& metadata);

			/*!
			*  \brief update hbm files (only nodes coordinates are updated)
			*
			*  \param p:  model file parser
			*  \param filename:  string of hbm model file location
			*  \param targetdirectory:  patho to target directory to write updated model files
			*  \param msg:  string to add at the top of the file as comment
			*
			*/
			void update(parser::ParserModelFile* p, const std::string& filename, const std::string& targetdirectory, std::vector<std::string> const& msg);
			/*!
			*  \brief update hbm files (only nodes coordinates are updated)
			*
			*  \param p:  model file parser
			*  \param filename:  string of hbm model file location
			*  \param targetdirectory:  patho to target directory to write updated model files
			*
			*/
			void update(parser::ParserModelFile* p, const std::string& filename, const std::string& targetdirectory);

			void updateFEModelParameters(Metadata::HbmParameterCont const& hbmparameter);
			void restoreFEModelParameters(Metadata::HbmParameterCont const& hbmparameter);

            void setMeshDef_NID();
            void setMeshDef_INDEX();
        
            VId freenodes() const;

        private:

			void setMeshDef_type(const MeshDefType meshdeftype);
			template<class contT, class T>
			static void setComponent(contT* container, T* component);

		private:
			// ------------- private member --------------
			MeshDefNID m_meshdefnid;
			MeshDefINDEX m_meshdefindex;
			MeshDefState* m_meshdefstate;

            bool m_isFEmodel; // flag: true = femodel generated from FE file parsing

			std::map< Id, Id> m_map_restorenid;

			/// container for group of node components
			ContGroupNodes m_gnodes;
			/// container for group of 3D element components
			ContGroupElements3D m_gelem3d;
			/// container for group of 2D element components
			ContGroupElements2D m_gelem2d;
			/// container for group of 1D element components
			ContGroupElements1D m_gelem1d;
			/// container for group of group components
			ContGroupGroups		m_ggroup;

			/// container for node components
			Nodes m_nodes;
			/// container for 3D element components
			Elements3D m_elem3D;
			/// container for 2D element components
			Elements2D m_elem2D;
			/// container for 1D element components
			Elements1D m_elem1D;
			/// container for Frame components
			Frames m_frames;
			/// container for Model parameter components
			FEModelParameters m_parameters;

			/// pointer to ModelWriter and ModelReader
			//ModelWriter* modelwriter;
			//ModelReader* modelreader;

<<<<<<< HEAD
			IdRegistrator<Node, Node > m_registorNode;
			IdRegistrator<Element1D, Element1D> m_registorElement1D;
			IdRegistrator<Element2D, Element2D> m_registorElement2D;
			IdRegistrator<Element3D, Element3D> m_registorElement3D;
			IdRegistrator<GroupId,GroupNode> m_registorGroupNode;
			IdRegistrator<GroupId, GroupElements1D> m_registorGroupE1D;
			IdRegistrator<GroupId, GroupElements2D> m_registorGroupE2D;
			IdRegistrator<GroupId, GroupElements3D> m_registorGroupE3D;
			IdRegistrator<GroupId, GroupGroups> m_registorGroupGroup;
			IdRegistrator<Frame, Frame> m_registorFrame;
			IdRegistrator<FEModelParameter, FEModelParameter> m_registorModelparameter;


=======
			IdRegistrator<Node> m_registorNode;
			IdRegistrator<Element1D> m_registorElement1D;
			IdRegistrator<Element2D> m_registorElement2D;
			IdRegistrator<Element3D> m_registorElement3D;
			IdRegistrator<GroupId> m_registorGroup;
			IdRegistrator<Frame> m_registorFrame;
			IdRegistrator<FEModelParameter> m_registorModelparameter;
			
>>>>>>> master
	};


        template< > HBM_EXPORT void FEModel::set<Node>( Node* node);
		template< > HBM_EXPORT void FEModel::set<Element3D>( Element3D* element);
		template< >	HBM_EXPORT void FEModel::set<Element2D>( Element2D* element);
		template< >	HBM_EXPORT void FEModel::set<Element1D>( Element1D* element);
		template< >	HBM_EXPORT void FEModel::set<Frame>( Frame* element);
		template< >	HBM_EXPORT void FEModel::set<GroupNode>(GroupNode* gnode);
		template< >	HBM_EXPORT void FEModel::set<GroupElements1D>(GroupElements1D* gelem);
		template< >	HBM_EXPORT void FEModel::set<GroupElements2D>( GroupElements2D* gelem);
		template< >	HBM_EXPORT void FEModel::set<GroupElements3D>( GroupElements3D* gelem);
		template< >	HBM_EXPORT void FEModel::set<GroupGroups>( GroupGroups* gelem);
		template< >	HBM_EXPORT void FEModel::set<FEModelParameter>( FEModelParameter* param);

		template< > HBM_EXPORT void FEModel::registerComponent<Node>(Node* node, const std::string& key, const int& id, const std::string& idstr);
		template< > HBM_EXPORT void FEModel::registerComponent<Element3D>(Element3D* element, const std::string& key, const int& id, const std::string& idstr);
		template< >	HBM_EXPORT void FEModel::registerComponent<Element2D>(Element2D* element, const std::string& key, const int& id, const std::string& idstr);
		template< >	HBM_EXPORT void FEModel::registerComponent<Element1D>(Element1D* element, const std::string& key, const int& id, const std::string& idstr);
		template< >	HBM_EXPORT void FEModel::registerComponent<Frame>(Frame* frame, const std::string& key, const int& id, const std::string& idstr);
		template< >	HBM_EXPORT void FEModel::registerComponent<GroupNode>(GroupNode* gnode, const std::string& key, const int& id, const std::string& idstr);
		template< >	HBM_EXPORT void FEModel::registerComponent<GroupElements1D>(GroupElements1D* gelem, const std::string& key, const int& id, const std::string& idstr);
		template< >	HBM_EXPORT void FEModel::registerComponent<GroupElements2D>(GroupElements2D* gelem, const std::string& key, const int& id, const std::string& idstr);
		template< >	HBM_EXPORT void FEModel::registerComponent<GroupElements3D>(GroupElements3D* gelem, const std::string& key, const int& id, const std::string& idstr);
		template< >	HBM_EXPORT void FEModel::registerComponent<GroupGroups>(GroupGroups* gelem, const std::string& key, const int& id, const std::string& idstr);
		template< >	HBM_EXPORT void FEModel::registerComponent<FEModelParameter>(FEModelParameter* param, const std::string& key, const int& id, const std::string& idstr);
	
		template< > HBM_EXPORT void FEModel::registerComponent<Node>(Node* node, const std::string& key);
		template< > HBM_EXPORT void FEModel::registerComponent<Element3D>(Element3D* element, const std::string& key);
		template< >	HBM_EXPORT void FEModel::registerComponent<Element2D>(Element2D* element, const std::string& key);
		template< >	HBM_EXPORT void FEModel::registerComponent<Element1D>(Element1D* element, const std::string& key);
		template< >	HBM_EXPORT void FEModel::registerComponent<Frame>(Frame* frame, const std::string& key);
		template< >	HBM_EXPORT void FEModel::registerComponent<GroupNode>(GroupNode* gnode, const std::string& key);
		template< >	HBM_EXPORT void FEModel::registerComponent<GroupElements1D>(GroupElements1D* gelem, const std::string& key);
		template< >	HBM_EXPORT void FEModel::registerComponent<GroupElements2D>(GroupElements2D* gelem, const std::string& key);
		template< >	HBM_EXPORT void FEModel::registerComponent<GroupElements3D>(GroupElements3D* gelem, const std::string& key);
		template< >	HBM_EXPORT void FEModel::registerComponent<GroupGroups>(GroupGroups* gelem, const std::string& key);
		template< >	HBM_EXPORT void FEModel::registerComponent<FEModelParameter>(FEModelParameter* param, const std::string& key);


		template< >	HBM_EXPORT Node* FEModel::get<Node>(const Id& id);
		template< >	HBM_EXPORT Element1D* FEModel::get<Element1D>( const Id& id);
		template< >	HBM_EXPORT Element2D* FEModel::get<Element2D>( const Id& id);
		template< >	HBM_EXPORT Element3D* FEModel::get<Element3D>( const Id& id);
		template< >	HBM_EXPORT Frame* FEModel::get<Frame>( const Id& id);
		template< >	HBM_EXPORT GroupNode* FEModel::get<GroupNode>( const Id& id);
		template< >	HBM_EXPORT GroupElements1D* FEModel::get<GroupElements1D>( const Id& id);
		template< >	HBM_EXPORT GroupElements2D* FEModel::get<GroupElements2D>( const Id& id);
		template< >	HBM_EXPORT GroupElements3D* FEModel::get<GroupElements3D>( const Id& id);
		template< >	HBM_EXPORT GroupGroups* FEModel::get<GroupGroups>( const Id& id);
		template< >	HBM_EXPORT FEModelParameter* FEModel::get<FEModelParameter>( const Id& id);


		template< >	HBM_EXPORT const Node* FEModel::get<Node>( const Id& id) const;
        template< >	HBM_EXPORT const Element1D* FEModel::get<Element1D>( const Id& id) const;
		template< >	HBM_EXPORT const Element2D* FEModel::get<Element2D>( const Id& id) const;
		template< >	HBM_EXPORT const Element3D* FEModel::get<Element3D>( const Id& id) const;
		template< >	HBM_EXPORT const Frame* FEModel::get<Frame>( const Id& id) const;
		template< >	HBM_EXPORT const GroupNode* FEModel::get<GroupNode>( const Id& id) const;
		template< >	HBM_EXPORT const GroupElements1D* FEModel::get<GroupElements1D>( const Id& id) const;
		template< >	HBM_EXPORT const GroupElements2D* FEModel::get<GroupElements2D>( const Id& id) const;
		template< >	HBM_EXPORT const GroupElements3D* FEModel::get<GroupElements3D>( const Id& id) const;
		template< >	HBM_EXPORT const GroupGroups* FEModel::get<GroupGroups>( const Id& id) const;
		template< >	HBM_EXPORT const FEModelParameter* FEModel::get<FEModelParameter>( const Id& id) const;

		template< >	HBM_EXPORT Node* FEModel::get<Node>(const std::string& key, const Id& id, const std::string& idstr);
		template< >	HBM_EXPORT Element1D* FEModel::get<Element1D>(const std::string& key, const Id& id, const std::string& idstr);
		template< >	HBM_EXPORT Element2D* FEModel::get<Element2D>(const std::string& key, const Id& id, const std::string& idstr);
		template< >	HBM_EXPORT Element3D* FEModel::get<Element3D>(const std::string& key, const Id& id, const std::string& idstr);
		template< >	HBM_EXPORT Frame* FEModel::get<Frame>(const std::string& key, const Id& id, const std::string& idstr);
		template< >	HBM_EXPORT GroupNode* FEModel::get<GroupNode>(const std::string& key, const Id& id, const std::string& idstr);
		template< >	HBM_EXPORT GroupElements1D* FEModel::get<GroupElements1D>(const std::string& key, const Id& id, const std::string& idstr);
		template< >	HBM_EXPORT GroupElements2D* FEModel::get<GroupElements2D>(const std::string& key, const Id& id, const std::string& idstr);
		template< >	HBM_EXPORT GroupElements3D* FEModel::get<GroupElements3D>(const std::string& key, const Id& id, const std::string& idstr);
		template< >	HBM_EXPORT GroupGroups* FEModel::get<GroupGroups>(const std::string& key, const Id& id, const std::string& idstr);
		template< >	HBM_EXPORT FEModelParameter* FEModel::get<FEModelParameter>(const std::string& key, const Id& id, const std::string& idstr);

		template< >	HBM_EXPORT const Node* FEModel::get<Node>(const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT const Element1D* FEModel::get<Element1D>(const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT const Element2D* FEModel::get<Element2D>(const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT const Element3D* FEModel::get<Element3D>(const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT const Frame* FEModel::get<Frame>(const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT const GroupNode* FEModel::get<GroupNode>(const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT const GroupElements1D* FEModel::get<GroupElements1D>(const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT const GroupElements2D* FEModel::get<GroupElements2D>(const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT const GroupElements3D* FEModel::get<GroupElements3D>(const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT const GroupGroups* FEModel::get<GroupGroups>(const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT const FEModelParameter* FEModel::get<FEModelParameter>(const std::string& key, const Id& id, const std::string& idstr) const;


		template< >	HBM_EXPORT bool FEModel::idExist<Node>( const Id& id) const;
		template< >	HBM_EXPORT bool FEModel::idExist<Element1D>( const Id& id) const;
		template< >	HBM_EXPORT bool FEModel::idExist<Element2D>( const Id& id) const;
		template< >	HBM_EXPORT bool FEModel::idExist<Element3D>( const Id& id) const;
		template< >	HBM_EXPORT bool FEModel::idExist<Frame>( const Id& id) const;
		template< >	HBM_EXPORT bool FEModel::idExist<GroupNode>( const Id& id) const;
		template< >	HBM_EXPORT bool FEModel::idExist<GroupElements1D>( const Id& id) const;
		template< >	HBM_EXPORT bool FEModel::idExist<GroupElements2D>( const Id& id) const;
		template< >	HBM_EXPORT bool FEModel::idExist<GroupElements3D>( const Id& id) const;
		template< >	HBM_EXPORT bool FEModel::idExist<GroupGroups>( const Id& id) const;
		template< >	HBM_EXPORT bool FEModel::idExist<FEModelParameter>( const Id& id) const;

		template< >	HBM_EXPORT std::string FEModel::infoId<Node>(const Id& id) const;
		template< >	HBM_EXPORT std::string FEModel::infoId<Element1D>(const Id& id) const;
		template< >	HBM_EXPORT std::string FEModel::infoId<Element2D>(const Id& id) const;
		template< >	HBM_EXPORT std::string FEModel::infoId<Element3D>(const Id& id) const;
		template< >	HBM_EXPORT std::string FEModel::infoId<Frame>(const Id& id) const;
		template< >	HBM_EXPORT std::string FEModel::infoId<GroupNode>(const Id& id) const;
		template< >	HBM_EXPORT std::string FEModel::infoId<GroupElements1D>(const Id& id) const;
		template< >	HBM_EXPORT std::string FEModel::infoId<GroupElements2D>(const Id& id) const;
		template< >	HBM_EXPORT std::string FEModel::infoId<GroupElements3D>(const Id& id) const;
		template< >	HBM_EXPORT std::string FEModel::infoId<GroupGroups>(const Id& id) const;
		template< >	HBM_EXPORT std::string FEModel::infoId<FEModelParameter>(const Id& id) const;


        template< >	HBM_EXPORT void FEModel::getInfoId<Node>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const;
        template< >	HBM_EXPORT void FEModel::getInfoId<Element1D>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const;
        template< >	HBM_EXPORT void FEModel::getInfoId<Element2D>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const;
        template< >	HBM_EXPORT void FEModel::getInfoId<Element3D>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const;
        template< >	HBM_EXPORT void FEModel::getInfoId<Frame>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const;
        template< >	HBM_EXPORT void FEModel::getInfoId<GroupNode>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const;
        template< >	HBM_EXPORT void FEModel::getInfoId<GroupElements1D>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const;
        template< >	HBM_EXPORT void FEModel::getInfoId<GroupElements2D>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const;
        template< >	HBM_EXPORT void FEModel::getInfoId<GroupElements3D>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const;
        template< >	HBM_EXPORT void FEModel::getInfoId<GroupGroups>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const;
        template< >	HBM_EXPORT void FEModel::getInfoId<FEModelParameter>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const;

        
        
        template< >	HBM_EXPORT void FEModel::deleteComponent<Node>(const Id& id);
		template< >	HBM_EXPORT void FEModel::deleteComponent<Element1D>(const Id& id);
		template< >	HBM_EXPORT void FEModel::deleteComponent<Element2D>(const Id& id);
		template< >	HBM_EXPORT void FEModel::deleteComponent<Element3D>(const Id& id);
		template< >	HBM_EXPORT void FEModel::deleteComponent<Frame>(const Id& id);
		template< >	HBM_EXPORT void FEModel::deleteComponent<GroupNode>(const Id& id);
		template< >	HBM_EXPORT void FEModel::deleteComponent<GroupElements1D>(const Id& id);
		template< >	HBM_EXPORT void FEModel::deleteComponent<GroupElements2D>(const Id& id);
		template< >	HBM_EXPORT void FEModel::deleteComponent<GroupElements3D>(const Id& id);
		template< >	HBM_EXPORT void FEModel::deleteComponent<GroupGroups>(const Id& id);
		template< >	HBM_EXPORT void FEModel::deleteComponent<FEModelParameter>(const Id& id);

		template< >	HBM_EXPORT bool FEModel::getCorrespondingId<Node>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT bool FEModel::getCorrespondingId<Element1D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT bool FEModel::getCorrespondingId<Element2D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT bool FEModel::getCorrespondingId<Element3D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT bool FEModel::getCorrespondingId<Frame>( Id& idcomp,const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT bool FEModel::getCorrespondingId<GroupNode>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT bool FEModel::getCorrespondingId<GroupElements1D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT bool FEModel::getCorrespondingId<GroupElements2D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT bool FEModel::getCorrespondingId<GroupElements3D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT bool FEModel::getCorrespondingId<GroupGroups>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT bool FEModel::getCorrespondingId<GroupId>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const;
		template< >	HBM_EXPORT bool FEModel::getCorrespondingId<FEModelParameter>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const;
	}
}

#include "FEModel.inl"

#endif
