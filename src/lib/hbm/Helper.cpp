#include "Helper.h"

#include <sstream>
#include <sys/stat.h>
#include <string>

using namespace std;



namespace piper { 
	namespace hbm {


        
     
        
        std::string absolutePath(std::string const& inputpath, std::string const& originpath) {
			boost::filesystem::path path(inputpath);
			if (path.is_absolute())
				return inputpath;
			else {
				boost::filesystem::path absolutePath(originpath);
				absolutePath /= inputpath;
				return  absolutePath.string();
			}
		}

		// boost::filesystem doesn't have this functionnality !
		boost::filesystem::path relativePath(const boost::filesystem::path &path, const boost::filesystem::path &relative_to)
		{
			namespace fs = boost::filesystem;

            if (path.empty())
                return path;

			// create absolute paths
			fs::path p = fs::absolute(path);
			fs::path r = fs::absolute(relative_to);

			// if root paths are different, return absolute path
			if (p.root_path() != r.root_path())
				return p;

			// initialize relative path
			fs::path result;

			// find out where the two paths diverge
			fs::path::const_iterator it_path = p.begin();
			fs::path::const_iterator it_relative_to = r.begin();
			while (*it_path == *it_relative_to && it_path != p.end() && it_relative_to != r.end()) {
				++it_path;
				++it_relative_to;
			}

			// add "../" for each remaining token in relative_to
			while (it_relative_to != r.end()) {
				result /= "..";
				++it_relative_to;
			}

			// add remaining path
			while (it_path != p.end()) {
				result /= *it_path;
				++it_path;
			}

			return result;
		}
	
	string space2underscore(string const& text)
		{
			string textreturn( text);
			replace(textreturn.begin(), textreturn.end(), ' ', '_');
			return textreturn;
		}


		std::vector<std::string> split(const std::string &s, char delim) {
			std::vector<std::string> elems;
			std::stringstream ss(s);
			std::string item;
			while (std::getline(ss, item, delim)) {
				elems.push_back(item);
			}
			return elems;
		}

		bool dirExists(const char *path)
		{
			struct stat info;

			if(stat( path, &info ) != 0)
				return 0;
			else if(info.st_mode & S_IFDIR)
				return 1;
			else
				return 0;
		}

		bool fileExists(const char *file)
		{
			struct stat info;
			// file attribute
			int ret = stat(file, &info);
			if(ret != 0)
				return 0;
			else
				return 1;
		}


// inspired by http://www.geometrictools.com/GTEngine/Include/GteApprSphere3.h
unsigned int fitSphere(VCoord const& points, Coord& center, double& radius, unsigned int maxIterations)
{
    typedef double Real;
    unsigned int numPoints = points.size();

    // Compute the average of the data points.
    Coord average = points[0];
    for (int i = 1; i < points.size(); ++i)
        average += points[i];
    Real invNumPoints = 1./static_cast<Real>(numPoints);
    average *= invNumPoints;
    // The initial guess for the center.
    center = average;

    unsigned int iteration;
    for (iteration = 0; iteration < maxIterations; ++iteration) {
        // Update the iterates.
        Coord current = center;

        // Compute average L, dL/da, dL/db, dL/dc.
        double lenAverage = 0.;
        Coord derLenAverage = Coord::Zero();
        for (unsigned int i = 0; i < numPoints; ++i) {
            Coord diff = points[i] - center;
            Real length = diff.norm();
            if (length > 0.){
                lenAverage += length;
                Real invLength = ((Real)1) / length;
                derLenAverage -= invLength * diff;
            }
        }
        lenAverage *= invNumPoints;
        derLenAverage *= invNumPoints;

        center = average + lenAverage * derLenAverage;
        radius = lenAverage;

        if ((center-current).isApprox(Coord::Zero()))
            break;
    }
    return ++iteration;


}

void getFiles(const std::string& p, const std::string& ext, std::vector<std::string>& ret)
{
    boost::filesystem::path root(p);
    //root = root.parent_path();
    if (!fs::exists(root) || !fs::is_directory(root)) return;

    fs::directory_iterator end_itr;

    // cycle through the directory
    for (fs::directory_iterator itr(p); itr != end_itr; ++itr)
    {
        // If it's not a directory, list it. If you want to list directories too, just remove this check.
        if (is_regular_file(itr->path()) && itr->path().extension() == ext) 
            ret.push_back(itr->path().string());
    }
}

void getValidName(std::string& name, std::vector<std::string> const& listnames) {
    // find history name that starts with trame
    std::vector<unsigned int> storenumber;
    for (auto const& cur : listnames) {
        if (name == cur)
            storenumber.push_back(0);
        else {
            std::size_t pos = cur.find_last_of("_");
            if (pos != std::string::npos && name == cur.substr(0, pos)) {// possibliy an auto increment name
                std::string check = cur.substr(pos + 1, std::string::npos);
                bool poscheck1 = check.find_last_not_of("0123456789") == std::string::npos;
                bool poscheck2 = check.find_first_of("0123456789") == 0;
                if (poscheck1 && poscheck2) {
                    int number;
                    std::stringstream os(check);
                    os >> number;
                    storenumber.push_back(number);
                }
            }
        }
    }
    if (storenumber.size() > 0) {
        std::sort(storenumber.begin(), storenumber.end());
        unsigned int number = storenumber.back();
        std::stringstream ss;
        number += 1;
        ss << number;
        std::string newnumber;
        ss >> newnumber;
        name = name + "_" + newnumber;
    }
    else
        name = name + "_0";
}

}
}
