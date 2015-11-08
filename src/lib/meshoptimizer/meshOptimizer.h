#ifndef MESHOPTIMIZER_PIPER_H
#define MESHOPTIMIZER_PIPER_H

#include "hbm/FEModel.h"

#include "Mesquite_all_headers.hpp"

//using namespace Mesquite2;
namespace piper {
    namespace meshoptimizer {

        class meshOptimizer : public Mesquite2::Mesh{
        public:
            meshOptimizer(){};
            meshOptimizer(hbm::FEModel& femodel);
            void setMesh(hbm::FEModel& femodel);

            void optmizeMesh();
            //implemente interface for Mesquite
            //************ Operations on entire mesh ****************
            //! Returns whether this mesh lies in a 2D or 3D coordinate system.
            int get_geometric_dimension(Mesquite2::MsqError &err);

            /** \brief Get all elements in mesh
            *
            * Get the handles of every element in the active mesh.
            */
            void get_all_elements(std::vector<ElementHandle>& elements,
                Mesquite2::MsqError& err);

            /** \brief Get all vertices in mesh
            *
            * Get the handles of every vertex in the active mesh
            */
            void get_all_vertices(std::vector<VertexHandle>& vertices,
                Mesquite2::MsqError& err);

            //************ Vertex Properties ********************
            //! Returns true or false, indicating whether the vertex
            //! is allowed to be repositioned.  True indicates that the vertex
            //! is fixed and cannot be moved.  Note that this is a read-only
            //! property; this flag can't be modified by users of the
            //! Mesquite::Mesh interface.
            void vertices_get_fixed_flag(const VertexHandle vert_array[],
                std::vector<bool>& fixed_flag_array,
                size_t num_vtx,
                Mesquite2::MsqError &err);

            //! Returns true or false, indicating whether the vertex
            //! is a higher-order node that should be slaved to the logical
            //! mid-point of the element side it lies on or not, respectively.  
            //!
            //! Note: This function will never be called unless this behavior is
            //! requested by calling:
            //! InstructionQueue::set_slaved_ho_node_mode( Settings::SLAVE_FLAG )
            void vertices_get_slaved_flag(const VertexHandle vert_array[],
                std::vector<bool>& slaved_flag_array,
                size_t num_vtx,
                Mesquite2::MsqError &err) {};

            //! Get/set location of a vertex
            void vertices_get_coordinates(const VertexHandle vert_array[],
                Mesquite2::MsqVertex* coordinates,
                size_t num_vtx,
                Mesquite2::MsqError &err);
            void vertex_set_coordinates(VertexHandle vertex,
                const Mesquite2::Vector3D &coordinates,
                Mesquite2::MsqError &err);

            //! Each vertex has a byte-sized flag that can be used to store
            //! flags.  This byte's value is neither set nor used by the mesh
            //! implementation.  It is intended to be used by Mesquite algorithms.
            //! Until a vertex's byte has been explicitly set, its value is 0.
            void vertex_set_byte(VertexHandle vertex,
                unsigned char byte,
                Mesquite2::MsqError &err);
            void vertices_set_byte(const VertexHandle *vert_array,
                const unsigned char *byte_array,
                size_t array_size,
                Mesquite2::MsqError &err);

            //! Retrieve the byte value for the specified vertex or vertices.
            //! The byte value is 0 if it has not yet been set via one of the
            //! *_set_byte() functions.
            void vertex_get_byte(const VertexHandle vertex,
                unsigned char *byte,
                Mesquite2::MsqError &err);
            void vertices_get_byte(const VertexHandle *vertex,
                unsigned char *byte_array,
                size_t array_size,
                Mesquite2::MsqError &err);


            //**************** Vertex Topology *****************    
            /** \brief get elements adjacent to vertices
            *
            * Get adjacency data for vertices
            *
            *\param vertex_array    Array of vertex handles specifying the
            *                       list of vertices to retrieve adjacency
            *                       data for.
            *\param num_vertex      Number of vertex handles in #vertex_array
            *\param elements     The array in which to place the handles of
            *                       elements adjacent to the input vertices.
            *\param offsets    For each vertex in #vertex_array, the
            *                       value in the corresponding position in this
            *                       array is the index into #elem_array at
            *                       which the adjacency list begins for that
            *                       vertex.
            */
            void vertices_get_attached_elements(
                const VertexHandle* vertex_array,
                size_t num_vertex,
                std::vector<ElementHandle>& elements,
                std::vector<size_t>& offsets,
                Mesquite2::MsqError& err);

            //*************** Element Topology *************

            /** \brief Get element connectivity
            *
            * Get the connectivity (ordered list of vertex handles) for
            * each element in the input array.
            *
            *\param elem_handles  The array of element handles for which to
            *                     retrieve the connectivity list.
            *\param num_elems     The length of #elem_handles
            *\param vert_handles  Array in which to place the vertex handles
            *                     in each elements connectivity.
            *\param offsets       For each element in #elem_handles, the
            *                     value in the same position in this array
            *                     is the index into #vert_handles at which
            *                     the connectivity list for that element begins.
            */
            void elements_get_attached_vertices(
                const ElementHandle *elementsh,
                size_t num_elems,
                std::vector<VertexHandle>& vertices,
                std::vector<size_t>& offsets,
                Mesquite2::MsqError &err);


            //! Returns the topologies of the given entities.  The "entity_topologies"
            //! array must be at least "num_elements" in size.
            void elements_get_topologies(const ElementHandle *element_handle_array,
                Mesquite2::EntityTopology *element_topologies,
                size_t num_elements, Mesquite2::MsqError &err);


            //***************  Tags  ***********

            /** \brief Create a tag
            *
            * Create a user-defined data type that can be attached
            * to any element or vertex in the mesh.  For an opaque or
            * undefined type, use type=BYTE and length=sizeof(..).
            *
            * \param tag_name  A unique name for the data object
            * \param type      The type of the data
            * \param length    Number of values per entity (1->scalar, >1 ->vector)
            * \param default_value Default value to assign to all entities - may be NULL
            * \return - Handle for tag definition
            */
            Mesquite2::TagHandle tag_create(const std::string& tag_name,
                TagType type, unsigned length,
                const void* default_value,
                Mesquite2::MsqError &err) {
                return 0;
            }

            /** \brief Remove a tag and all corresponding data
            *
            * Delete a tag.
            */
            void tag_delete(Mesquite2::TagHandle handle, Mesquite2::MsqError& err) {}


            /** \brief Get handle for existing tag, by name.
            *
            * Check for the existance of a tag given it's name and
            * if it exists return a handle for it.  If the specified
            * tag does not exist, zero should be returned WITHOUT
            * flagging an error.
            */
            Mesquite2::TagHandle tag_get(const std::string& name,
                Mesquite2::MsqError& err) {
                return 0;
            }

            /** \brief Get properites of tag
            *
            * Get data type and number of values per entity for tag.
            * \param handle     Tag to get properties of.
            * \param name_out   Passed back tag name.
            * \param type_out   Passed back tag type.
            * \param length_out Passed back number of values per entity.
            */
            void tag_properties(Mesquite2::TagHandle handle,
                std::string& name_out,
                TagType& type_out,
                unsigned& length_out,
                Mesquite2::MsqError& err) {}

            /** \brief Set tag values on elements
            *
            * Set the value of a tag for a list of mesh elements.
            * \param handle     The tag
            * \param num_elems  Length of elem_array
            * \param elem_array Array of elements for which to set the tag value.
            * \param tag_data   Tag data for each element, contiguous in memory.
            *                   This data is expected to be
            *                   num_elems*tag_length*sizeof(tag_type) bytes.
            */
            void tag_set_element_data(Mesquite2::TagHandle handle,
                size_t num_elems,
                const ElementHandle* elem_array,
                const void* tag_data,
                Mesquite2::MsqError& err) {}

            /** \brief Set tag values on vertices
            *
            * Set the value of a tag for a list of mesh vertices.
            * \param handle     The tag
            * \param num_elems  Length of node_array
            * \param node_array Array of vertices for which to set the tag value.
            * \param tag_data   Tag data for each element, contiguous in memory.
            *                   This data is expected to be
            *                   num_elems*tag_length*sizeof(tag_type) bytes.
            */
            void tag_set_vertex_data(Mesquite2::TagHandle handle,
                size_t num_elems,
                const VertexHandle* node_array,
                const void* tag_data,
                Mesquite2::MsqError& err) {}


            /** \brief Get tag values on elements
            *
            * Get the value of a tag for a list of mesh elements.
            * \param handle     The tag
            * \param num_elems  Length of elem_array
            * \param elem_array Array of elements for which to get the tag value.
            * \param tag_data   Return buffer in which to copy tag data, contiguous
            *                   in memory.  This data is expected to be
            *                   num_elems*tag_length*sizeof(tag_type) bytes.
            */
            void tag_get_element_data(Mesquite2::TagHandle handle,
                size_t num_elems,
                const ElementHandle* elem_array,
                void* tag_data,
                Mesquite2::MsqError& err) {}

            /** \brief Get tag values on vertices.
            *
            * Get the value of a tag for a list of mesh vertices.
            * \param handle     The tag
            * \param num_elems  Length of elem_array
            * \param elem_array Array of vertices for which to get the tag value.
            * \param tag_data   Return buffer in which to copy tag data, contiguous
            *                   in memory.  This data is expected to be
            *                   num_elems*tag_length*sizeof(tag_type) bytes.
            */
            void tag_get_vertex_data(Mesquite2::TagHandle handle,
                size_t num_elems,
                const VertexHandle* node_array,
                void* tag_data,
                Mesquite2::MsqError& err) {}

            //**************** Memory Management ****************
            //! Tells the mesh that the client is finished with a given
            //! entity handle.  
            void release_entity_handles(const EntityHandle *handle_array,
                size_t num_handles,
                Mesquite2::MsqError &err){}

            //! Instead of deleting a Mesh when you think you are done,
            //! call release().  In simple cases, the implementation could
            //! just call the destructor.  More sophisticated implementations
            //! may want to keep the Mesh object to live longer than Mesquite
            //! is using it.
            void release() {}

            virtual ~meshOptimizer() {
                elements.clear();
                eid.clear();
                element_topology.clear();
                coord.clear();
                vid.clear();
                flag_fixed_vertices.clear();
                vertices_bytes.clear();
                adjacencies.clear();
            };


            /** Check if passed vertex index is valid */
            inline bool is_vertex_valid(size_t index) const
            {
                return index < vid.size();
            }
            /** Check if passed element index is valid */
            inline bool is_element_valid(size_t index) const
            {
                return index < elements.size();
            }
        private:
            int num_vertices, num_elements;
            // elements
            std::vector<hbm::ElemDef*> elements;
            //hbm::Id *eid;
            std::vector<ElementHandle> eid;
            std::vector<Mesquite2::EntityTopology> element_topology;


            //vertices
            std::vector<double *> coord;
            std::vector<VertexHandle> vid;
            std::vector<bool> flag_fixed_vertices;
            std::vector<unsigned char> vertices_bytes;
            std::vector<std::vector<hbm::Id>> adjacencies;

            //tag
            //Mesquite2::MeshImplTags* myTags;

        };



    }//meshoptimizer
}//piper



#endif
