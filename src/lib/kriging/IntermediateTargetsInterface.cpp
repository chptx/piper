#include "IntermediateTargetsInterface.h"

#include "anatomyDB/query.h"

#include <vtkPointData.h>
#include <vtkKdTreePointLocator.h>
#include <vtkMath.h>

using namespace piper::hbm;
using namespace Eigen;

namespace piper
{
    IntermediateTargetsInterface::IntermediateTargetsInterface(HumanBodyModel* hbmref) : m_hbm(hbmref)
    {

    }

    IntermediateTargetsInterface::~IntermediateTargetsInterface()
    {

    }

    void IntermediateTargetsInterface::setRefHBM(piper::hbm::HumanBodyModel* hbmref)
    {
        m_hbm = hbmref;
        sourcesReset();
    }

    void IntermediateTargetsInterface::resetKrigingInterface()
    {
        m_skinTransValid = false;
        m_bonesTransValid = false;
        m_decimationValid = false;
        m_nuggetsValid = false;
        m_skinAndBonesTargetPoints = NULL;
    }

    void IntermediateTargetsInterface::sourcesReset()
    {
        m_skinAndBonesPointsSrc = NULL;
        m_sourceValidEuclidSkin = false;
        m_sourceValidEuclidBones = false;
        m_sourceValidGeodesic = false;
        m_bonesNugget.clear();
        m_skinNugget.clear();
        m_cpBonesSource.clear();
        m_cpSkinSource.clear();
        m_cpBonesTarget.clear();
        m_cpSkinTarget.clear();
        resetKrigingInterface();
    }

    void IntermediateTargetsInterface::setControlPoints(InteractionControlPointSet &cpsSource,
        InteractionControlPointSet &cpsTarget, double minThresholdBone, double minThresholdSkin)
    {
        sourcesReset();
        for (auto source : cpsSource)
        {
            InteractionControlPoint *target = cpsTarget.getControlPointsSubset(source.second.name());
            if (target != NULL && target->getNbControlPt() == source.second.getNbControlPt())
            {
                VCoord coordsSource, coordsTarget;
                source.second.getCoordControlPoint(m_hbm->fem(), coordsSource);
                target->getCoordControlPoint(m_hbm->fem(), coordsTarget);
                if (source.second.getAssociationBones() >= minThresholdBone)
                {
                    m_cpBonesSource.insert(m_cpBonesSource.end(), coordsSource.begin(), coordsSource.end());
                    m_cpBonesTarget.insert(m_cpBonesTarget.end(), coordsTarget.begin(), coordsTarget.end());

                    std::vector<double> &nuggets = source.second.getWeight();
                    double globalNugget = source.second.getGlobalWeight();
                    if (nuggets.size() == coordsSource.size())
                        m_bonesNugget.insert(m_bonesNugget.end(), nuggets.begin(), nuggets.end());
                    else if (!isnan(globalNugget))
                        m_bonesNugget.insert(m_bonesNugget.end(), coordsSource.size(), globalNugget);
                    else
                        m_bonesNugget.insert(m_bonesNugget.end(), coordsSource.size(), 0);
                        
                }
                if (source.second.getAssociationSkin() >= minThresholdSkin)
                {
                    m_cpSkinSource.insert(m_cpSkinSource.end(), coordsSource.begin(), coordsSource.end());
                    m_cpSkinTarget.insert(m_cpSkinTarget.end(), coordsTarget.begin(), coordsTarget.end());
                    std::vector<double> &nuggets = source.second.getWeight();
                    double globalNugget = source.second.getGlobalWeight();
                    if (nuggets.size() == coordsSource.size())
                        m_skinNugget.insert(m_skinNugget.end(), nuggets.begin(), nuggets.end());
                    else if (!isnan(globalNugget))
                        m_skinNugget.insert(m_skinNugget.end(), coordsSource.size(), globalNugget);
                    else
                        m_skinNugget.insert(m_skinNugget.end(), coordsSource.size(), 0);
                }                
            }
        }
    }

    void IntermediateTargetsInterface::setTargetControlPoints(InteractionControlPointSet &cpsTarget, double minThresholdBone, double minThresholdSkin)
    {
        resetKrigingInterface();
        m_cpBonesTarget.clear();
        m_cpSkinTarget.clear();
        auto subsets = cpsTarget.getAllSubsets();
        for (auto target : subsets)
        {
            VCoord coordsTarget;
            target.second.getCoordControlPoint(m_hbm->fem(), coordsTarget);

            if (target.second.getAssociationBones() >= minThresholdBone)
                m_cpBonesTarget.insert(m_cpBonesTarget.end(), coordsTarget.begin(), coordsTarget.end());

            if (target.second.getAssociationSkin() >= minThresholdSkin)
                m_cpSkinTarget.insert(m_cpSkinTarget.end(), coordsTarget.begin(), coordsTarget.end());
        }
    }

    void IntermediateTargetsInterface::setUseGeodesicSkin(bool usegeo)
    {
        if (usegeo != m_useGeodesicSkin)
        {
            m_useGeodesicSkin = usegeo;
            m_skinTransValid = false;
        }
    }

    double IntermediateTargetsInterface::getNuggetBoneWeight()
    {
        return m_nuggetBoneWeight;
    }

    double IntermediateTargetsInterface::getDecimationRadius()
    {
        return m_deciRadius;
    }

    double IntermediateTargetsInterface::getDecimationDeviation()
    {
        return m_deciDeviation;
    }

    void IntermediateTargetsInterface::setDecimationRadius(double radius)
    {
        if (radius != m_deciRadius)
        {
            m_deciRadius = radius;
            m_decimationValid = false;
            m_nuggetsValid = false;
        }
    }

    void IntermediateTargetsInterface::setDecimationDeviation(double deviation)
    {
        if (deviation != m_deciRadius)
        {
            m_deciDeviation = deviation;
            m_decimationValid = false;
            m_nuggetsValid = false;
        }
    }

    void IntermediateTargetsInterface::setNuggetBoneWeight(double weight)
    {
        if (weight >= 0 && weight <= 1)
        {
            m_nuggetBoneWeight = weight;
            m_nuggetsValid = false;
        }
    }

    void IntermediateTargetsInterface::setNuggetScale(double scale)
    {
        if (m_nuggetScale != scale)
        {
            m_nuggetScale = scale;
            m_nuggetsValid = false;
        }
    }

    double IntermediateTargetsInterface::getNuggetScale()
    {
        return m_nuggetScale;
    }

    void IntermediateTargetsInterface::setUseDefaultNugget(bool useDefault)
    {
        m_useDefaultNugget = useDefault;
    }

    bool IntermediateTargetsInterface::getUseDefaultNugget()
    {
        return m_useDefaultNugget;
    }


    void IntermediateTargetsInterface::setGeoDistancePrecision(double precision)
    {
        if (precision != m_geodesicPrecision)
        {
            m_geodesicPrecision = precision;
            m_krigingGeodesic.SetGeodesicPrecision(precision);
        }
    }

    double IntermediateTargetsInterface::getGeoDistancePrecision()
    {
        return m_geodesicPrecision;
    }

    void IntermediateTargetsInterface::scaleSkin()
    {
        if (!m_skinTransValid)
        {
            vtkSmartPointer<vtkPolyData> skinMesh = m_hbm->fem().getFEModelVTK()->getSkin(false, m_hbm->metadata().entities(), m_hbm->fem());
            initDeformation(true, m_useGeodesicSkin ? skinMesh : NULL);
            vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(skinMesh->GetPointData()->GetArray("nid"));
            if (m_skinAndBonesPointsSrc == NULL) // if its not null, m_skinSource must have already been created -> don't do it again
            {
                m_skinSource.clear();
                for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
                {
                    NodePtr n = std::make_shared<Node>(); // make a copy of the node so that we can re-index it
                    NodePtr nOrig = m_hbm->fem().getNodes().getEntity(nid->GetValue(i));
                    n->setCoord(nOrig->getCoordX(), nOrig->getCoordY(), nOrig->getCoordZ());
                    n->setId(i); // set the index == vtk index so that the it is ensured that the order of the nodes is the same in the mesh as in the m_source array
                    // we could get the nids directly from HBM, but we need to construct the VTK representation of skin anyway, so it doesn't matter which one we use
                    m_skinSource.setEntity(n);
                }
            }
            m_skinTransformed.clear();
            m_skinTransformed.makeCopy(m_skinSource);
            if (m_useGeodesicSkin)
            {
                m_krigingGeodesic.krigingDeformer->modelDebug = m_hbm->fem().getFEModelVTK()->getVTKMesh();
                m_krigingGeodesic.applyDeformation(m_skinSource, &m_skinTransformed);
            }
            else
                m_krigingEuclidSkin.applyDeformation(m_skinSource, &m_skinTransformed);
            m_skinTransValid = true;
        }
    }

    vtkSmartPointer<vtkPolyData> IntermediateTargetsInterface::getScaledSkin()
    {
        vtkSmartPointer<vtkPolyData> skinMesh = m_hbm->fem().getFEModelVTK()->getSkin(false, m_hbm->metadata().entities(), m_hbm->fem());
        vtkSmartPointer<vtkPolyData> skinMeshScaled = vtkSmartPointer<vtkPolyData>::New();
        skinMeshScaled->DeepCopy(skinMesh);
        for (NodePtr n : m_skinTransformed)
            skinMeshScaled->GetPoints()->SetPoint(n->getId(), n->getCoordX(), n->getCoordY(), n->getCoordZ());
        return skinMeshScaled;
    }

    void IntermediateTargetsInterface::createNuggetMapSkin(vtkSmartPointer<vtkPolyData> skinMesh)
    {
        if ((vtkIdType)smartNuggets.size() >= skinMesh->GetNumberOfPoints() && m_smartUseSkin)
        {
            vtkSmartPointer<vtkDoubleArray> nuggetMap = vtkSmartPointer<vtkDoubleArray>::New();
            nuggetMap->SetNumberOfTuples(skinMesh->GetNumberOfPoints());
            nuggetMap->SetNumberOfComponents(1);
            nuggetMap->SetName(_PIPER_NUGGET_MAP);
            nuggetMap->FillComponent(0, 1);
            skinMesh->GetPointData()->AddArray(nuggetMap);
            vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(skinMesh->GetPointData()->GetArray("nid"));
            std::map<Id, vtkIdType> inverseNid;
            for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
                inverseNid[nid->GetValue(i)] = i;
            size_t i = 0;
            for (NodePtr n : m_skinTransformed)
            {
                vtkIdType id = inverseNid[n->getId()];
                if (!mapRejected[i + m_bonesTransformed.size()])
                    nuggetMap->SetValue(id, smartNuggets[i + m_bonesTransformed.size()]); // skin nuggets are after bone nuggets -> offset by number of bone control points
                i++;
            }
        }
    }

    void IntermediateTargetsInterface::createDecimationMapSkin(vtkSmartPointer<vtkPolyData> skinMesh)
    {
        if (m_smartUseSkin && m_decimationValid)
        {
            vtkSmartPointer<vtkBitArray> deciMap = vtkSmartPointer<vtkBitArray>::New();
            deciMap->SetNumberOfTuples(skinMesh->GetNumberOfPoints());
            deciMap->SetNumberOfComponents(1);
            deciMap->SetName(_PIPER_DECIMATION_MAP);
            deciMap->FillComponent(0, IS_PRIMITIVE_SELECTED);
            skinMesh->GetPointData()->AddArray(deciMap);
            vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(skinMesh->GetPointData()->GetArray("nid"));
            std::map<Id, vtkIdType> inverseNid;
            for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
                inverseNid[nid->GetValue(i)] = i;
            size_t i = 0;
            for (NodePtr n : m_skinTransformed)
            {
                vtkIdType id = inverseNid[n->getId()];
                if (mapRejected[i + m_bonesTransformed.size()])// skin nodes are after bone -> offset by number of bone control points
                    deciMap->SetValue(id, IS_NOT_PRIMITIVE_SELECTED);
                i++;
            }
        }
    }

    vtkSmartPointer<vtkDoubleArray> IntermediateTargetsInterface::createNuggetMapBones()
    {
        if (m_smartUseBones && !smartNuggets.empty() && !m_useDefaultNugget)
        {
            vtkSmartPointer<vtkDoubleArray> nuggetMap = vtkSmartPointer<vtkDoubleArray>::New();
            vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(m_hbm->fem().getFEModelVTK()->getVTKMesh()->GetPointData()->GetArray("nid"));
            nuggetMap->SetNumberOfTuples(nid->GetNumberOfTuples());
            nuggetMap->SetNumberOfComponents(1);
            nuggetMap->SetName(_PIPER_NUGGET_MAP);
            nuggetMap->FillComponent(0, 1);
            std::map<Id, vtkIdType> inverseNid;
            for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
                inverseNid[nid->GetValue(i)] = i;
            size_t i = 0;
            for (NodePtr n : m_bonesTransformed)
            {
                vtkIdType id = inverseNid[n->getId()];
                if (!mapRejected[i])
                    nuggetMap->SetValue(id, smartNuggets[i]);
                i++;
            }
            return nuggetMap;
        }
        return NULL;
    }

    vtkSmartPointer<vtkBitArray> IntermediateTargetsInterface::createDecimationMapBones()
    {
        if (m_smartUseBones && m_decimationValid)
        {
            vtkSmartPointer<vtkBitArray> deciMap = vtkSmartPointer<vtkBitArray>::New();
            vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(m_hbm->fem().getFEModelVTK()->getVTKMesh()->GetPointData()->GetArray("nid"));
            deciMap->SetNumberOfTuples(nid->GetNumberOfTuples());
            deciMap->SetNumberOfComponents(1);
            deciMap->SetName(_PIPER_DECIMATION_MAP);
            deciMap->FillComponent(0, IS_PRIMITIVE_SELECTED);
            std::map<Id, vtkIdType> inverseNid;
            for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
                inverseNid[nid->GetValue(i)] = i;
            size_t i = 0;
            for (NodePtr n : m_bonesTransformed)
            {
                vtkIdType id = inverseNid[n->getId()];
                if (mapRejected[i])
                    deciMap->SetValue(id, IS_NOT_PRIMITIVE_SELECTED);
                i++;
            }
            return deciMap;
        }
        return NULL;
    }

    boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> IntermediateTargetsInterface::getScaledBones()
    {
        boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> ret;
        vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(m_hbm->fem().getFEModelVTK()->getVTKMesh()->GetPointData()->GetArray("nid"));
        boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> *entities = m_hbm->fem().getFEModelVTK()->getVTKEntityMesh();
        // use the same points array for all bones
        vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
        points->DeepCopy(m_hbm->fem().getFEModelVTK()->getVTKMesh()->GetPoints());
        std::map<Id, vtkIdType> inverseNid;
        for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
            inverseNid[nid->GetValue(i)] = i;
        for (NodePtr n : m_bonesTransformed)
            points->SetPoint(inverseNid[n->getId()], n->getCoordX(), n->getCoordY(), n->getCoordZ());
        for (auto &ent : *entities)
        {
            if (anatomydb::isBone(ent.first))
            {
                vtkSmartPointer<vtkUnstructuredGrid> e = vtkSmartPointer<vtkUnstructuredGrid>::New();
                e->ShallowCopy(ent.second);
                e->SetPoints(points);
                ret[ent.first] = e;
            }
        }
        return ret;
    }

    void IntermediateTargetsInterface::scaleBones()
    {
        if (!m_bonesTransValid)
        {
            initDeformation(false);
            VId boneNodeIds = m_hbm->findBoneNodes(true, false, true); // let's use only the surface of the bones, i.e. only 2D elements
            if (m_skinAndBonesPointsSrc == NULL) // else it has already been done -> don't do it again
            {
                m_bonesSource.clear();
                for (Id id : boneNodeIds)
                    m_bonesSource.setEntity(m_hbm->fem().getNodes().getEntity(id));
            }
            m_bonesTransformed.clear();
            m_bonesTransformed.makeCopy(m_bonesSource);
            m_krigingEuclidBones.applyDeformation(m_bonesSource, &m_bonesTransformed);
            m_bonesTransValid = true;
        }
    }

    void IntermediateTargetsInterface::preprocessSmartKriging()
    {
        if (m_skinAndBonesPointsSrc == NULL || m_skinAndBonesTargetPoints == NULL)
        {
            if (m_smartUseSkin)
                scaleSkin();
            else
            {
                m_skinSource.clear();
                m_skinTransformed.clear();
            }
            if (m_smartUseBones)
                scaleBones();
            else
            {
                m_bonesSource.clear();
                m_bonesTransformed.clear();
            }
            vtkIdType id = 0;
            if (m_skinAndBonesPointsSrc == NULL)
            {
                // we have to create a vtk representation for the bone nodes
                m_skinAndBonesPointsSrc = vtkSmartPointer<vtkPoints>::New();
                m_skinAndBonesPointsSrc->SetNumberOfPoints(m_bonesSource.size() + m_skinSource.size());
                for (NodePtr &n : m_bonesSource)
                    m_skinAndBonesPointsSrc->SetPoint(id++, n->getCoordX(), n->getCoordY(), n->getCoordZ());
                for (NodePtr &n : m_skinSource)
                    m_skinAndBonesPointsSrc->SetPoint(id++, n->getCoordX(), n->getCoordY(), n->getCoordZ());
            }
            // create also the target points
            m_skinAndBonesTargetPoints = vtkSmartPointer<vtkPoints>::New();
            m_skinAndBonesTargetPoints->SetNumberOfPoints(m_bonesTransformed.size() + m_skinTransformed.size());
            id = 0;
            // write down target positions to the target mesh
            for (std::shared_ptr<Node> n : m_bonesTransformed)
                m_skinAndBonesTargetPoints->SetPoint(id++, n->getCoordX(), n->getCoordY(), n->getCoordZ());
            for (std::shared_ptr<Node> n : m_skinTransformed)
                m_skinAndBonesTargetPoints->SetPoint(id++, n->getCoordX(), n->getCoordY(), n->getCoordZ());


            mapRejected.clear();
            mapRejected.resize(m_skinAndBonesTargetPoints->GetNumberOfPoints());
            std::fill(mapRejected.begin(), mapRejected.end(), false);

            smartNuggets.clear();
            smartNuggets.resize(m_skinAndBonesTargetPoints->GetNumberOfPoints());
            std::fill(smartNuggets.begin(), smartNuggets.end(), 0);
        }
    }

    void IntermediateTargetsInterface::decimateCtrlPoints()
    {
        if (!m_decimationValid)
        {
            preprocessSmartKriging();

            vtkSmartPointer<vtkPolyData> skinAndBonesSrc = vtkSmartPointer<vtkPolyData>::New();
            skinAndBonesSrc->SetPoints(m_skinAndBonesPointsSrc);
            vtkSmartPointer<vtkKdTreePointLocator> pointSrcLoc = vtkSmartPointer<vtkKdTreePointLocator>::New();
            pointSrcLoc->SetDataSet(skinAndBonesSrc);
            pointSrcLoc->BuildLocator();

            double curPointSrc[3], curPointTarget[3], curPointDisplacement[3], avgDisplacement[3], tempTarget[3], tempSource[3], tempDisplacement[3];
            vtkSmartPointer<vtkIdList> neighbors = vtkSmartPointer<vtkIdList>::New();
            vtkIdType *randomOrder = new vtkIdType[skinAndBonesSrc->GetNumberOfPoints()];
            for (vtkIdType i = 0; i < skinAndBonesSrc->GetNumberOfPoints(); i++)
                randomOrder[i] = i;
            std::random_shuffle(&randomOrder[0], &randomOrder[skinAndBonesSrc->GetNumberOfPoints()]);
            for (vtkIdType k = 0; k < skinAndBonesSrc->GetNumberOfPoints(); k++)
            {
                vtkIdType i = randomOrder[k];
                m_skinAndBonesPointsSrc->GetPoint(i, curPointSrc);
                m_skinAndBonesTargetPoints->GetPoint(i, curPointTarget);
                vtkMath::Subtract(curPointTarget, curPointSrc, curPointDisplacement);
                pointSrcLoc->FindPointsWithinRadius(m_deciRadius, curPointSrc, neighbors);
                for (int axis = 0; axis < 3; axis++)
                    avgDisplacement[axis] = 0;
                double distSum = 0;
                for (vtkIdType j = 0; j < neighbors->GetNumberOfIds(); j++)
                {
                    if (mapRejected[neighbors->GetId(j)] || neighbors->GetId(j) == i)
                        continue;
                    m_skinAndBonesPointsSrc->GetPoint(neighbors->GetId(j), tempSource);
                    m_skinAndBonesTargetPoints->GetPoint(neighbors->GetId(j), tempTarget);
                    double distWeight = vtkMath::Distance2BetweenPoints(tempSource, curPointSrc); // weigh by inverse distance
                    if (distWeight < DBL_EPSILON)
                        continue;
                    distWeight = 1 / distWeight;
                    vtkMath::Subtract(tempTarget, tempSource, tempDisplacement);
                    distSum += distWeight;
                    vtkMath::MultiplyScalar(tempDisplacement, distWeight);
                    vtkMath::Add(avgDisplacement, tempDisplacement, avgDisplacement);
                }
                if (distSum != 0)
                {
                    vtkMath::MultiplyScalar(avgDisplacement, 1 / distSum); // average the weights
                    double deviationFromAvg = sqrt(vtkMath::Distance2BetweenPoints(avgDisplacement, curPointDisplacement));
                    if (deviationFromAvg <= m_deciDeviation)
                        mapRejected[i] = true;
                }
            }
            delete[]randomOrder;
            m_decimationValid = true;
            m_nuggetsValid = false;
        }
    }

    void IntermediateTargetsInterface::computeNuggetsSmartKriging()
    {
        if (!m_nuggetsValid && !m_useDefaultNugget)
        {
            preprocessSmartKriging();

            vtkSmartPointer<vtkKdTreePointLocator> pointTargetLoc = vtkSmartPointer<vtkKdTreePointLocator>::New();
            vtkSmartPointer<vtkPolyData> skinAndBonesTarget = vtkSmartPointer<vtkPolyData>::New();
            skinAndBonesTarget->SetPoints(m_skinAndBonesTargetPoints);
            pointTargetLoc->SetDataSet(skinAndBonesTarget);
            pointTargetLoc->BuildLocator();

            vtkSmartPointer<vtkIdList> neighbors = vtkSmartPointer<vtkIdList>::New();
            double curPointSrc[3], curPointTarget[3], curPointDisplacement[3], avgDisplacementSkin[3], avgDisplacementBone[3], tempTarget[3], tempSource[3], tempDisplacement[3];
            for (vtkIdType i = 0; i < skinAndBonesTarget->GetNumberOfPoints(); i++)
            {
                if (!mapRejected[i])
                {
                    for (int axis = 0; axis < 3; axis++)
                    {
                        avgDisplacementBone[axis] = 0;
                        avgDisplacementSkin[axis] = 0;
                    }
                    double avgDistanceSkin = 0, avgDistanceBone = 0;
                    double distSumSkin = 0, distSumBone = 0;
                    m_skinAndBonesPointsSrc->GetPoint(i, curPointSrc);
                    m_skinAndBonesTargetPoints->GetPoint(i, curPointTarget);
                    pointTargetLoc->FindPointsWithinRadius(m_deciRadius, curPointSrc, neighbors);
                    vtkMath::Subtract(curPointTarget, curPointSrc, curPointDisplacement);
                    for (vtkIdType j = 0; j < neighbors->GetNumberOfIds(); j++)
                    {
                        if (mapRejected[neighbors->GetId(j)] || neighbors->GetId(j) == i)
                            continue;
                        m_skinAndBonesPointsSrc->GetPoint(neighbors->GetId(j), tempSource);
                        m_skinAndBonesTargetPoints->GetPoint(neighbors->GetId(j), tempTarget);
                        double distWeight = vtkMath::Distance2BetweenPoints(tempSource, curPointSrc); // weigh by inverse distance
                        if (distWeight < DBL_EPSILON)
                            continue;
                        bool isABone = neighbors->GetId(j) < (vtkIdType)m_bonesTransformed.size();
                        distWeight = 1 / distWeight;
                        vtkMath::Subtract(tempTarget, tempSource, tempDisplacement);
                        if (isABone)
                        {
                            distSumBone += distWeight;
                            avgDistanceBone += sqrt(vtkMath::Distance2BetweenPoints(tempDisplacement, curPointDisplacement)) * distWeight;
                        }
                        else
                        {
                            distSumSkin += distWeight;
                            avgDistanceSkin += sqrt(vtkMath::Distance2BetweenPoints(tempDisplacement, curPointDisplacement)) * distWeight;
                        }
                        vtkMath::MultiplyScalar(tempDisplacement, distWeight);
                        vtkMath::Add((isABone ? avgDisplacementBone : avgDisplacementSkin), tempDisplacement, (isABone ? avgDisplacementBone : avgDisplacementSkin));
                    }
                    if (distSumSkin != 0)
                    {
                        //vtkMath::MultiplyScalar(avgDisplacementSkin, 1 / distSumSkin); // average the weights
                        // vtkMath::Add(avgDisplacementSkin, curPointSrc, avgDisplacementSkin); // avgDisplacement becomes avgTarget
                        //deviationFromAvgSkin = sqrt(vtkMath::Distance2BetweenPoints(avgDisplacementSkin, curPointTarget));
                        avgDistanceSkin /= distSumSkin;
                    }
                    if (distSumBone != 0)
                    {
                        // vtkMath::MultiplyScalar(avgDisplacementBone, 1 / distSumBone); // average the weights
                        // vtkMath::Add(avgDisplacementBone, curPointSrc, avgDisplacementBone); // avgDisplacement becomes avgTarget
                        // deviationFromAvgBone = sqrt(vtkMath::Distance2BetweenPoints(avgDisplacementBone, curPointTarget));
                        avgDistanceBone /= distSumBone;
                    }
                    //curNugget = -((nuggetBoneToSkinWeight * deviationFromAvgBone) + ((1 - nuggetBoneToSkinWeight) * deviationFromAvgSkin));
                    smartNuggets[i] = -m_nuggetScale * ((m_nuggetBoneWeight * avgDistanceBone) + ((1 - m_nuggetBoneWeight) * avgDistanceSkin));
                }
            }
            m_nuggetsValid = true;
        }
    }

    void IntermediateTargetsInterface::scaleHBMDenseWIntermediates(piper::hbm::Nodes* outputNodes,
        unsigned int boxSplitCP, unsigned int boxSplitAll, double globalNugget)
    {
        decimateCtrlPoints();
        computeNuggetsSmartKriging();
        // now use the obtained out-points as control points and deform everything
        vtkSmartPointer<vtkUnstructuredGrid> sourceModel = m_hbm->fem().getFEModelVTK()->getVTKMesh();
        vtkSmartPointer<vtkUnstructuredGrid> targetModel = vtkSmartPointer<vtkUnstructuredGrid>::New();
        targetModel->DeepCopy(sourceModel);
        std::map<Id, vtkIdType> inverseNid;
        vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(sourceModel->GetPointData()->GetArray("nid")); // get nid of all the points now
        vtkSmartPointer<vtkPolyData> skinMesh = m_hbm->fem().getFEModelVTK()->getSkin(false, m_hbm->metadata().entities(), m_hbm->fem());
        vtkSmartPointer<vtkIdTypeArray> skinNid = vtkIdTypeArray::SafeDownCast(skinMesh->GetPointData()->GetArray("nid"));
        for (vtkIdType i = 0; i < sourceModel->GetNumberOfPoints(); i++)
            inverseNid[nid->GetValue(i)] = i;

        // write down target positions to the target mesh
        for (std::shared_ptr<Node> n : m_bonesTransformed)
            targetModel->GetPoints()->SetPoint(inverseNid[n->getId()], n->getCoordX(), n->getCoordY(), n->getCoordZ());
        for (std::shared_ptr<Node> n : m_skinTransformed)
            targetModel->GetPoints()->SetPoint(inverseNid[skinNid->GetValue(n->getId())], n->getCoordX(), n->getCoordY(), n->getCoordZ());

        VId controlNodeCandidates;
        boost::container::vector<double> ctrlPtWeight;
        ctrlPtWeight.resize(targetModel->GetNumberOfPoints());
        std::fill(ctrlPtWeight.begin(), ctrlPtWeight.end(), globalNugget); // set the global nugget to all points as default
        for (size_t i = 0; i < mapRejected.size(); i++)
        {
            if (!mapRejected[i])
            {
                vtkIdType indexInOrigMesh = 0;
                if (i < m_bonesTransformed.size()) // it's a bone point, look up it's ID in the bonesTransformed/bonesSource vector
                {
                    auto iter = m_bonesTransformed.begin();
                    std::advance(iter, i);
                    indexInOrigMesh = inverseNid[iter->get()->getId()];
                }
                else // it's a skin
                {
                    auto iter = m_skinTransformed.begin();
                    std::advance(iter, i - m_bonesTransformed.size());
                    indexInOrigMesh = inverseNid[skinNid->GetValue(iter->get()->getId())];
                }
                controlNodeCandidates.push_back(indexInOrigMesh);
                if (!m_useDefaultNugget)
                    ctrlPtWeight[indexInOrigMesh] = smartNuggets[i];
            }
        }

        // detect penetration to set higher nugget in areas where they occur
        /*     double penetrationNuggetFactor = 5;
        boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> *entities = m_hbm->fem().getFEModelVTK()->getVTKEntityMesh();
        for (auto entity : *entities)
        {
        if (anatomydb::isBone(entity.first))
        {
        // obtain surface of the bone
        vtkSmartPointer<vtkDataSetSurfaceFilter> extractor = vtkSmartPointer<vtkDataSetSurfaceFilter>::New();
        extractor->SetPassThroughPointIds(true);
        extractor->UseStripsOff();
        extractor->SetInputDataObject(entity.second);
        if (vtkSelectionTools::SelectIntersectingPoints(extractor->GetOutput(), skinMesh))
        {
        // process the bone intersection - the skin intersection will be dealt with later once all bones are processed
        vtkSmartPointer<vtkBitArray> sel_prim = vtkSelectionTools::ObtainSelectionArrayPoints(extractor->GetOutput(), false);
        vtkSmartPointer<vtkIdTypeArray> bonePointsMap = vtkIdTypeArray::SafeDownCast(extractor->GetOutput()->GetPointData()->GetArray(ORIGINAL_POINT_IDS));
        for (vtkIdType i = 0; i < sel_prim->GetNumberOfTuples(); i++)
        {
        if (sel_prim->GetValue(i) == IS_PRIMITIVE_SELECTED)
        ctrlPtWeight[bonePointsMap->GetValue(i)] *= penetrationNuggetFactor;
        }
        }
        }
        }
        // process skin intersections
        vtkSelectionTools::ObtainSelectionArrayPoints(skinMesh, false);
        vtkSmartPointer<vtkBitArray> sel_prim = vtkSelectionTools::ObtainSelectionArrayPoints(skinMesh, false);
        vtkSmartPointer<vtkIdTypeArray> skinNid = vtkIdTypeArray::SafeDownCast(skinMesh->GetPointData()->GetArray("nid"));
        for (vtkIdType i = 0; i < sel_prim->GetNumberOfTuples(); i++)
        {
        if (sel_prim->GetValue(i) == IS_PRIMITIVE_SELECTED)
        ctrlPtWeight[inverseNid[skinNid->GetValue(i)]] *= penetrationNuggetFactor;
        }*/

        std::cout << "skin nodes: " << m_skinTransformed.size() << ", bone nodes: " << m_bonesTransformed.size()
            << ", control points after decimation: " << controlNodeCandidates.size() << std::endl;

        std::vector<bool> fixedNodes;
        fixedNodes.resize(targetModel->GetNumberOfPoints());
        std::fill(fixedNodes.begin(), fixedNodes.end(), false); // don't fix anything
        boost::container::vector<vtkOBBNodePtr> OBBNodes;
        // build a bounding box of the entire geometry. The simplest solution would be to use minDouble/maxDouble as boundaries,
        // but let's not do this to avoid numerical instability. Instead build an axis-aligned bounding box using the bounds of the polydata
        vtkOBBNodePtr OBB = std::make_shared<vtkOBBNodeWNeighbors>();
        double *bounds = targetModel->GetBounds();
        for (int i = 0; i < 3; i++)
        {
            OBB->Corner[i] = bounds[i * 2];
            OBB->Axes[i][0] = i == 0 ? (bounds[1] - bounds[0]) : 0;
            OBB->Axes[i][1] = i == 1 ? (bounds[3] - bounds[2]) : 0;
            OBB->Axes[i][2] = i == 2 ? (bounds[5] - bounds[4]) : 0;
        }
        OBBNodes.push_back(OBB);
        std::cout << "computing final kriging system" << std::endl;
        m_krigingEuclidBones.applyDeformationInABox(targetModel, sourceModel->GetPoints(), controlNodeCandidates, fixedNodes,
            ctrlPtWeight, OBBNodes, true, false, boxSplitCP, boxSplitAll, 0);
        std::cout << "computed" << std::endl;
        Nodes src = m_hbm->fem().getNodes();
        outputNodes->clear();
        outputNodes->makeCopy(src);
        for (std::shared_ptr<Node> n : *outputNodes)
        {
            double *point = targetModel->GetPoint(inverseNid[n->getId()]);
            n->setCoord(point[0], point[1], point[2]);
        }
    }

    void IntermediateTargetsInterface::scaleSparseAllCPs(piper::hbm::Nodes& srcNodes, piper::hbm::Nodes* outputNodes) {
        m_sourceValidEuclidBones = false; // ensure the control points will be set in initDeformation
        VCoord concatCPsSource, concatCPsTarget;
        std::vector<double> concatNuggets;
        concatCPsSource.insert(concatCPsSource.begin(), m_cpBonesSource.begin(), m_cpBonesSource.end());
        concatCPsSource.insert(concatCPsSource.end(), m_cpSkinSource.begin(), m_cpSkinSource.end());
        concatCPsTarget.insert(concatCPsTarget.begin(), m_cpBonesTarget.begin(), m_cpBonesTarget.end());
        concatCPsTarget.insert(concatCPsTarget.end(), m_cpSkinTarget.begin(), m_cpSkinTarget.end());
        concatNuggets.insert(concatNuggets.begin(), m_bonesNugget.begin(), m_bonesNugget.end());
        concatNuggets.insert(concatNuggets.end(), m_skinNugget.begin(), m_skinNugget.end());
        m_krigingEuclidBones.setControlPoints(concatCPsSource, concatCPsTarget, concatNuggets);
        m_krigingEuclidBones.compute(true, KrigingPiperInterface::krigingDuplPointLimit);
        m_krigingEuclidBones.applyDeformation(srcNodes, outputNodes);
    }

    void IntermediateTargetsInterface::initDeformation(bool isSkin, vtkSmartPointer<vtkPolyData> surface)
    {
        if (surface == NULL)
        {
            if (isSkin)
            {
                if (m_sourceValidEuclidSkin)
                    m_krigingEuclidSkin.setTargetControlPoints(m_cpSkinTarget);
                else
                {
                    m_krigingEuclidSkin.setControlPoints(m_cpSkinSource, m_cpSkinTarget, m_skinNugget);
                    m_sourceValidEuclidSkin = true;
                }
                std::cout << "setted up skin euclid deformation, # control points: " << m_cpSkinSource.size() << std::endl;
                m_krigingEuclidSkin.compute(true, KrigingPiperInterface::krigingDuplPointLimit);
            }
            else
            {
                if (m_sourceValidEuclidBones)
                    m_krigingEuclidBones.setTargetControlPoints(m_cpBonesTarget);
                else
                {
                    m_krigingEuclidBones.setControlPoints(m_cpBonesSource, m_cpBonesTarget, m_bonesNugget);
                    m_sourceValidEuclidBones = true;
                }
                std::cout << "setted up bones euclid deformation, # control points: " << m_cpBonesSource.size() << std::endl;
                m_krigingEuclidBones.compute(true, KrigingPiperInterface::krigingDuplPointLimit);
            }
        }
        else
        {
            if (m_sourceValidGeodesic)
                m_krigingGeodesic.setTargetControlPoints(m_cpSkinTarget);
            else
            {
                m_krigingGeodesic.setControlPoints(m_cpSkinSource, m_cpSkinTarget, m_skinNugget, surface);
                m_sourceValidGeodesic = true;
            }
            std::cout << "setted up skin deformation, # control points: " << m_cpSkinSource.size() << std::endl;
            m_krigingGeodesic.SetGeodesicPrecision(m_geodesicPrecision);
            m_krigingGeodesic.compute(false); // the duplications are already checked-for in this version of setControlPoints (using the same DuplPointsLimit) - no need to check for them again
        }
    }
}

