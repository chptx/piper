#include "meshOptimizer.h"

#include <Eigen/Dense>

namespace piper {
    namespace meshoptimizer {

        const std::vector<size_t> dummy_list;

        template <typename T> struct cast_handle : public std::unary_function<size_t, T>
        {
            T operator()(size_t idx) const
            {
                return reinterpret_cast<T>(idx);
            }

        };

        const char* MESQUITE_FIELD_TAG = "MesquiteTags";

        /**\brief Helper function for MeshImpl::mark_skin_fixed */
        static bool is_side_boundary(meshOptimizer* myMesh,
            size_t elem,
            unsigned side_dim,
            unsigned side_num,
            Mesquite2::MsqError& err)
        {
            // Get the vertices of the side as indices into the above 'verts' list.
            const Mesquite2::EntityTopology type = myMesh->get_element_topology(elem, err);
            MSQ_ERRZERO(err);
            unsigned n; // number of vertices 
            const unsigned* conn = Mesquite2::TopologyInfo::side_vertices(type, side_dim, side_num, n, err);
            MSQ_ERRZERO(err);

            // start with the assumption that the side is on the bounary
            bool boundary = true;

            // get vertices in element connectivity
            const std::vector<size_t>& verts = myMesh->element_connectivity(elem, err);
            MSQ_ERRZERO(err);

            // Choose one vertex in face, and get adjacent elements to that vertex
            const std::vector<size_t>& elems = myMesh->vertex_adjacencies(verts[conn[0]], err);
            MSQ_ERRZERO(err);

            // For each adjacent element
            for (unsigned i = 0; i < elems.size(); ++i) {
                // we want *other* adjacent elements
                if (elems[i] == elem)
                    continue;

                // skip elements of smaller dimension
                Mesquite2::EntityTopology type2 = myMesh->get_element_topology(elems[i], err);
                if (Mesquite2::TopologyInfo::dimension(type2) <= side_dim)
                    continue;

                // get number of 'sides' of the appropriate dimension.
                const std::vector<size_t>& verts2 = myMesh->element_connectivity(elems[i], err);
                MSQ_ERRZERO(err);
                int sides2 = Mesquite2::TopologyInfo::adjacent(type2, side_dim);
                for (int j = 0; j < sides2; ++j) {
                    if (Mesquite2::TopologyInfo::compare_sides((const size_t*)Mesquite2::arrptr(verts), type, side_num,
                        (const size_t*)Mesquite2::arrptr(verts2), type2, j,
                        side_dim, err))
                        boundary = false;
                    MSQ_ERRZERO(err);
                }
            }

            return boundary;
        }



        meshOptimizer::meshOptimizer(hbm::FEModel& femodel) {
            setMesh(femodel);
        }

        void meshOptimizer::setMesh(hbm::FEModel& femodel) {
            femodel.setMeshDef_INDEX();
            elements.clear();
            coord.clear();
            vid.clear();
            eid.clear();

            hbm::Nodes const& node = femodel.getNodes();
            hbm::Elements3D const& elem3D = femodel.getElements3D();
            hbm::VId nid;
            int count = 0;
            //for (hbm::Elements2D::const_iterator it = elem2D.begin(); it != elem2D.end(); ++it) {
            //    hbm::ElemDef* elem = &elem2D.curDef(it)->get();
            //    elements.push_back(*elem);
            //    if (elem->size() == 3)
            //        element_topology.push_back(Mesquite2::EntityTopology::TRIANGLE);
            //    else if (elem->size() == 4)
            //        element_topology.push_back(Mesquite2::EntityTopology::QUADRILATERAL);
            //    nid.insert(nid.end(), elem->begin(), elem->end());
            //    eid.push_back((ElementHandle)count);
            //    //
            //    for (hbm::ElemDef::const_iterator itn = elem->begin(); itn != elem->end(); ++itn) {
            //        if ((*itn + 1) > adjacencies.size())
            //            adjacencies.resize((*itn + 1));
            //        adjacencies[*itn].push_back(count);
            //    }
            //    count++;
            //}
            for (hbm::Elements3D::const_iterator it = elem3D.begin(); it != elem3D.end(); ++it) {
                hbm::ElemDef elem = elem3D.curDef(it)->get();
                std::vector<size_t> elemconv(elem.begin(), elem.end());
                elements.push_back(elemconv);
                if (elem.size() == 4)
                    element_topology.push_back(Mesquite2::EntityTopology::TETRAHEDRON);
                else if (elem.size() == 5)
                    element_topology.push_back(Mesquite2::EntityTopology::PYRAMID);
                else if (elem.size() == 6)
                    element_topology.push_back(Mesquite2::EntityTopology::PRISM);
                else if (elem.size() == 8)
                    element_topology.push_back(Mesquite2::EntityTopology::HEXAHEDRON);
                nid.insert(nid.end(), elem.begin(), elem.end());
                eid.push_back((ElementHandle)count);
                //
                for (hbm::ElemDef::const_iterator itn = elem.begin(); itn != elem.end(); ++itn) {
                    if ((*itn + 1) > adjacencies.size())
                        adjacencies.resize((*itn + 1));
                    adjacencies[*itn].push_back(count);
                }                count++;
            }
            std::sort(nid.begin(), nid.end());
            hbm::VId::iterator it;
            it = std::unique(nid.begin(), nid.end());
            nid.resize(std::distance(nid.begin(), it));
            for (hbm::Nodes::const_iterator it = node.begin(); it != node.end(); ++it) {
                //for (hbm::VId::const_iterator it = nid.begin(); it != nid.end(); ++it) {
                vid.push_back((VertexHandle)node.curId(it));
                double *coordarray = &(it->second->get()[0]);
                Eigen::Map<Eigen::Vector3d> mapvector(coordarray, femodel.get<hbm::Node>(node.curId(it))->get().size());
                coord.push_back(&coordarray[0]);
                flag_fixed_vertices.push_back(false);
                vertices_bytes.push_back('\0');
            }
            // vertices adjacents

            femodel.setMeshDef_NID();

        }


        int meshOptimizer::get_geometric_dimension(Mesquite2::MsqError &err) {
            return 3;
        }

        void meshOptimizer::get_all_elements(std::vector<ElementHandle>& elements, Mesquite2::MsqError& err) {
            elements = eid;
        }

        void meshOptimizer::get_all_vertices(std::vector<VertexHandle>& vertices,
            Mesquite2::MsqError& err) {
            vertices = vid;
        }

        void meshOptimizer::vertices_get_fixed_flag(const VertexHandle vert_array[],
            std::vector<bool>& fixed_flag_array,
            size_t num_vtx,
            Mesquite2::MsqError &err) {
            for (size_t i = 0; i < num_vtx; ++i) {
                fixed_flag_array.push_back(flag_fixed_vertices.at((size_t)vert_array[i]));
                MSQ_ERRRTN(err);
            }
        }

        void meshOptimizer::vertices_get_coordinates(const VertexHandle vert_array[],
            Mesquite2::MsqVertex* coordinates,
            size_t num_vtx,
            Mesquite2::MsqError &err) {
            for (size_t i = 0; i < num_vtx; ++i) {
                if (!is_vertex_valid((size_t)vert_array[i])) {
                    MSQ_SETERR(err)("Invalid vertex handle", Mesquite2::MsqError::INVALID_ARG);
                }
                coordinates[i].set(coord[(size_t)vert_array[i]]);
            }
        }

        void meshOptimizer::vertex_set_coordinates(VertexHandle vertex,
            const Mesquite2::Vector3D &coordinates,
            Mesquite2::MsqError &err) {
            if (!is_vertex_valid((size_t)vertex)) {
                MSQ_SETERR(err)("Invalid vertex handle", Mesquite2::MsqError::INVALID_ARG);
                return;
            }
            coord.at((size_t)vertex)[0] = coordinates.x();
            coord.at((size_t)vertex)[1] = coordinates.y();
            coord.at((size_t)vertex)[2] = coordinates.z();
        }

        void meshOptimizer::vertex_set_byte(VertexHandle vertex,
            unsigned char byte,
            Mesquite2::MsqError &err) {
            vertices_set_byte(&vertex, &byte, 1, err); MSQ_CHKERR(err);
        }

        void meshOptimizer::vertices_set_byte(const VertexHandle *vert_array,
            const unsigned char *byte_array,
            size_t array_size,
            Mesquite2::MsqError &err) {
            for (size_t i = 0; i < array_size; i++)
            {
                if (!is_vertex_valid((size_t)vert_array[i]))
                {
                    MSQ_SETERR(err)("Invalid vertex handle", Mesquite2::MsqError::INVALID_ARG);
                    return;
                }
                vertices_bytes[(size_t)vert_array[i]] = byte_array[i];
            }
        }

        void meshOptimizer::vertex_get_byte(const VertexHandle vertex,
            unsigned char *byte,
            Mesquite2::MsqError &err) {
            vertices_get_byte(&vertex, byte, 1, err); MSQ_CHKERR(err);
        }

        void meshOptimizer::vertices_get_byte(const VertexHandle *vertex,
            unsigned char *byte_array,
            size_t array_size,
            Mesquite2::MsqError &err) {
            for (size_t i = 0; i < array_size; i++)
            {
                if (!is_vertex_valid((size_t)vertex[i]))
                {
                    MSQ_SETERR(err)("Invalid vertex handle", Mesquite2::MsqError::INVALID_ARG);
                    return;
                }
                byte_array[i] = vertices_bytes[(size_t)vertex[i]];
            }
        }

        void meshOptimizer::vertices_get_attached_elements(
            const VertexHandle* vertex_array,
            size_t num_vertex,
            std::vector<ElementHandle>& elements,
            std::vector<size_t>& offsets,
            Mesquite2::MsqError& err) {

            elements.clear();
            offsets.clear();
            size_t prev_offset = 0;
            offsets.reserve(num_vertex + 1);
            offsets.push_back(prev_offset);
            const VertexHandle *const vtx_end = vertex_array + num_vertex;
            for (; vertex_array < vtx_end; ++vertex_array) {

                if (!is_vertex_valid((size_t)*vertex_array))
                {
                    MSQ_SETERR(err)("Invalid vertex handle", Mesquite2::MsqError::INVALID_ARG);
                    return;
                }
                const std::vector<size_t>& adj = adjacencies[(size_t)*vertex_array];

                prev_offset = prev_offset + adj.size();
                offsets.push_back(prev_offset);

                std::transform(adj.begin(), adj.end(), std::back_inserter(elements), cast_handle<ElementHandle>());
            }
        }

        void meshOptimizer::elements_get_attached_vertices(
            const ElementHandle *elementsh,
            size_t num_elems,
            std::vector<VertexHandle>& vertices,
            std::vector<size_t>& offsets,
            Mesquite2::MsqError &err) {

            vertices.clear();
            offsets.clear();
            size_t prev_offset = 0;
            offsets.reserve(num_elems + 1);
            offsets.push_back(prev_offset);
            const ElementHandle *const elem_end = elementsh + num_elems;
            for (; elementsh < elem_end; ++elementsh) {
                if (!is_element_valid((size_t)*elementsh)) {
                    MSQ_SETERR(err)("Invalid element handle", Mesquite2::MsqError::INVALID_ARG);
                    return;
                }
                const std::vector<size_t>& conn = elements[(size_t)*elementsh];

                prev_offset = prev_offset + conn.size();
                offsets.push_back(prev_offset);

                std::transform(conn.begin(), conn.end(), std::back_inserter(vertices), cast_handle<VertexHandle>());
            }
        }

        void meshOptimizer::elements_get_topologies(const ElementHandle *element_handle_array,
            Mesquite2::EntityTopology *element_topologies,
            size_t num_elements,
            Mesquite2::MsqError& err) {

            for (size_t i = 0; i < num_elements; i++) {
                if (!is_element_valid((size_t)element_handle_array[i])) {
                    MSQ_SETERR(err)("Invalid element handle", Mesquite2::MsqError::INVALID_ARG);
                }
                element_topologies[i] = element_topology[(size_t)element_handle_array[i]];
            }
        }

        ///**************************************************************************
        //*                               TAGS
        //**************************************************************************/


        //TagHandle meshOptimizer::tag_create(const std::string& name,
        //    TagType type,
        //    unsigned length,
        //    const void* defval,
        //    MsqError& err)
        //{
        //    TagDescription::VtkType vtype;
        //    std::string field;
        //    switch (length)
        //    {
        //    case 1:  vtype = TagDescription::SCALAR; break;
        //    case 3:  vtype = TagDescription::VECTOR; break;
        //    case 9:  vtype = TagDescription::TENSOR; break;
        //    default: vtype = TagDescription::FIELD;
        //        field = MESQUITE_FIELD_TAG;     break;
        //    }

        //    // If tag name contains a space, assume the tag name
        //    // is a concatenation of the VTK field and member names.
        //    if (vtype != TagDescription::FIELD &&
        //        name.find(" ") != std::string::npos)
        //        vtype = TagDescription::FIELD;

        //    size_t size = MeshImplTags::size_from_tag_type(type);
        //    TagDescription desc(name, type, vtype, length*size, field);
        //    size_t index = myTags->create(desc, defval, err); MSQ_ERRZERO(err);
        //    return (TagHandle)index;
        //}

        //void meshOptimizer::tag_delete(TagHandle handle, MsqError& err)
        //{
        //    myTags->destroy((size_t)handle, err); MSQ_CHKERR(err);
        //}

        //TagHandle meshOptimizer::tag_get(const std::string& name, MsqError& err)
        //{
        //    size_t index = myTags->handle(name, err); MSQ_ERRZERO(err);
        //    if (!index)
        //        MSQ_SETERR(err)(MsqError::TAG_NOT_FOUND, "could not find tag \"%s\"", name.c_str());
        //    return (TagHandle)index;
        //}

        //void meshOptimizer::tag_properties(TagHandle handle,
        //    std::string& name,
        //    TagType& type,
        //    unsigned& length,
        //    MsqError& err)
        //{
        //    const TagDescription& desc
        //        = myTags->properties((size_t)handle, err); MSQ_ERRRTN(err);

        //    name = desc.name;
        //    type = desc.type;
        //    length = (unsigned)(desc.size / MeshImplTags::size_from_tag_type(desc.type));
        //}


        //void meshOptimizer::tag_set_element_data(TagHandle handle,
        //    size_t num_elems,
        //    const ElementHandle* elem_array,
        //    const void* values,
        //    MsqError& err)
        //{
        //    myTags->set_element_data((size_t)handle,
        //        num_elems,
        //        (const size_t*)elem_array,
        //        values,
        //        err);  MSQ_CHKERR(err);
        //}

        //void meshOptimizer::tag_get_element_data(TagHandle handle,
        //    size_t num_elems,
        //    const ElementHandle* elem_array,
        //    void* values,
        //    MsqError& err)
        //{
        //    myTags->get_element_data((size_t)handle,
        //        num_elems,
        //        (const size_t*)elem_array,
        //        values,
        //        err);  MSQ_CHKERR(err);
        //}

        //void meshOptimizer::tag_set_vertex_data(TagHandle handle,
        //    size_t num_elems,
        //    const VertexHandle* elem_array,
        //    const void* values,
        //    MsqError& err)
        //{
        //    myTags->set_vertex_data((size_t)handle,
        //        num_elems,
        //        (const size_t*)elem_array,
        //        values,
        //        err);  MSQ_CHKERR(err);
        //}

        //void meshOptimizer::tag_get_vertex_data(TagHandle handle,
        //    size_t num_elems,
        //    const VertexHandle* elem_array,
        //    void* values,
        //    MsqError& err)
        //{
        //    myTags->get_vertex_data((size_t)handle,
        //        num_elems,
        //        (const size_t*)elem_array,
        //        values,
        //        err);  MSQ_CHKERR(err);
        //}

        void meshOptimizer::optmizeMesh() {
            Mesquite2::MsqError err;
            ///************************/
            //// UNTANGLE
            ///************************/
            ///**\brief Which quality metric to use */
            //enum UntangleMetric {
            //    BETA, //!< Use TMP UntangleBeta metric
            //    SIZE, //!< Use UntangleMu(TargetSize}
            //    SHAPESIZE //!< Use UntangleMu(TargetShapeSize}
            //};
            //const int NUM_INNER_ITERATIONS = 1;
            //const double DEFAULT_MOVEMENT_FACTOR = 0.001;
            //const bool CULLING_DEFAULT = true;
            //const bool JACOBI_DEFAULT = false;

            ////MeshDomain* my_domain = process_domain_args( &my_mesh);
            ////MeshDomainAssoc* mesh_and_domain = new MeshDomainAssoc(&my_mesh, my_domain);
            ////Mesh* mesh = mesh_and_domain->get_mesh();
            //Mesquite2::Settings* settings = new Mesquite2::Settings();
            //UntangleMetric qualityMetric;
            //double maxTime = -1;
            //double movementFactor = DEFAULT_MOVEMENT_FACTOR;
            //double metricConstant = -1;
            //int maxIterations = -1;
            //bool doCulling = CULLING_DEFAULT;
            //bool doJacobi = JACOBI_DEFAULT;
            //Mesquite2::QualityAssessor* qa = new Mesquite2::QualityAssessor();

            //qualityMetric = UntangleMetric::SHAPESIZE;
            //// get some global mesh properties
            //Mesquite2::SimpleStats edge_len, lambda;
            //std::auto_ptr<Mesquite2::MeshUtil> tool(new Mesquite2::MeshUtil(this, settings));
            //tool->edge_length_distribution(edge_len, err);
            //tool->lambda_distribution(lambda, err);
            //tool.reset(0);

            //// get target metrics from user perferences
            //Mesquite2::TSizeNB1 mu_size;
            //Mesquite2::TShapeSize2DNB1 mu_shape_2d;
            //Mesquite2::TShapeSize3DNB1 mu_shape_3d;
            //Mesquite2::TMixed mu_shape(&mu_shape_2d, &mu_shape_3d);
            ////TShapeSize2DNB1 mu_shape;
            //std::auto_ptr<Mesquite2::TMetric> mu;
            //if (qualityMetric == BETA) {
            //    double beta = metricConstant;
            //    if (beta < 0)
            //        beta = (lambda.average()*lambda.average()) / 20;
            //    //std::cout << "beta= " << beta << std::endl;
            //    mu.reset(new Mesquite2::TUntangleBeta(beta));
            //}
            //else {
            //    Mesquite2::TMetric* sub = 0;
            //    if (qualityMetric == SIZE)
            //        sub = &mu_size;
            //    else
            //        sub = &mu_shape;
            //    if (metricConstant >= 0)
            //        mu.reset(new Mesquite2::TUntangleMu(sub, metricConstant));
            //    else
            //        mu.reset(new Mesquite2::TUntangleMu(sub));
            //}

            //// define objective function
            //Mesquite2::IdealShapeTarget base_target;
            //Mesquite2::LambdaConstant target(lambda.average(), &base_target);
            //Mesquite2::TQualityMetric metric_0(&target, mu.get());
            //Mesquite2::ElementPMeanP metric(1.0, &metric_0);
            //Mesquite2::PMeanPTemplate objfunc(1.0, &metric);

            //// define termination criterion
            //double eps = movementFactor * (edge_len.average() - edge_len.standard_deviation());
            //std::cout << "eps = " << eps << std::endl;
            //Mesquite2::TerminationCriterion inner("<type:untangle_inner>", Mesquite2::TerminationCriterion::TYPE_INNER),
            //    outer("<type:untangle_outer>", Mesquite2::TerminationCriterion::TYPE_OUTER);
            //outer.add_untangled_mesh();
            //if (doCulling)
            //    inner.cull_on_absolute_vertex_movement(eps);
            //else
            //    outer.add_absolute_vertex_movement(eps);
            //if (maxTime > 0.0)
            //    outer.add_cpu_time(maxTime);
            //inner.add_iteration_limit(NUM_INNER_ITERATIONS);
            //if (maxIterations > 0)
            //    outer.add_iteration_limit(maxIterations);

            //// construct solver
            //Mesquite2::SteepestDescent solver(&objfunc);
            //solver.use_element_on_vertex_patch();
            //solver.set_inner_termination_criterion(&inner);
            //solver.set_outer_termination_criterion(&outer);
            //if (doJacobi)
            //    solver.do_jacobi_optimization();
            //else
            //    solver.do_gauss_optimization();

            //// Run 
            //qa->add_quality_assessment(&metric);
            //Mesquite2::InstructionQueue q;
            //q.add_quality_assessor(qa, err); MSQ_ERRRTN(err);
            //q.set_master_quality_improver(&solver, err); MSQ_ERRRTN(err);
            //q.add_quality_assessor(qa, err); MSQ_ERRRTN(err);
            ////q.run_common(mesh_and_domain, nullptr, settings, err); MSQ_ERRRTN(err);
            //q.run_instructions(this, err);
        }

        void meshOptimizer::set_all_fixed_flags(bool value, Mesquite2::MsqError& err) {
            for (size_t i = 0; i < max_vertex_index(); ++i) {
                if (is_vertex_valid(i)) {
                    flag_fixed_vertices[i]=value; MSQ_ERRRTN(err);
                }
            }
        }

        const Mesquite2::EntityTopology meshOptimizer::get_element_topology(size_t index, Mesquite2::MsqError& err) {
            if (!is_element_valid(index)) {
                MSQ_SETERR(err)("Invalid element handle", Mesquite2::MsqError::INVALID_ARG);
                return Mesquite2::EntityTopology::MIXED;
            }
            return element_topology[index];
        }

        const std::vector<size_t>& meshOptimizer::element_connectivity(size_t index, Mesquite2::MsqError& err) const {
            if (!is_element_valid(index))
            {
                MSQ_SETERR(err)("Invalid element handle", Mesquite2::MsqError::INVALID_ARG);
                return dummy_list;
            }

            return elements[index];
        }

        const std::vector<size_t>& meshOptimizer::vertex_adjacencies(size_t index, Mesquite2::MsqError& err) const {
            if (!is_vertex_valid(index))
            {
                MSQ_SETERR(err)("Invalid vertex handle", Mesquite2::MsqError::INVALID_ARG);
                return dummy_list;
            }

            return adjacencies[index];
        }
        
        void meshOptimizer::fix_vertex(size_t index, bool flag, Mesquite2::MsqError& err) {
            if (!is_vertex_valid(index))
            {
                MSQ_SETERR(err)("Invalid vertex handle", Mesquite2::MsqError::INVALID_ARG);
                return;
            }

            flag_fixed_vertices[index] = flag;
        }

        void meshOptimizer::set_skin_flags(bool corner_fixed_flag, Mesquite2::MsqError& err) {
            // For each element, for each side of that element, check for
            // an adjacent element.
            for (size_t i = 0; i < max_element_index(); ++i) {
                if (!is_element_valid(i))
                    continue;

                // Get element connectivity
                const std::vector<size_t>& verts = elements[i];

                // Get element properties
                Mesquite2::EntityTopology type = element_topology[i];
                unsigned dim = Mesquite2::TopologyInfo::dimension(type);
                int sides = Mesquite2::TopologyInfo::adjacent(type, dim - 1);
                bool midedge, midface, midvol;
                Mesquite2::TopologyInfo::higher_order(type, verts.size(), midedge, midface, midvol, err);
                MSQ_ERRRTN(err);
                const bool midside = (dim == 2 && midedge) || (dim == 3 && midface);
                const bool midsubside = dim == 3 && midedge;

                // For each side of the element (each edge for surface elems, 
                // each face for volume elements)..
                for (int j = 0; j < sides; ++j) {
                    // Get the vertices of the side as indices into the above 'verts' list.
                    unsigned n; // number of vertices 
                    const unsigned* conn = Mesquite2::TopologyInfo::side_vertices(type, dim - 1, j, n, err);
                    MSQ_ERRRTN(err);

                    // if side is on boundary, mark side vertices appropriately
                    bool boundary = piper::meshoptimizer::is_side_boundary(this, i, dim - 1, j, err);
                    MSQ_ERRRTN(err);
                    if (boundary) {
                        // mark corner vertices as fixed
                        for (unsigned k = 0; k < n; ++k) {
                            this->fix_vertex(verts[conn[k]], corner_fixed_flag, err);
                            MSQ_ERRRTN(err);
                        }

                        //// mark higher-order node in center of side as fixed
                        //if (midside) {
                        //    unsigned idx = Mesquite2::TopologyInfo::higher_order_from_side(type, verts.size(), dim - 1, j, err);
                        //    MSQ_ERRRTN(err);
                        //    myMesh->fix_vertex(verts[idx], midnode_fixed_flag, err);
                        //    MSQ_ERRRTN(err);
                        //    myMesh->slave_vertex(verts[idx], midnode_slaved_flag, err);
                        //    MSQ_ERRRTN(err);
                        //}

                        //// if side is a face, mark nodes on edges of face as fixed
                        //if (midsubside) {
                        //    for (unsigned k = 0; k < n; ++k) {
                        //        unsigned edge[2] = { conn[k], conn[(k + 1) % n] };
                        //        bool r;
                        //        unsigned edge_num = TopologyInfo::find_edge(type, edge, r, err);
                        //        MSQ_ERRRTN(err);

                        //        unsigned idx = TopologyInfo::higher_order_from_side(type, verts.size(), 1, edge_num, err);
                        //        MSQ_ERRRTN(err);
                        //        myMesh->fix_vertex(verts[idx], midnode_fixed_flag, err);
                        //        MSQ_ERRRTN(err);
                        //        myMesh->slave_vertex(verts[idx], midnode_slaved_flag, err);
                        //        MSQ_ERRRTN(err);
                        //    }
                        }
                    }
                } // for (j in sides)
            } // for (i in elems)
        //}

        void meshOptimizer::mark_skin_fixed(Mesquite2::MsqError& err, bool clear_existing) {
            if (clear_existing) {
                set_all_fixed_flags(false, err); MSQ_ERRRTN(err);
            }

            set_skin_flags(true, err); MSQ_ERRRTN(err);
        }




    }
}