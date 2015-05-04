#include "IdGenerator.inl"
#include "hbm/HumanBodyModel.h"

template class piper::hbm::IdGenerator<piper::hbm::Node>;
template class piper::hbm::IdGenerator<piper::hbm::Element1D>;
template class piper::hbm::IdGenerator<piper::hbm::Element2D>;
template class piper::hbm::IdGenerator<piper::hbm::Element3D>;
template class piper::hbm::IdGenerator<piper::hbm::GroupId>;
template class piper::hbm::IdGenerator<piper::hbm::Frame>;
template class piper::hbm::IdGenerator<piper::hbm::FEJoint>;
template class piper::hbm::IdGenerator<piper::hbm::FEModelParameter>;

