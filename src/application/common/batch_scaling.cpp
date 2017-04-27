#include "batch.h"

#include "logging.h"

#include "BodySectionPersonalizer/AnthropoModel.h"
#include "kriging/IntermediateTargetsInterface.h"

namespace piper {


    void importSimplifiedScalableModel(piper::Project & project, std::string const& filepath) {
        project.anthropoModel().clearAnthropoModel();
        project.anthropoModel().read(filepath);
        project.anthropoModel().setModel(&project.model());
    }

    void applyScalingTarget(piper::Project & project, piper::hbm::TargetList const& target, bool const& useKrigingWIntermediates) {
        // Load targets
        piper::anthropometricmodel::AnthropoModel& modelanthropo = project.anthropoModel();
        piper::hbm::HumanBodyModel& hbmref = project.model();
        if (hbmref.empty()){
            pCritical() << QStringLiteral("No model loaded, aborting.");
            return;
        }
        if (!modelanthropo.isDefined()) {
            pCritical() << "No Simplified Scalable model is defined in project. Targets can not be applied";
        }

        modelanthropo.clearTargetsValue();
        try {
            std::set<std::string> const listdim = modelanthropo.listAnthropoBodyDimension();
            // anthropometricDimension target
            std::vector<std::string> missing_dim;
            std::vector<std::string> inconsistent_rel, inconsistent_absolute;
            for (hbm::AnthropometricDimensionTarget const& bodysectiondimtarget : target.anthropometricDimension) {
                if (listdim.find(bodysectiondimtarget.name()) == listdim.end())
                    missing_dim.push_back(bodysectiondimtarget.name());
                else {
                    if (!modelanthropo.getAnthropoBodyDimension(bodysectiondimtarget.name())->setTargetValue(bodysectiondimtarget)) {
                        if (modelanthropo.getAnthropoBodyDimension(bodysectiondimtarget.name())->isScalingRelative())
                            inconsistent_rel.push_back(bodysectiondimtarget.name());
                        else
                            inconsistent_absolute.push_back(bodysectiondimtarget.name());
                    }
                }
            }
            if (missing_dim.size() > 0) {
                std::string warnmsg;
                warnmsg += "No body dimension defined on HBM for the target ";
                for (auto const& curdim : missing_dim) {
                    warnmsg += curdim;
                    warnmsg += " ";
                }
                pInfo() << INFO << warnmsg;
            }
            if (inconsistent_rel.size() > 0) {
                std::string warnmsg;
                warnmsg += "Dimensions defined as relative with inconsistent target: ";
                for (auto const& curdim : inconsistent_rel) {
                    warnmsg += curdim;
                    warnmsg += " ";
                }
                pInfo() << WARNING << warnmsg;
            }
            if (inconsistent_absolute.size() > 0) {
                std::string warnmsg;
                warnmsg += "Dimensions defined as absolute with inconsistent target: ";
                for (auto const& curdim : inconsistent_absolute) {
                    warnmsg += curdim;
                    warnmsg += " ";
                }
                pInfo() << WARNING << warnmsg;
            }
            // landmark target
            if (target.landmark.size() > 0) {// add a option in GUI to say yes orno i want to use such lmandmark targets for anthropomodel target definition
                std::list<std::string> missingland = modelanthropo.setLandmarksTarget(target.landmark);
                if (missingland.size() > 0) {
                    std::string warnmsg;
                    warnmsg += "Following landmark target doesn't not have equivalent landmarks on current model: ";
                    for (auto const& curland : missingland) {
                        warnmsg += curland;
                        warnmsg += " ";
                    }
                    pInfo() << WARNING << warnmsg;
                }
            }

        }
        catch (std::exception const& e) {
            pCritical() << "Loadings Targets: " << e.what();
        }

        project.anthropoModel().setGlobalNugget(project.moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_NUGGET_DEFAULT));
        project.anthropoModel().updateControlPoints();        

        //Apply transformation
        project.anthropoModel().getKrigingInterface()->setUseGeodesicSkin(true);
        if (useKrigingWIntermediates)
        {
            project.anthropoModel().getKrigingInterface()->setUseIntermediateBones(true);
            project.anthropoModel().getKrigingInterface()->setUseIntermediateSkin(true);

            project.anthropoModel().getKrigingInterface()->scaleHBMDenseWIntermediates(&project.model().fem().getNodes(),
                project.moduleParameter().getUInt(PARAM_MODULE_KRIG, PARAM_KRIG_SPLIT_THRESHOLD_CP),
                project.moduleParameter().getUInt(PARAM_MODULE_KRIG, PARAM_KRIG_SPLIT_THRESHOLD_AP));
        }
        else
        {
            // copy fem nodes
            piper::hbm::Nodes my_nodes = piper::hbm::Nodes(hbmref.fem().getNodes());
            project.anthropoModel().getKrigingInterface()->scaleSparseAllCPs(hbmref.fem().getNodes(), &my_nodes);
            hbmref.fem().getNodes() = my_nodes;
        }

        pInfo() << INFO << "Model updated";

    }
} // namespace piper
