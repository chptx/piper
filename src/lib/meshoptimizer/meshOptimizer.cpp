#include "meshOptimizer.h"

#include <Eigen/Dense>

namespace piper {
    namespace meshoptimizer {

        template <typename T> struct cast_handle : public std::unary_function<size_t, T>
        {
            T operator()(size_t idx) const
            {
                return reinterpret_cast<T>(idx);
            }

        };

        const char* MESQUITE_FIELD_TAG = "MesquiteTags";
        meshOptimizer::meshOptimizer(hbm::FEModel& femodel) {
            setMesh(femodel);
        }

        void meshOptimizer::setMesh(hbm::FEModel& femodel) {
            femodel.setMeshDef_INDEX();
            elements.clear();
            coord.clear();
            vid.clear();
            eid.clear();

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
                hbm::ElemDef* elem = &elem3D.curDef(it)->get();
                elements.push_back(elem);
                if (elem->size() == 4)
                    element_topology.push_back(Mesquite2::EntityTopology::TETRAHEDRON);
                else if (elem->size() == 5)
                    element_topology.push_back(Mesquite2::EntityTopology::PYRAMID);
                else if (elem->size() == 6)
                    element_topology.push_back(Mesquite2::EntityTopology::PRISM);
                else if (elem->size() == 8)
                    element_topology.push_back(Mesquite2::EntityTopology::HEXAHEDRON);
                nid.insert(nid.end(), elem->begin(), elem->end());
                eid.push_back((ElementHandle)count);
                //
                for (hbm::ElemDef::const_iterator itn = elem->begin(); itn != elem->end(); ++itn) {
                    if ((*itn + 1) > adjacencies.size())
                        adjacencies.resize((*itn + 1));
                    adjacencies[*itn].push_back(count);
                }                count++;
            }
            std::sort(nid.begin(), nid.end());
            hbm::VId::iterator it;
            it = std::unique(nid.begin(), nid.end());
            nid.resize(std::distance(nid.begin(), it));
            for (hbm::VId::const_iterator it = nid.begin(); it != nid.end(); ++it) {
                vid.push_back((VertexHandle)(*it));
                double *coordarray = &femodel.get<hbm::Node>(*it)->get()[0];
                Eigen::Map<Eigen::Vector3d> mapvector(coordarray, femodel.get<hbm::Node>(*it)->get().size());
                coord.push_back(&coordarray[0]);
                coord.push_back(&coordarray[1]);
                coord.push_back(&coordarray[2]);
                //std::cout << coordarray << " -" << coordarray[0] << " -" << coordarray[0] << std::endl;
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
            fixed_flag_array = flag_fixed_vertices;
        }

        void meshOptimizer::vertices_get_coordinates(const VertexHandle vert_array[],
            Mesquite2::MsqVertex* coordinates,
            size_t num_vtx,
            Mesquite2::MsqError &err) {
            for (size_t i = 0; i < num_vtx; ++i) {
                for (int c = 0; c < 3; ++c) 
                    coordinates[i * 3 + c] = coord[i * 3 + c];
                MSQ_ERRRTN(err);
            }
        }

        void meshOptimizer::vertex_set_coordinates(VertexHandle vertex,
            const Mesquite2::Vector3D &coordinates,
            Mesquite2::MsqError &err) {
            if (!is_vertex_valid((size_t)vertex)) {
                MSQ_SETERR(err)("Invalid vertex handle", Mesquite2::MsqError::INVALID_ARG);
                return;
            }
            coord.at((size_t)vertex)[0] = coordinates[0];
            coord.at((size_t)vertex)[1] = coordinates[1];
            coord.at((size_t)vertex)[2] = coordinates[2];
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
                const std::vector<hbm::Id>& adj = adjacencies[(size_t)*vertex_array];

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
                const std::vector<hbm::Id>& conn = *elements[(size_t)*elementsh];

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
            //if (err) {
            //    std::cout << err << std::endl;
            //    system("PAUSE");
            //    return;
            //}
            //tool->edge_length_distribution(edge_len, err);
            //if (err) {
            //    std::cout << err << std::endl;
            //    system("PAUSE");
            //    return;
            //}
            //tool->lambda_distribution(lambda, err);
            //if (err) {
            //    std::cout << err << std::endl;
            //    system("PAUSE");
            //    return;
            //}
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

    }
}