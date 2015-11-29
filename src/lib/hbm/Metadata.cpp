#include "Metadata.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <utility>
#include <set>


#include <tinyxml/tinyxml2.h>

#define BOOST_FILESYSTEM_NO_DEPRECATED
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>

#include "version.h"
#define PI 3.1415926535897932384626433832795

namespace {

// boost::filesystem doesn't have this functionnality !
boost::filesystem::path relativePath( const boost::filesystem::path &path, const boost::filesystem::path &relative_to )
{
    namespace fs=boost::filesystem;
    // create absolute paths
    fs::path p = fs::absolute(path);
    fs::path r = fs::absolute(relative_to);

    // if root paths are different, return absolute path
    if( p.root_path() != r.root_path() )
        return p;

    // initialize relative path
    fs::path result;

    // find out where the two paths diverge
    fs::path::const_iterator it_path = p.begin();
    fs::path::const_iterator it_relative_to = r.begin();
    while( *it_path == *it_relative_to && it_path != p.end() && it_relative_to != r.end() ) {
        ++it_path;
        ++it_relative_to;
    }

    // add "../" for each remaining token in relative_to
    while( it_relative_to != r.end() ) {
        result /= "..";
        ++it_relative_to;
    }

    // add remaining path
    while( it_path != p.end() ) {
        result /= *it_path;
        ++it_path;
    }

    return result;
}
}

namespace piper {
namespace hbm {

Metadata::Metadata() {
    clear();
}

void Metadata::clear()
{
    m_modelPath.clear();
    m_source.clear();
    m_mesh.clear();
    m_rules.clear();
    m_lengthUnit = "m";
    m_sourceFormat.clear();
    m_nameFormat.clear();
    m_landmarks.clear();
    m_controlPoints.clear();
    m_entities.clear();
    m_joints.clear();
    m_contacts.clear();
}

void Metadata::setSource(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile)
{
    clear();
    m_sourceFormat = formatrulesFile;
    m_rules = modelrulesFile;
    m_source = sourceModelFile;
}

std::string const& Metadata::modelPath() const
{
    return m_modelPath;
}

std::string Metadata::sourcePath() const
{
    return absolutePath(m_source);
}

std::string Metadata::rulePath() const
{
    return absolutePath(m_rules);
}

std::string Metadata::sourceFormat() const
{
    return absolutePath(m_sourceFormat);
}

std::string Metadata::meshPath() const
{
    return absolutePath(m_mesh);
}

void Metadata::setLengthUnit(std::string const& unit) {
    static std::set<std::string> validLengthUnits = {"m","dm","cm","mm"};
    if (validLengthUnits.find(unit) == validLengthUnits.end())
        throw std::runtime_error("Invalid unit");
    m_lengthUnit = unit;
}

bool Metadata::addEntity(Entity const& entity)
{
    std::pair<EntityCont::iterator,bool> ret = m_entities.insert(std::make_pair(entity.name(), entity));
    return ret.second;
}

bool Metadata::hasEntity( const std::string& entityname) const {
	return (m_entities.find( entityname) != m_entities.end());
}

Entity const& Metadata::entity( const std::string& entityname) const {
		return m_entities.at(entityname);
}


EntityContact const& Metadata::contact( const std::string& contactname) const {
	return m_contacts.at(contactname);
}

bool Metadata::hasContact( const std::string& contactname) const {
	return (m_contacts.find( contactname) != m_contacts.end());
}

bool Metadata::addContact(EntityContact const& contact) {
	std::pair<ContactCont::iterator,bool> ret = m_contacts.insert(std::make_pair(contact.name(), contact));
	return ret.second;
}

EntityJoint const& Metadata::joint( const std::string& jointname) const {
	return m_joints.at(jointname);
}

bool Metadata::hasJoint( const std::string& jointname) const {
	return (m_joints.find( jointname) != m_joints.end());
}

bool Metadata::addJoint(EntityJoint const& joint) {
	std::pair<JointCont::iterator,bool> ret = m_joints.insert(std::make_pair(joint.name(), joint));
	return ret.second;
}


Metadata::LandmarkCont const& Metadata::landmarks() const
{
    return m_landmarks;
}

Landmark& Metadata::landmark(std::string const& name)
{
    // TODO check existence
    return m_landmarks.at(name);
}

Metadata::InteractionControlPointCont & Metadata::interactionControlPoints()
{
    return m_controlPoints;
}

InteractionControlPoint& Metadata::getInteractionControlPoint(Id id)
{
    return m_controlPoints[id];
}

bool Metadata::hasInteractionControlPoint(Id id){
    return (m_controlPoints.find(id) != m_controlPoints.end());
}

bool Metadata::addInteractionControlPoint(InteractionControlPoint& ctrlPt){
    Id id;
    if(!ctrlPt.hasId()){
            std::cerr << "[ERROR] ControlPoint without id: " << std::endl; //TODO : generate ids for controlpoint with no ids
            return false;
    }
        else{
            id=ctrlPt.id();
            std::pair<InteractionControlPointCont::iterator,bool> ret = m_controlPoints.insert(std::make_pair(id,ctrlPt));
            if (!ret.second){
                std::cerr << "[WARNING] Duplicated controlPoints ignored: " << id << std::endl;
                return false;
            }
            return true;
        }
}

bool Metadata::hasLandmark( const std::string& landmarkname) const {
	return (m_landmarks.find( landmarkname) != m_landmarks.end());
}

bool Metadata::addLandmark(Landmark const& landmark)
{
    std::pair<LandmarkCont::iterator,bool> ret = m_landmarks.insert(std::make_pair(landmark.name(), landmark));
    return ret.second;
}

void Metadata::updateModelPath(std::string const& file)
{
    boost::filesystem::path filePath(file);
    m_modelPath = boost::filesystem::absolute(filePath.parent_path()).string();
}

std::string Metadata::absolutePath(std::string const& p) const
{
    if (p.empty())
        return p;
    boost::filesystem::path path(p);
    if (path.is_absolute())
        return p;
    else {
        boost::filesystem::path absolutePath(m_modelPath);
        absolutePath /= path;
        return  absolutePath.string();
    }
}

void Metadata::setNameFormat( const std::string& name) {
	m_nameFormat = name;
}

std::string Metadata::getNameFormat() const {
	return m_nameFormat;
}

void Metadata::read(std::string file)
{
    clear();
    tinyxml2::XMLDocument model;
    model.LoadFile(file.c_str());
	if (model.Error()) {
		clear();
		std::stringstream str;
		str << "[FAILED] Load model file: " << file << std::endl;
		if(model.ErrorName())	    str << model.ErrorName() << std::endl;
		if(model.GetErrorStr1())	str << model.GetErrorStr1() << std::endl;
		if(model.GetErrorStr2())	str << model.GetErrorStr2() << std::endl;
		throw std::runtime_error(str.str().c_str());
	}

    tinyxml2::XMLElement* element;

    // piper app version  which was used to write this file
    std::string version = model.FirstChildElement("piper")->Attribute("version");
    std::vector<std::string> tokens;
    boost::split(tokens, version, boost::is_any_of("."));

    // to be used internally, in parseXml() methods, if necessary
    unsigned int fileVersionMajor, fileVersionMinor;
    std::istringstream(tokens[0]) >> fileVersionMajor;
    std::istringstream(tokens[1]) >> fileVersionMinor;

    updateModelPath(file);

    // source
    element = model.FirstChildElement("piper")->FirstChildElement("source");
    m_source = element->GetText();

    // mesh
    element = model.FirstChildElement("piper")->FirstChildElement("mesh");
    m_mesh = element->GetText();

	//model rules
    element = model.FirstChildElement("piper")->FirstChildElement("model_rules");
    m_rules = element->GetText();

	//format rules
    element = model.FirstChildElement("piper")->FirstChildElement("format_rules");
	m_nameFormat = element->Attribute("format");
    m_sourceFormat = element->GetText();

    // units
    element = model.FirstChildElement("piper")->FirstChildElement("units");
    setLengthUnit(element->Attribute("length"));

    // Landmarks
    m_landmarks.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("landmark");
    while(element!=nullptr) {
        Landmark l(element);
        std::pair<LandmarkCont::iterator,bool> ret = m_landmarks.insert(std::make_pair(l.name(),l));
        if (!ret.second)
            std::cerr << "[WARNING] Duplicated landmark ignored: " << l.name() << std::endl;
        element = element->NextSiblingElement("landmark");
    }

    // ControlPoints
    m_controlPoints.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("controlPoint");
    while(element!=nullptr) {
        InteractionControlPoint c;
        c.parseXml(element);
        Id id;
        if(!c.hasId())
            std::cerr << "[ERROR] ControlPoint without id: " << std::endl; //TODO : generate ids for controlpoint with no ids
        else{
            id=c.id();
            std::pair<InteractionControlPointCont::iterator,bool> ret = m_controlPoints.insert(std::make_pair(id,c));
            if (!ret.second)
                std::cerr << "[WARNING] Duplicated controlPoints ignored: " << id << std::endl;
        }
        element = element->NextSiblingElement("controlPoint");

    }

    // Entities
    m_entities.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("entity");
    while(element!=nullptr) {
        Entity e(element);
        if (!addEntity(e))
            std::cerr << "[WARNING] Duplicated entity ignored: " << e.name() << std::endl;
        element = element->NextSiblingElement("entity");
    }

    // joints
    m_joints.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("joint");
    while(element!=nullptr) {
        EntityJoint jt(element);
        if (!addJoint(jt))
            std::cerr << "[WARNING] Duplicated joint ignored: " << jt.name() << std::endl;
        element = element->NextSiblingElement("joint");
    }

	// contacts
    m_contacts.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("contact");
    while(element!=nullptr) {
        EntityContact ct(element);
        if (!addContact(ct))
            std::cerr << "[WARNING] Duplicated contact ignored: " << ct.name() << std::endl;
        element = element->NextSiblingElement("contact");
    }
}

void Metadata::write(const std::string &file)
{
    // compute new source and mesh, update modelPath
    boost::filesystem::path filePath(file);
    boost::filesystem::path sourcePath(this->sourcePath());
	boost::filesystem::path rulePath(this->rulePath());
	boost::filesystem::path formatrulePath(this->sourceFormat());
    updateModelPath(file);
    m_mesh = filePath.stem().string()+".vtu";
    m_source = relativePath(sourcePath, modelPath()).string();
	m_rules = relativePath(rulePath, modelPath()).string();
	m_sourceFormat = relativePath(formatrulePath, modelPath()).string();

    // build tinyxml document
    tinyxml2::XMLDocument model;
    tinyxml2::XMLElement* element;

    model.InsertEndChild(model.NewDeclaration());
    model.InsertEndChild(model.NewUnknown("DOCTYPE piper SYSTEM \"piper.dtd\""));

    tinyxml2::XMLElement* xmlPiper = model.NewElement("piper");
    std::ostringstream version;
    version << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR;
    xmlPiper->SetAttribute("version", version.str().c_str());
    model.InsertEndChild(xmlPiper);

    // source
    element = model.NewElement("source");
    //element->SetAttribute("format", FE_FORMAT_str[(size_t)sourceFormat()].c_str());
    element->SetText(m_source.c_str());
    xmlPiper->InsertEndChild(element);

    //mesh
    element = model.NewElement("mesh");
    element->SetText(m_mesh.c_str());
    xmlPiper->InsertEndChild(element);

	//rules
	element = model.NewElement("model_rules");
	element->SetText(m_rules.c_str());
    xmlPiper->InsertEndChild(element);

	//formatrules
	element = model.NewElement("format_rules");
	element->SetText(m_sourceFormat.c_str());
	element->SetAttribute("format",m_nameFormat.c_str());
    xmlPiper->InsertEndChild(element);

    // units
    element = model.NewElement("units");
    element->SetAttribute("length", lengthUnit().c_str());
    xmlPiper->InsertEndChild(element);

    // entities
    for (EntityCont::const_iterator it = m_entities.begin(); it!=m_entities.end(); ++it) {
        element = model.NewElement("entity");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }

	//joints
    for (JointCont::const_iterator it = m_joints.begin(); it!=m_joints.end(); ++it) {
        element = model.NewElement("joint");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }

	//contacts
	for (ContactCont::const_iterator it = m_contacts.begin(); it!=m_contacts.end(); ++it) {
        element = model.NewElement("contact");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }
	
	// landmarks
    for (LandmarkCont::const_iterator it = m_landmarks.begin(); it!=m_landmarks.end(); ++it) {
        element = model.NewElement("landmark");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }

    // controlpoints
    for (InteractionControlPointCont::const_iterator it = m_controlPoints.begin(); it!=m_controlPoints.end(); ++it) {
        element = model.NewElement("controlPoint");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }

    // write tinyxml document
    model.SaveFile(file.c_str());
    if (model.Error()) {
        std::cerr << "[FAILED] Save model file: " << file << std::endl;
        if(model.ErrorName())    std::cerr << model.ErrorName() << std::endl;
        if(model.GetErrorStr1()) std::cerr << model.GetErrorStr1() << std::endl;
        if(model.GetErrorStr2()) std::cerr << model.GetErrorStr2() << std::endl;
    }
}

void Metadata::read_contour2(std::string filename, std::vector<Node*>* noddie, std::map<int, Plane*>* plannie, std::vector<Node*>* splinnie, std::map<int, Contour*>* contour_map, HBM_contours* m_hbm_cont)
{
	const int MAXLEN = 512;
	char line[MAXLEN];
	std::ifstream k_file(filename);
	enum parser_state_t { INIT, READPOINT, READPLANE, READSPLINE, READCOORD, READCIRCLE, READPOLY, READCUBIC };
	enum parser_state_t parser_state = INIT;
	std::map<int, Node*> hash_point;
	std::map<int, Plane*> contour_plane;
	std::map<int, Contour*> poly_cont;
	std::map<int, Contour*> spline_cont;
	std::map<int, Contour*> circle_cont;
	std::vector<Node*> p_vec;
	std::vector<Plane*> plane_vec;
	std::vector<Node*> node_vec;
	std::vector<Node*> spline_vec;
	std::streampos pos;
	bool poly = false;
	while (!k_file.eof())
	{
		if (poly)
		{
			k_file.seekg(pos);
			p_vec.clear();
		}
		k_file.getline(line, MAXLEN, '\n');

		if (line[0] == '*') {				// state change (new section)
			poly = false;
			if (!strcmp(line + 1, "POINT"))
			{
				parser_state = READPOINT;
			}
			else if (!strcmp(line + 1, "PLANE"))
			{
				parser_state = READPLANE;
			}
			else if (!strcmp(line + 1, "SPLINE_POINTS"))
			{
				parser_state = READSPLINE;
			}

			else if (!strcmp(line + 1, "COORDINATE_SYSTEM"))
			{
				parser_state = READCOORD;
			}
			else if (!strcmp(line + 1, "CIRCLE_CONTOUR"))
			{
				parser_state = READCIRCLE;
			}
			else if (!strcmp(line + 1, "POLYLINE_CONTOUR"))
			{
				parser_state = READPOLY;
			}
			else if (!strcmp(line + 1, "CUBIC_INTERP_SPLINE_CONTOUR"))
			{
				parser_state = READCUBIC;
			}
			else
			{
				parser_state = INIT;
			}

		}
		else if (line[0] == '$'){}
		else {
			switch (parser_state)
			{
			case READPOINT:
			{
				int point_id;
				double x, y, z;
				std::istringstream iss_line(line);

				iss_line >> point_id >> x >> y >> z;
				Id newid = Node::getIdfromIdFormat(IdFormat("Contour_Nodes", point_id));
				Node* newnode = new Node(newid, x, y, z);
				node_vec.push_back(newnode);
				hash_point.insert(std::pair<int, Node*>(point_id, newnode));
				break;
			}
			case READSPLINE:
			{
				int point_id;
				double x, y, z;
				std::istringstream iss_line(line);
				iss_line >> point_id >> x >> y >> z;
				Id newid = Node::getIdfromIdFormat(IdFormat("Spline_Nodes", point_id));
				Node* newnode = new Node(newid, x, y, z);
				spline_vec.push_back(newnode);
				break;
			}
			case READPLANE:
			{
				int pid, p1, p2, p3;

				std::istringstream iss_line(line);
				iss_line >> pid >> p1 >> p2 >> p3;
				Node* a = hash_point[p1];
				Node* b = hash_point[p2];
				Node* c = hash_point[p3];
				Plane* newplane = new Plane(pid, a, b, c);
				contour_plane[pid] = newplane;
				break;
			}
			case READCIRCLE:
			{
				int cid, s_no, centre, region, plane_id, lcs_id;
				double R1, R2;

				std::istringstream iss_line3(line);
				iss_line3 >> cid >> s_no >> region >> centre >> plane_id >> lcs_id >> R1 >> R2;
				Node* a = hash_point[centre];
				int n = 50;
				Contour* circle_cont = new Contour(cid, s_no, region, a, plane_id, R1, R2, n);
				poly_cont[cid] = circle_cont;

				break;
			}


			case READPOLY:
			{
				int cid, region, plane_id, lcs_id;
				unsigned int s_no;
				std::istringstream iss_line4(line);
				iss_line4 >> cid >> s_no >> region >> plane_id >> lcs_id;
				while (line[0] != '*')
				{
					poly = true;
					int p1;
					pos = k_file.tellg();
					k_file.getline(line, MAXLEN, '\n');
					if (line[0] == '$')
					{
					}
					else if (line[0] == '*')
					{
					}
					else
					{
						std::istringstream iss_line5(line);
						for (int k = 0; k <= 7; k++)
						{

							iss_line5 >> p1;
							if ((p1 != 0) & (p1 <= 99999999))
							{


								Node* a = hash_point[p1];
								p_vec.push_back(a);

							}
						}
						Contour* poly_contour = new Contour(cid, s_no, region, plane_id, lcs_id, &p_vec);
						poly_cont[cid] = poly_contour;

					}


				}

				break;
			}
			case READCUBIC:
			{
				int cid, s_no, region, plane_id, lcs_id, num;
				double U1, U2, U3, U4;

				std::istringstream iss_line3(line);
				iss_line3 >> cid >> s_no >> region >> plane_id >> lcs_id >> num;



				k_file.getline(line, MAXLEN, '\n');
				int a;
				double b;
				std::vector<Node*> point_temp;
				std::vector<double> u;
				if (line[0] == '$')
				{
					k_file.getline(line, MAXLEN, '\n');
					std::istringstream iss_line4(line);
					for (int i = 0; i<4; i++)
					{
						iss_line4 >> a;
						point_temp.push_back(hash_point[a]);
					}
				}
				else
				{
					std::istringstream iss_line4(line);
					for (int i = 0; i<4; i++)
					{
						iss_line4 >> a;
						point_temp.push_back(hash_point[a]);
					}
				}

				k_file.getline(line, MAXLEN, '\n');
				if (line[0] == '$')
				{
					k_file.getline(line, MAXLEN, '\n');
					std::istringstream iss_line4(line);
					for (int i = 0; i<4; i++)
					{
						iss_line4 >> b;
						u.push_back(b);
					}
				}
				else
				{
					std::istringstream iss_line4(line);
					for (int i = 0; i<4; i++)
					{
						iss_line4 >> b;
						u.push_back(b);
					}
				}
				Contour* spline_cont = new Contour(cid, s_no, region, plane_id, lcs_id, &point_temp, &u, num);
				poly_cont[cid] = spline_cont;

				break;
			}



			}

		}
	}
	*contour_map = poly_cont;
	*noddie = node_vec;
	*plannie = contour_plane;
	*splinnie = spline_vec;

	HBM_contours m_hbm_contours;

	int region = 0;
	m_hbm_contours.clear();


	typedef std::map<int, Contour*>::iterator it_type;
	for (it_type iterator = contour_map->begin(); iterator != contour_map->end(); iterator++)
	{
		region = iterator->second->get_body_region();
		switch (region)
		{
		case 1:
		{
			m_hbm_contours.Right_Foot.push_back(iterator->second);
			break;
		}
		case 2:
		{
			m_hbm_contours.Left_Foot.push_back(iterator->second);
			break;
		}
		case 3:
		{
			m_hbm_contours.Right_Ankle_to_Calf.push_back(iterator->second);
			break;
		}
		case 4:
		{
			m_hbm_contours.Left_Ankle_to_Calf.push_back(iterator->second);
			break;
		}
		case 5:
		{
			m_hbm_contours.Right_Knee_lower.push_back(iterator->second);
			break;
		}
		case 6:
		{
			m_hbm_contours.Left_Knee_lower.push_back(iterator->second);
			break;
		}
		case 7:
		{
			m_hbm_contours.Right_Knee_upper.push_back(iterator->second);
			break;
		}
		case 8:
		{
			m_hbm_contours.Left_Knee_upper.push_back(iterator->second);
			break;
		}
		case 9:
		{
			m_hbm_contours.Right_Thigh.push_back(iterator->second);
			break;
		}
		case 10:
		{
			m_hbm_contours.Left_Thigh.push_back(iterator->second);
			break;
		}
		case 11:
		{
			m_hbm_contours.Hip.push_back(iterator->second);
			break;
		}
		case 12:
		{
			m_hbm_contours.Abdomen.push_back(iterator->second);
			break;
		}
		case 13:
		{
			m_hbm_contours.Thorax.push_back(iterator->second);
			break;
		}
		case 14:
		{
			m_hbm_contours.Neck.push_back(iterator->second);
			break;
		}
		case 15:
		{
			m_hbm_contours.Head.push_back(iterator->second);
			break;
		}
		case 16:
		{
			m_hbm_contours.Right_Palm.push_back(iterator->second);
			break;
		}
		case 17:
		{
			m_hbm_contours.Left_Palm.push_back(iterator->second);
			break;
		}
		case 18:
		{
			m_hbm_contours.Right_Forearm.push_back(iterator->second);
			break;
		}
		case 19:
		{
			m_hbm_contours.Left_Forearm.push_back(iterator->second);
			break;
		}
		case 20:
		{
			m_hbm_contours.Right_Elbow_lower.push_back(iterator->second);
			break;
		}
		case 21:
		{
			m_hbm_contours.Left_Elbow_lower.push_back(iterator->second);
			break;
		}
		case 22:
		{
			m_hbm_contours.Right_Elbow_upper.push_back(iterator->second);
			break;
		}
		case 23:
		{
			m_hbm_contours.Left_Elbow_upper.push_back(iterator->second);
			break;
		}
		case 24:
		{
			m_hbm_contours.Right_Biceps.push_back(iterator->second);
			break;
		}
		case 25:
		{
			m_hbm_contours.Left_Biceps.push_back(iterator->second);
			break;
		}
		case 26:
		{
			m_hbm_contours.Right_biceps_to_shoulder.push_back(iterator->second);
			break;
		}
		case 27:
		{
			m_hbm_contours.Left_biceps_to_shoulder.push_back(iterator->second);
			break;
		}
		case 28:
		{
			m_hbm_contours.Hip_right.push_back(iterator->second);
			break;
		}
		case 29:
		{
			m_hbm_contours.Hip_left.push_back(iterator->second);
			break;
		}
		case 30:
		{
			m_hbm_contours.Keypoints.push_back(iterator->second);
			break;
		}
		case 31:
		{
			m_hbm_contours.Right_Abdomen.push_back(iterator->second);
			break;
		}
		case 32:
		{
			m_hbm_contours.Left_Abdomen.push_back(iterator->second);
			break;
		}
		case 33:
		{
			m_hbm_contours.Right_Thorax.push_back(iterator->second);
			break;
		}
		case 34:
		{
			m_hbm_contours.Left_Thorax.push_back(iterator->second);
			break;
		}

		}
	}

	*m_hbm_cont = m_hbm_contours;

}

void Metadata::read_contour(std::string filename, std::vector<Node*>* noddie, std::map<int, Plane*>* plannie, std::vector<Node*>* splinnie, std::map<int, Contour*>* contour_map, HBM_contours* m_hbm_cont, std::vector<Contour*>* vec_circle_cont)
{
    const int MAXLEN = 512;
	char line[MAXLEN];
	std::ifstream k_file(filename);
	std::ofstream keyword_file("keyword_file.k");
	keyword_file << "*NODE";

	std::ofstream knee_contour_oids("knee_contour_oids.txt");
	std::ofstream contour_data("contour_data.txt");
	enum parser_state_t { INIT, READPOINT, READPLANE, READSPLINE, READCOORD, READCIRCLE, READPOLY, READCUBIC };
	enum parser_state_t parser_state = INIT;
	std::map<int,Node*> hash_point;
	std::map<int,Plane*> contour_plane;
	std::map<int,Contour*> poly_cont;
	std::map<int,Contour*> spline_cont;
	std::map<int,Contour*> circle_cont;
	//std::ofstream poly_id("poly_id.txt");
	std::vector<Node*> p_vec;
	std::vector<Plane*> plane_vec;
	std::vector<Node*> node_vec;
	std::vector<Node*> spline_vec;
	std::vector<Contour*> circle_contour;
	std::streampos pos;
	bool poly = false;
	while(!k_file.eof())
	{
		if(poly)
		{
			k_file.seekg(pos);
			p_vec.clear();
		}
		k_file.getline(line, MAXLEN, '\n');
		
		if (line[0] == '*') {				// state change (new section)
			poly = false;
			if (!strcmp(line+1, "POINT"))
			{
				parser_state = READPOINT;
			}
			else if (!strcmp(line+1, "PLANE"))
			{
				parser_state = READPLANE;
			}
			else if (!strcmp(line+1, "SPLINE_POINTS"))
			{
				parser_state = READSPLINE;
			}

			else if (!strcmp(line+1, "COORDINATE_SYSTEM"))
			{
				parser_state = READCOORD;
			}
			else if (!strcmp(line+1, "CIRCLE_CONTOUR"))
			{
				parser_state = READCIRCLE;
			}
			else if (!strcmp(line+1, "POLYLINE_CONTOUR"))
			{
				parser_state = READPOLY;
			}
			else if (!strcmp(line+1, "CUBIC_INTERP_SPLINE_CONTOUR"))
			{
				parser_state = READCUBIC;
			}
			else
			{
				parser_state = INIT;
			}

		} 
		else if (line[0] == '$')
		{		// comments (ignore)


		} 
		else {							// read data
			switch (parser_state)
			{
			case READPOINT:
				{
				//std::cout<<28 << std::endl;
				int point_id;
				double x, y, z;
				//std::cout<<30 << std::endl;
				std::istringstream iss_line(line);
		
				iss_line >> point_id >> x >> y >> z;
				Id newid = Node::getIdfromIdFormat( IdFormat( "Contour_Nodes", point_id));
				
				contour_data << point_id << "  " << newid << std::endl;
				x = -x;
				z = -z;

				Node* newnode = new Node(newid,x,y,z);
				node_vec.push_back(newnode);
				hash_point.insert(std::pair<int,Node*>(point_id,newnode));

				keyword_file << std::endl << std::setw(8) << point_id << std::setw(16) << x << std::setw(16) << y << std::setw(16) << z;




				knee_contour_oids << "piperid: " << newid << "nodeid: " << point_id << std::endl;
				break;
				}
				case READSPLINE:
				{
				int point_id;
				double x, y, z;
				std::istringstream iss_line(line);
				iss_line >> point_id >> x >> y >> z;
				Id newid = Node::getIdfromIdFormat( IdFormat( "Spline_Nodes", point_id));
				Node* newnode = new Node(newid,x,y,z);
				spline_vec.push_back(newnode);
				break;
				}
				case READPLANE:
				{
				int pid, p1, p2, p3;

				std::istringstream iss_line(line);
				iss_line >> pid >> p1 >> p2 >> p3;
				//std::cout<<40 << std::endl;
				Node* a = hash_point[p1];
				//std::cout << "hello";
				Node* b = hash_point[p2];
				Node* c = hash_point[p3];
				//std::cout << a->getCoordX();
				//std::cout << "helloidformatkebhadd";
				
				Plane* newplane = new Plane(pid , a, b, c);
				//std::cout << "hello123";

				contour_plane[pid] = newplane;
				//std::ofstream size_p("plane_size.txt");
				//size_p << "your plane size is" << contour_plane.size();
				//size_p.close();
	
				break;
				}
				case READCIRCLE:
				{
				int cid, s_no, centre, region, plane_id, lcs_id;
				double R1, R2;

				std::istringstream iss_line3(line);
				iss_line3 >> cid >> s_no >> region >> centre >> plane_id >> lcs_id >> R1 >> R2;
				Node* a = hash_point[centre];
				int n =50;
				Contour* circle_cont = new Contour( cid , s_no , region , a , plane_id , R1 , R2 ,	n  );
				poly_cont[cid] = circle_cont;

				circle_contour.push_back(circle_cont);

				break;
				}


				case READPOLY:
				{
				int cid, region, plane_id, lcs_id;
				unsigned int s_no;
				std::istringstream iss_line4(line);
				iss_line4 >> cid >> s_no >> region >> plane_id >> lcs_id;
				while(line[0] != '*')
				{
					poly = true;
					int p1;
					pos = k_file.tellg();
					k_file.getline(line, MAXLEN, '\n');
					if(line[0] == '$')
					{
					}
					else if(line[0] == '*')
					{
					}
					else
					{
						std::istringstream iss_line5(line);
						for(int k=0; k<=7; k++)
						{
							iss_line5 >> p1;
							if((p1!=0) & (p1<=99999999))
							{
					
			
								Node* a = hash_point[p1];
								p_vec.push_back(a);
//								pq << p1 << "     " << a->getId() << std::endl;
							}
						}
//						pq << "endline" << std::endl;
/*						if (region == 4){
							std::cout << "hey" << p_vec.size() << "piperid" << p_vec.at(0)->getId();
							int j = 0;
							std::vector<Node*> temp;
							for (j = 11; j > 0; j = j - 1){
								std::cout << "lao" << p_vec.at(j) << std::endl;
								temp.push_back(p_vec.at(j));
								std::cout << temp.at(j)->getCoordX() << std::endl;
							}
							int l;
							for (l = 0; l < 11; l = l+1){
								std::cout << "yahoo";
								p_vec.at(l) = temp.at(l);
								std::cout << p_vec.at(l)->getCoordX() << std::endl;
								std::cout << temp.at(l)->getCoordX() << std::endl;
							}

						}
*/

						Contour* poly_contour = new Contour( cid , s_no , region , plane_id , lcs_id , &p_vec );
						  poly_cont[cid] = poly_contour;



						  /************************** contour sequencing testing*********************/


						  
						  
						  /************************** contour sequencing testing*********************/



					}
					

				}
				
				break;
				}
				case READCUBIC:
				{
				int cid, s_no, region, plane_id, lcs_id, num;

				std::istringstream iss_line3(line);
				iss_line3 >> cid >> s_no >> region >> plane_id >> lcs_id >> num;
				
				
								
				k_file.getline(line, MAXLEN, '\n');
				int a;
				double b;
				std::vector<Node*> point_temp;
				std::vector<double> u;
				if(line[0] == '$')
				{
					k_file.getline(line, MAXLEN, '\n');
					std::istringstream iss_line4(line);
					for(int i=0; i<4; i++)
					{
						iss_line4 >> a;
						point_temp.push_back(hash_point[a]);
					}
				}
				else
				{
					std::istringstream iss_line4(line);
					for(int i=0; i<4; i++)
					{
						iss_line4 >> a;
						point_temp.push_back(hash_point[a]);
					}
				}

				k_file.getline(line, MAXLEN, '\n');
				if(line[0] == '$')
				{
					k_file.getline(line, MAXLEN, '\n');
					std::istringstream iss_line4(line);
					for(int i=0; i<4; i++)
					{
						iss_line4 >> b;
						u.push_back(b);
					}
				}
				else
				{
					std::istringstream iss_line4(line);
					for(int i=0; i<4; i++)
					{
						iss_line4 >> b;
						u.push_back(b);
					}
				}
				Contour* spline_cont = new Contour( cid , s_no , region , plane_id , lcs_id , &point_temp , &u , num );
				poly_cont[cid] = spline_cont;

				break;
				}
				
			

			}

		}
	}











	keyword_file << std::endl << "*END";

	//poly_id.close();
	//std::cout<<50 << std::endl;
	//contour_data.close();
	*contour_map = poly_cont;
	*noddie = node_vec;
	*plannie = contour_plane;
	*splinnie = spline_vec;
	*vec_circle_cont = circle_contour;




	/********************generating circle contour ***************************************/



	std::ofstream circle_contours("circle_contours.k");
	circle_contours << "*NODE";


	for (int l = 0; l < circle_contour.size(); l++){

		double  A1, B1, C1, x1, y1, z1, magN, magU;
		Node* centroid;
		Node*  n1;
		Node*  n2;
		Node*  n3;
		centroid = circle_contour.at(l)->centre;

		int pid = circle_contour.at(l)->planeid;
		Plane* plane_t = contour_plane[pid];
		std::vector<Node*> plane_temp;
		plane_temp = plane_t->get_3points();

		n1 = plane_temp.at(0);
		n2 = plane_temp.at(1);
		n3 = plane_temp.at(2);

		std::vector<double> plane_coeff;
		plane_coeff = plane_t->generate_abcd(n1, n2, n3);
		A1 = plane_coeff.at(0);
		B1 = plane_coeff.at(1);
		C1 = plane_coeff.at(2);

		x1 = (n1->getCoordX() + n2->getCoordX()) / 2;
		y1 = (n1->getCoordY() + n2->getCoordY()) / 2;
		z1 = (n1->getCoordZ() + n2->getCoordZ()) / 2;

		x1 = x1 - centroid->getCoordX();
		y1 = y1 - centroid->getCoordY();
		z1 = z1 - centroid->getCoordZ();

		magN = sqrt(A1*A1 + B1*B1 + C1*C1);
		A1 = A1 / magN;
		B1 = B1 / magN;
		C1 = C1 / magN;
		magU = sqrt(x1*x1 + y1*y1 + z1*z1);
		x1 = x1 / magU;
		y1 = y1 / magU;
		z1 = z1 / magU;

		double R1 = circle_contour.at(l)->radius1, R2 = circle_contour.at(l)->radius2, x, y, z;

		for (int i = 0; i < 360;)
		{
			x = B1*z1 - C1*y1;
			y = C1*x1 - A1*z1;
			z = A1*y1 - B1*x1;
			Node* n = new Node();
			double nx, ny, nz;

			nx = (R1*cos(i*PI / 180)*x1) + (R2*sin(i*PI / 180)*x) + centroid->getCoordX();
			ny = (R1*cos(i*PI / 180)*y1) + (R2*sin(i*PI / 180)*y) + centroid->getCoordY();
			nz = (R1*cos(i*PI / 180)*z1) + (R2*sin(i*PI / 180)*z) + centroid->getCoordZ();

			n->setCoord(nx, ny, nz);
			circle_contour.at(l)->contour_points.push_back(n);

			i = i + 3;
		}


	}
	int	m = 0;
	for (int l = 0; l < circle_contour.size(); l++){
		for (int j = 0; j < circle_contour.at(l)->contour_points.size(); j++){
			m = m + 1;
			circle_contours << std::endl << std::setw(8) << m << std::setw(16) << circle_contour.at(l)->contour_points.at(j)->getCoordX() << std::setw(16) << circle_contour.at(l)->contour_points.at(j)->getCoordY() << std::setw(16) << circle_contour.at(l)->contour_points.at(j)->getCoordZ();
		}
	}


	circle_contours << std::endl << "*END";




	/********************generating circle contour ***************************************/


	int u234 = 0;
	std::ofstream centroid("contour_centroid.k");
	centroid << "*NODE";
	Contour* jx;
	typedef std::map<int, Contour*>::iterator it_type;
	for (it_type iterator = contour_map->begin(); iterator != contour_map->end(); iterator++){
		jx = iterator->second;

		for (int j = 0; j < jx->contour_points.size(); j++){
			jx->centroid = jx->centroid_calculation();
			centroid << std::endl << std::setw(8) << u234 << std::setw(16) << jx->centroid.getCoordX() << std::setw(16) << jx->centroid.getCoordY() << std::setw(16) << jx->centroid.getCoordZ();
			u234++;
		}
	}
	centroid << std::endl << "*END";


	int region = 0;
	m_hbm_contours.clear();
	
	
	typedef std::map<int, Contour*>::iterator it_type;
	for(it_type iterator = contour_map->begin(); iterator != contour_map->end(); iterator++)
	{
		region = iterator->second->get_body_region();
		switch (region)
		{
		case 1:	
			{
				m_hbm_contours.Right_Foot.push_back(iterator->second);
			break;
			}
		case 2:	
			{
				m_hbm_contours.Left_Foot.push_back(iterator->second);
			break;
			}
		case 3:	
			{
				m_hbm_contours.Right_Ankle_to_Calf.push_back(iterator->second);
			break;
			}
		case 4:	
			{
				m_hbm_contours.Left_Ankle_to_Calf.push_back(iterator->second);
			break;
			}
		case 5:	
			{
				m_hbm_contours.Right_Knee_lower.push_back(iterator->second);
			break;
			}
		case 6:	
			{
				m_hbm_contours.Left_Knee_lower.push_back(iterator->second);
			break;
			}
		case 7:	
			{
				m_hbm_contours.Right_Knee_upper.push_back(iterator->second);
			break;
			}
		case 8:	
			{
				m_hbm_contours.Left_Knee_upper.push_back(iterator->second);
			break;
			}
		case 9:	
			{
				m_hbm_contours.Right_Thigh.push_back(iterator->second);
			break;
			}
		case 10:
			{
				m_hbm_contours.Left_Thigh.push_back(iterator->second);
			break;
			}
		case 11:
			{
				m_hbm_contours.Hip.push_back(iterator->second);
			break;
			}
		case 12:
			{
				m_hbm_contours.Abdomen.push_back(iterator->second);
			break;
			}
		case 13:
			{
				m_hbm_contours.Thorax.push_back(iterator->second);
			break;
			}
		case 14:
			{
				m_hbm_contours.Neck.push_back(iterator->second);
			break;
			}
		case 15:
			{
				m_hbm_contours.Head.push_back(iterator->second);
			break;
			}
		case 16:
			{
				m_hbm_contours.Right_Palm.push_back(iterator->second);
			break;
			}
		case 17:
			{
				m_hbm_contours.Left_Palm.push_back(iterator->second);
			break;
			}
		case 18:
			{
				m_hbm_contours.Right_Forearm.push_back(iterator->second);
			break;
			}
		case 19:
			{
				m_hbm_contours.Left_Forearm.push_back(iterator->second);
			break;
			}
		case 20:
			{
				m_hbm_contours.Right_Elbow_lower.push_back(iterator->second);
			break;
			}
		case 21:
			{
				m_hbm_contours.Left_Elbow_lower.push_back(iterator->second);
			break;
			}
		case 22:
			{
				m_hbm_contours.Right_Elbow_upper.push_back(iterator->second);
			break;
			}
		case 23:
			{
				m_hbm_contours.Left_Elbow_upper.push_back(iterator->second);
			break;
			}
		case 24:
			{
				m_hbm_contours.Right_Biceps.push_back(iterator->second);
			break;
			}
		case 25:
			{
				m_hbm_contours.Left_Biceps.push_back(iterator->second);
			break;
			}
		case 26:
			{
				m_hbm_contours.Right_biceps_to_shoulder.push_back(iterator->second);
			break;
			}
		case 27:
			{
				m_hbm_contours.Left_biceps_to_shoulder.push_back(iterator->second);
			break;
			}
		case 28:
			{
				m_hbm_contours.Hip_right.push_back(iterator->second);
			break;
			}
		case 29:
			{
				m_hbm_contours.Hip_left.push_back(iterator->second);
			break;
			}
		case 30:
			{
				m_hbm_contours.Keypoints.push_back(iterator->second);
			break;
			}
		case 31:
			{
				m_hbm_contours.Right_Abdomen.push_back(iterator->second);
			break;
			}
		case 32:
			{
				m_hbm_contours.Left_Abdomen.push_back(iterator->second);
			break;
			}
		case 33:
			{
				m_hbm_contours.Right_Thorax.push_back(iterator->second);
			break;
			}
		case 34:
			{
				m_hbm_contours.Left_Thorax.push_back(iterator->second);
			break;
			}
		
		}
	}



	m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Palm);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Palm);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Foot);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Thigh);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Foot);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Ankle_to_Calf);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Ankle_to_Calf);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Knee_lower);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Knee_lower);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Knee_upper);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Knee_upper);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Thigh);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Hip);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Abdomen);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Thorax);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Neck);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Head);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Forearm);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Forearm);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Elbow_lower);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Elbow_lower);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Elbow_upper);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Elbow_upper);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Biceps);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Biceps);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Right_biceps_to_shoulder);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Left_biceps_to_shoulder);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Hip_right);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Hip_left);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Keypoints);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Abdomen);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Abdomen);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Thorax);
	m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Thorax);



	*m_hbm_cont = m_hbm_contours;

}

void Metadata::readXML(std::string filename, std::vector<Node*>* noddie, std::map<int, Contour*>* contour_map, HBM_contours* m_hbm_cont, std::vector<Contour*>* vec_circle_cont)
{
		std::cout << "Start\n";

		std::map<int, piper::hbm::Node*> hash_point;
		std::map<int, piper::hbm::Contour*> poly_cont;
		std::vector<piper::hbm::Node*> node_vec;
		std::vector<Contour*> circle_contour;

		const std::string &file = filename;
		tinyxml2::XMLDocument model;
		model.LoadFile(file.c_str());

		if (model.Error()) {
			std::stringstream str;
			str << "[FAILED] Load model file: " << file << std::endl;
			if (model.ErrorName())	    str << model.ErrorName() << std::endl;
			if (model.GetErrorStr1())	str << model.GetErrorStr1() << std::endl;
			if (model.GetErrorStr2())	str << model.GetErrorStr2() << std::endl;
			throw std::runtime_error(str.str().c_str());
		}

		tinyxml2::XMLElement* element;
		std::string::size_type sz;
		// Body Region
		tinyxml2::XMLElement* bodyRegion = model.FirstChildElement("bodyRegion");
		while (bodyRegion != nullptr) {
			int body_region = std::stoi(bodyRegion->Attribute("name"), &sz);
			// Contour
			tinyxml2::XMLElement* contour = bodyRegion->FirstChildElement("contour");
			while (contour != nullptr) {

				std::vector<piper::hbm::Node*> p_vec;

				bool polycheck = 0;
				int no = std::stoi(contour->Attribute("no"), &sz);
				int seq_no = std::stoi(contour->Attribute("seq_no"), &sz);
				int id = std::stoi(contour->Attribute("id"), &sz);
				int planeid = std::stoi(contour->Attribute("planeid"), &sz);
				int lcsid = std::stoi(contour->Attribute("lcsid"), &sz);
				int no_of_desired_points = std::stoi(contour->Attribute("no_of_desired_points"), &sz);
				int contour_type = std::stoi(contour->Attribute("contour_type"), &sz);

				// Circle
				tinyxml2::XMLElement* circle = contour->FirstChildElement("circle");
				while (circle != nullptr) {
					double radius1 = std::stod(circle->FirstChildElement("radius1")->GetText(), &sz);
					double radius2 = std::stod(circle->FirstChildElement("radius2")->GetText(), &sz);

					unsigned int centre_id = std::stoi(contour->Attribute("id"), &sz);
					std::string centre = circle->FirstChildElement("centre")->GetText();
					std::vector<std::string> centre_coords;
					boost::split(centre_coords, centre, boost::is_any_of(" "));
					double centre_coordis[3];
					std::istringstream(centre_coords[0]) >> centre_coordis[0];
					std::istringstream(centre_coords[1]) >> centre_coordis[1];
					std::istringstream(centre_coords[2]) >> centre_coordis[2];

					piper::hbm::Node* a = hash_point[centre_id];
					int n = 50;
					piper::hbm::Contour* circle_cont = new piper::hbm::Contour(id, seq_no, body_region, a, planeid, radius1, radius2, n);
					poly_cont[id] = circle_cont;

					circle_contour.push_back(circle_cont);

					circle = circle->NextSiblingElement("circle");
				}

				// Node
				tinyxml2::XMLElement* node = contour->FirstChildElement("node");
				while (node != nullptr) {
					polycheck = 1;
					unsigned int node_id = std::stol(node->Attribute("id"), &sz);

					std::string node_pt = node->GetText();
					std::vector<std::string> node_coords;
					boost::split(node_coords, node_pt, boost::is_any_of(" "));
					double node_coordis[3];
					std::istringstream(node_coords[0]) >> node_coordis[0];
					std::istringstream(node_coords[1]) >> node_coordis[1];
					std::istringstream(node_coords[2]) >> node_coordis[2];

					Id newid = Node::getIdfromIdFormat(IdFormat("Contour_Nodes", node_id));
					Node* newnode = new Node(newid, node_coordis[0], node_coordis[1], node_coordis[2]);
					p_vec.push_back(newnode);
					node_vec.push_back(newnode);
					hash_point.insert(std::pair<int, Node*>(node_id, newnode));


					node = node->NextSiblingElement("node");
				}
				if (polycheck){
					piper::hbm::Contour* poly_contour = new piper::hbm::Contour(id, seq_no, body_region, planeid, lcsid, &p_vec);
					poly_cont[id] = poly_contour;
				}

				contour = contour->NextSiblingElement("contour");
			}


			//FRAME or PLANE
			tinyxml2::XMLElement* frame = bodyRegion->FirstChildElement("frame");
			while (frame != nullptr) {
				Frame* p = new Frame();
				p->parseXml(frame);
				m_frames.setEntity(p);


				element = element->NextSiblingElement("Frames");
			}

			bodyRegion = bodyRegion->NextSiblingElement("bodyRegion");
		}

		*contour_map = poly_cont;
		*noddie = node_vec;


		// ]============================================================================

		int region = 0;
		m_hbm_contours.clear();


		typedef std::map<int, Contour*>::iterator it_type;
		for (it_type iterator = contour_map->begin(); iterator != contour_map->end(); iterator++)
		{
			region = iterator->second->get_body_region();
			switch (region)
			{
			case 1:
			{
				m_hbm_contours.Right_Foot.push_back(iterator->second);
				break;
			}
			case 2:
			{
				m_hbm_contours.Left_Foot.push_back(iterator->second);
				break;
			}
			case 3:
			{
				m_hbm_contours.Right_Ankle_to_Calf.push_back(iterator->second);
				break;
			}
			case 4:
			{
				m_hbm_contours.Left_Ankle_to_Calf.push_back(iterator->second);
				break;
			}
			case 5:
			{
				m_hbm_contours.Right_Knee_lower.push_back(iterator->second);
				break;
			}
			case 6:
			{
				m_hbm_contours.Left_Knee_lower.push_back(iterator->second);
				break;
			}
			case 7:
			{
				m_hbm_contours.Right_Knee_upper.push_back(iterator->second);
				break;
			}
			case 8:
			{
				m_hbm_contours.Left_Knee_upper.push_back(iterator->second);
				break;
			}
			case 9:
			{
				m_hbm_contours.Right_Thigh.push_back(iterator->second);
				break;
			}
			case 10:
			{
				m_hbm_contours.Left_Thigh.push_back(iterator->second);
				break;
			}
			case 11:
			{
				m_hbm_contours.Hip.push_back(iterator->second);
				break;
			}
			case 12:
			{
				m_hbm_contours.Abdomen.push_back(iterator->second);
				break;
			}
			case 13:
			{
				m_hbm_contours.Thorax.push_back(iterator->second);
				break;
			}
			case 14:
			{
				m_hbm_contours.Neck.push_back(iterator->second);
				break;
			}
			case 15:
			{
				m_hbm_contours.Head.push_back(iterator->second);
				break;
			}
			case 16:
			{
				m_hbm_contours.Right_Palm.push_back(iterator->second);
				break;
			}
			case 17:
			{
				m_hbm_contours.Left_Palm.push_back(iterator->second);
				break;
			}
			case 18:
			{
				m_hbm_contours.Right_Forearm.push_back(iterator->second);
				break;
			}
			case 19:
			{
				m_hbm_contours.Left_Forearm.push_back(iterator->second);
				break;
			}
			case 20:
			{
				m_hbm_contours.Right_Elbow_lower.push_back(iterator->second);
				break;
			}
			case 21:
			{
				m_hbm_contours.Left_Elbow_lower.push_back(iterator->second);
				break;
			}
			case 22:
			{
				m_hbm_contours.Right_Elbow_upper.push_back(iterator->second);
				break;
			}
			case 23:
			{
				m_hbm_contours.Left_Elbow_upper.push_back(iterator->second);
				break;
			}
			case 24:
			{
				m_hbm_contours.Right_Biceps.push_back(iterator->second);
				break;
			}
			case 25:
			{
				m_hbm_contours.Left_Biceps.push_back(iterator->second);
				break;
			}
			case 26:
			{
				m_hbm_contours.Right_biceps_to_shoulder.push_back(iterator->second);
				break;
			}
			case 27:
			{
				m_hbm_contours.Left_biceps_to_shoulder.push_back(iterator->second);
				break;
			}
			case 28:
			{
				m_hbm_contours.Hip_right.push_back(iterator->second);
				break;
			}
			case 29:
			{
				m_hbm_contours.Hip_left.push_back(iterator->second);
				break;
			}
			case 30:
			{
				m_hbm_contours.Keypoints.push_back(iterator->second);
				break;
			}
			case 31:
			{
				m_hbm_contours.Right_Abdomen.push_back(iterator->second);
				break;
			}
			case 32:
			{
				m_hbm_contours.Left_Abdomen.push_back(iterator->second);
				break;
			}
			case 33:
			{
				m_hbm_contours.Right_Thorax.push_back(iterator->second);
				break;
			}
			case 34:
			{
				m_hbm_contours.Left_Thorax.push_back(iterator->second);
				break;
			}

			}
		}



		m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Palm);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Palm);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Foot);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Thigh);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Foot);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Ankle_to_Calf);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Ankle_to_Calf);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Knee_lower);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Knee_lower);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Knee_upper);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Knee_upper);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Thigh);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Hip);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Abdomen);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Thorax);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Neck);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Head);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Forearm);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Forearm);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Elbow_lower);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Elbow_lower);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Elbow_upper);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Elbow_upper);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Biceps);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Biceps);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Right_biceps_to_shoulder);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Left_biceps_to_shoulder);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Hip_right);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Hip_left);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Keypoints);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Abdomen);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Abdomen);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Thorax);
		m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Thorax);



		*m_hbm_cont = m_hbm_contours;

	std::cout << "End\n";
}

}
}
