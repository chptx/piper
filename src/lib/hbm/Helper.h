#ifndef HELPER_H
#define HELPER_H

#include <array>
#include <map>
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>

#include "types.h"

/** \ingroup libhbm
 * @{
 */
namespace piper {
	namespace hbm {
		// **********************************************************
		// To define typedef based on string
		// **********************************************************
		class stringTypeDef {
		public:
			stringTypeDef() {};
			stringTypeDef(const std::string &strname) : m_type(strname) {};
			std::string getName() const {return m_type;};
			void setName(const std::string &strname)  {m_type=strname;};
			bool operator== (const std::string &other) const {
				return (m_type == other) ;
			}
			bool operator!= (const std::string &other) {
				return !(*this == other);
			}
			bool operator== (const stringTypeDef &other) const {
				return (m_type == other.getName()) ;
			}
			bool operator!= (const stringTypeDef &other) {
				return !(*this == other);
			}
			bool operator< (const stringTypeDef &other) const {
				return (m_type < other.getName()) ;
			}
			bool operator> (const stringTypeDef &other) const {
				return !(m_type < other.getName()) ;
			}
		protected:

		private:
			std::string m_type;
		};


		// **********************************************************
		// FilePart utility
		// **********************************************************
		struct FileParts
		{
			std::string path;
			std::string name;
			std::string ext;
			std::string fullname() const {	return path+name+ext;}
			//void print() const {
			//	std::cout << "file directory : " << path << std::endl;
			//	std::cout << "file           : " <<  name << ext << std::endl<<std::endl;
			//}
		};
		// utility
		FileParts fileparts(const std::string& filename);
		FileParts fileparts(const std::string& directory, const std::string& filename);
		std::vector<std::string> split(const std::string &s, char delim);
		bool dirExists(const char *path);
		bool fileExists(const char *file);
		bool getline_skipcomments(std::ifstream &file, std::string &line, std::string& comment, unsigned int& count);
		bool getline_skipcomments(std::ifstream &file, std::string &line, std::vector<std::string>& comment, unsigned int& count);
		void copyline(std::ofstream &outfile, std::vector<std::string> &line);
		void copyline(std::ofstream &outfile, std::string &line);
		void copyline_comments(std::ifstream &file, std::ofstream &outfile, std::string &line, std::string& comment);
		void copyline_onlycomments(std::ifstream &file, std::ofstream &outfile, std::string &line, std::string& comment);
		bool isComment( const std::string &line, const std::string& comment);
		bool isComment( const std::string &line, const std::vector<std::string>& comment);
		// **********************************************************
		// fixed width cout
		// **********************************************************
		template <typename T, int W>
		struct FixedWidthVal {
			FixedWidthVal(T v_) : v(v_) {}
			T v;
		};
		template <typename T, int W>
		std::ostream& operator<< (std::ostream& ostr, const FixedWidthVal<T,W> &fwv) {
			return ostr << std::setw(W) << fwv.v;
		}

		// **********************************************************
		// unique value in vecor
		// **********************************************************
		template< typename T>
		int uniqueValue(typename std::vector<T> &v) {
			typename std::vector<T>::iterator it;
			it = std::unique (v.begin(), v.end());
			v.resize( std::distance(v.begin(),it) );
			return v.size();
		}

		// **********************************************************
		// linspace
		// **********************************************************
		template< typename T>
		std::vector<T> linspace(T min, T max, int n) {
			std::vector<T> result;
            if (n<=1)
                return result;
			// vector iterator
			int iterator = 0;
			for (int i = 0; i <= n; i++) {
				double temp = min + i*(max-min)/(n - 1);
				result.insert(result.begin() + iterator, (T)temp);
				iterator++;
			}
			result.insert(result.begin() + iterator, max);
			return result;
        }

        /** Compute the least square sphere \param center \param radius which best fits the \param points. It uses a maximim number of \param maxIterations for the fixed-point algorithm.
         * \see Theory from http://www.geometrictools.com/Documentation/LeastSquaresFitting.pdf
         * @return the effective number of iteration of the fixed-point algorithm.
         */
        unsigned int fitSphere(VCoord const& points, Coord& center, double& radius, unsigned int maxIterations=1000);

	}
}
/** @} */

#endif
