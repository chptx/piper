#ifndef BODY_DIMENSION_PERSONALIZING
#define BODY_DIMENSION_PERSONALIZING
#include <map>
#include <Eigen/Dense>
#include <memory>
#include <vector>
#include <set>
#include <string>

using namespace Eigen;

class BodyGraphNode { //TODOThomas : voir si eventuellement on peut forcer la construction des node uniquement par la classe graph (en mettant les constructeur protected et avec des friend class)
public:
    BodyGraphNode(std::shared_ptr<std::vector<VectorXd > > ctrlPtCoordsVecPtr);
    BodyGraphNode(std::string name,  std::shared_ptr<std::vector<VectorXd > > ctrlPtCoordsVecPtr, BodyGraphNode* parent, unsigned int originId, bool isOrphan);
    BodyGraphNode(std::string name,  std::shared_ptr<std::vector<VectorXd > > ctrlPtCoordsVecPtr, BodyGraphNode* parent, const Ref<const VectorXd > origin, bool isOrphan);  ///origin should be in parent node coordinate system (ie global if orphan=true)
    BodyGraphNode(std::string name,  std::shared_ptr<std::vector<VectorXd > > ctrlPtCoordsVecPtr, BodyGraphNode* parent, unsigned int originId, bool isOrphan, const Ref<const MatrixXd > frame, const Ref<const MatrixXd > transform);
    BodyGraphNode(std::string name,  std::shared_ptr<std::vector<VectorXd > > ctrlPtCoordsVecPtr, BodyGraphNode* parent, const Ref<const VectorXd > origin, bool isOrphan, const Ref<const MatrixXd > frame, const Ref<const MatrixXd > transform);
    
    void setFrame(const Ref<const MatrixXd > frame);
    void setTransform(const Ref<const MatrixXd > transform);
    void setOrigin( unsigned int originId);
    void setOrigin( const Ref<const VectorXd > origin);

    void addPoint(unsigned int id); //add a global coords point to this bodygraphnode, => stores it as a local point
    void recomputeMatricesNPointsLocalCoord(); //if Origin or frame was changed after inserting points into the graphnode, calling this method would recompute local coordinates of the points for the new frame being set
    void update(const Ref<const MatrixXd > parentTransform); //should it be const or not const ?
    
    bool isOrphan();
    bool isOriginAnId();

protected:
    Ref<const MatrixXd> getLocalToAbsoluteMatrix() ;
    void addChild(std::shared_ptr<BodyGraphNode > child);
    void addOrphanChild(std::shared_ptr<BodyGraphNode > child);

private:
    void init(const Ref<const MatrixXd > frame, const Ref<const MatrixXd > transform);

    void computeLocalGlobalMatrices();
    void computeChildrenLocalGlobalMatrices();

private:
    unsigned int _originCoordId; /// origin node id when the the origin is a landmark, (if current bodygraphnode is an orphan)
    VectorXd _origin; /// origin coordinate vector3 in parent reference frame (if current bodygraphnode is not an orphan)
    MatrixXd _frame; /// frame orientation 3x3 matrix 
    MatrixXd _transform; /// transformation 4x4 matrix to apply to current node in local coordinate system

    MatrixXd _localToParentMat; /// transformation matrix from local to parent (combination of origin + frame - either to global or parent coordinate system depending on whether the bodygraphnode is an orphan or not)
    MatrixXd _parentToLocalMat; /// transformation matrix from parent to local (combination of origin + frame - either from global or parent coordinate system depending on whether the bodygraphnode is an orphan or not)

    std::map<unsigned int, VectorXd> _localPoints; //ou map ou set : points appartenant à ce bodygraphnode / le map aurait son interet si on conserve la coordonnee locale du point et qu'on ne met pas directement a jour la coord absolue
    //std::set<unsigned int> _localPoints;

    std::string _name;
    bool _isOrphan;
    bool _isOriginAnId;

    std::shared_ptr<std::vector<VectorXd > > _ctrlPtCoordsVecPtr;
    BodyGraphNode* _parent; ///ptr to the parent node
    std::vector<std::shared_ptr<BodyGraphNode > > _children; ///vector of children ptr ; 
    std::vector<std::shared_ptr<BodyGraphNode > > _orphanChildren;  ///vector of orphan children ptr ; an orphan child is similar to a root child node (therefore not affected by its parent transformation), except that its update is enforced to be called after current bodygraphnode update (more precisely after current bodygraphnode points have been updated => because the origin will be affected but not the points) ; 

    friend class BodyGraph;
};

class BodyGraph {
public :


    BodyGraph();

    BodyGraphNode& addNode(BodyGraphNode & parent, std::string entityDimName, std::string originLandmarkName, bool orphan);
    BodyGraphNode& addNode(BodyGraphNode & parent, std::string entityDimName, unsigned int originLandmarkId, bool orphan);

    std::shared_ptr<BodyGraphNode > getNode(std::string entityDimName);

public:
     std::map<std::string,unsigned int > m_landmarkNameIds; // est ce que c'est un map ou pas ?
    std::map<std::string, std::vector<unsigned int> > m_entitiesCtrlPtIds; // est ce que c'est un map ou pas ?

    //std::vector<VectorXd> ctrlPtSourceCoords; // est ce que c'est un vecteur ou pas ? 
    //std::vector<VectorXd> ctrlPtTargetCoords; 
    // => quid des multiples landmark name pour un même point 
    // => quid des id piper 
    // => il faudra nécessairement qu'un landmark ou control point puisse avoir soit un name string soit un id ? en tout cas toujours un id de point + un name 
    //TODOThomasD : revoir les définitions de landmark et control point, et la maniere dont sont définis les id / name ; si un control point est un groupe de node ou contient des coords etc
   // TODOThomasD : aussi prévoir le fait que des landmarks auront un nom, et des pt de control auront probablement pas de nom mais un ensemble attaché à une entité etc
    std::shared_ptr<BodyGraphNode> _root;

//private :
    std::shared_ptr<std::vector<VectorXd > > _ctrlPtSrcCoordsVecPtr;
    std::shared_ptr<std::vector<VectorXd > > _ctrlPtTargetCoordsVecPtr;
private :
    std::map<std::string,std::shared_ptr<BodyGraphNode> > m_graphNodes;
};

void leastSquarePlane(Ref<MatrixXd> pts, VectorXd& ABC, double D, double R, MatrixXd& ptsP );

#endif