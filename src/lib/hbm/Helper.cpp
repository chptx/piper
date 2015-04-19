#include "Helper.h"

#include <sstream>
#include <sys/stat.h>
#include <fstream>

using namespace std;
namespace piper { 
	namespace hbm {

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
				return getline_skipcomments( file, line, comment[0], count);
			else {
				bool ret=false;
				bool spy=false;
				while (getline (file,line)) {
					count++;
					spy=true;
					for (vector<string>::const_iterator it=comment.begin(); it!=comment.end(); ++it) {
						if(line.find(*it) != 0)
							spy=false;
					}
					if (spy) {
						line.erase(line.find_last_not_of(" \r\t")+1);
						ret=true;
						return ret;
					}
				}
				return ret;
			}
		}

		bool getline_skipcomments(ifstream &file, string &line, string& comment, unsigned int& count)
		{
			bool ret=false;
			while (getline (file,line)) {
				count++;
				//if (line.compare(0,1,comment,0,comment.length()) != 0) {
				if (line.find(comment) != 0) {
					line.erase(line.find_last_not_of(" \r\t")+1);
					ret=true;
					return ret;
				}
			}
			return ret;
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

		bool isComment( std::string &line, std::string& comment) {
			if (line.compare(0,1,comment,0,comment.length()) == 0)
				return true;
			else
				return false;
		}


	}
}
