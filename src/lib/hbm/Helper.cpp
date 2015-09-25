#include "Helper.h"

#include <sstream>
#include <sys/stat.h>
#include <fstream>
#include <string>

using namespace std;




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

namespace piper { 
	namespace hbm {

		string space2underscore(string const& text)
		{
			string textreturn( text);
			replace(textreturn.begin(), textreturn.end(), ' ', '_');
			return textreturn;
		}

FileParts fileparts(const string& directory, const string& filename)
		{

			const string os_pathsep("/");

			int idx0 = directory.rfind(os_pathsep);
			int idx1 = filename.rfind(".");

			FileParts fp;
			if (directory.length()==0) fp.path.clear() ;
			else {
				if (idx0 == directory.npos) fp.path = directory;
				else fp.path = directory + os_pathsep;
			}

			//if (idx0 == directory.npos && directory.length()>0) fp.path = directory;
			//else if (idx0 == directory.npos && directory.length()==0) fp.path.clear() ;
			//else if (idx0 != directory.npos && directory.length()>0) fp.path = directory + os_pathsep;;
			//else fp.path = directory.substr(0,idx0+1);
			//else fp.path = directory + os_pathsep;
			fp.name = filename.substr(0,idx1);
			fp.ext  = filename.substr(idx1);

			return fp;
		}

		FileParts fileparts(const string& filename)
		{

			const string os_pathsep("/");

			int idx0 = filename.rfind(os_pathsep);
			int idx1 = filename.rfind(".");

			FileParts fp;
			if (idx0 == filename.npos) fp.path.clear() ;
			else fp.path = filename.substr(0,idx0+1);
			fp.name = filename.substr(idx0+1,idx1-idx0-1);
			fp.ext  = filename.substr(idx1);

			return fp;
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

		bool getline_skipcomments(ifstream &file, string &line, vector<string>& comment, unsigned int& count) {
			if (comment.size()==0)
                return !getline(file,line).eof();
			else {
                while (!getline(file,line).eof()) {
					count++;
					if (!isComment( line, comment)) {
						line.erase(line.find_last_not_of(" \r\t")+1);
						return true;
					}
				}
				return false;
			}
		}

		bool getline_skipcomments(ifstream &file, string &line, string& comment, unsigned int& count)
		{
			while (getline (file,line)) {
				count++;
				if (!isComment(line, comment)) {
					line.erase(line.find_last_not_of(" \r\t")+1);
					return true;
				}
			}
			return false;
		}

		void copyline(ofstream &outfile, vector<string> &line)
		{
			for (vector<string>::iterator it=line.begin(); it!=line.end(); ++it) {
				it->erase(it->find_last_not_of(" \r\t")+1);
				outfile << *it << endl;
			}
		}

		void copyline(ofstream &outfile, string &line)
		{
			line.erase(line.find_last_not_of(" \r\t")+1);
			outfile << line << endl;
		}

		void copyline_comments(ifstream &file, ofstream &outfile, string &line, string& comment) {
			while (getline (file,line)) {
					line.erase(line.find_last_not_of(" \r\t")+1);
					copyline( outfile, line);	
					if (line.find(comment) != 0) {
					return;
				}
			}
		}

		void copyline_onlycomments(ifstream &file, ofstream &outfile, string &line, string& comment) {
			while (getline (file,line)) {
				if (isComment(line, comment)) {
					line.erase(line.find_last_not_of(" \r\t")+1);
					copyline( outfile, line);	

				}
				else 
					return;
			}
		}

		bool isComment( const std::string &line, const std::string& comment) {
			return (line.compare(0,1,comment,0,comment.length()) == 0);
		}
		
		bool isComment( const string &line, const vector<string>& comment) {
			for (vector<string>::const_iterator it=comment.begin(); it!=comment.end(); ++it) {
				if (isComment(line, *it))
					return true;
			}
			return false;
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

}
}
