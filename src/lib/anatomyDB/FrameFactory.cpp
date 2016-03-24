#include "FrameFactory.h"

#include <exception>

namespace anatomydb {

FrameFactory::FrameFactory()
{}

FrameFactory& FrameFactory::instance()
{
    static FrameFactory f;
    return f;
}

void FrameFactory::addLandmark(std::string const& name, Vector3 const& coord)
{
    if (m_landmark.find(name) != m_landmark.end())
        throw std::runtime_error("Landmark already existing: "+name);
    m_landmark.insert(std::make_pair(name, coord));
}

Vector3 const& FrameFactory::landmark(std::string const& name) const
{
    LandmarkCont::const_iterator it = m_landmark.find(name);
    if (it == m_landmark.end())
        throw std::runtime_error("Unknown landmark: "+name);
    return it->second;
}

bool FrameFactory::registerFrame(std::string const& name, ComputeFrame computeFrame)
{
    if (m_computeFrame.find(name) != m_computeFrame.end())
        throw std::runtime_error("Frame already registred "+name);
    m_computeFrame.insert(std::make_pair(name, computeFrame));
    return true;
}

bool FrameFactory::isFrameRegistered(std::string const& name)
{
    return m_computeFrame.find(name) != m_computeFrame.end();
}

void FrameFactory::computeFrame(std::string const& name, Frame& frame)
{
    ComputeFrameCont::const_iterator it = m_computeFrame.find(name);
    if (it == m_computeFrame.end())
        throw std::runtime_error("Unknown frame: "+name);
    frame.setIdentity();
    try {
        it->second(frame, m_landmark);
    }
    catch(std::runtime_error &e) {
        throw std::runtime_error("Error while computating frame "+name+"\n"+e.what());
    }
}

}
