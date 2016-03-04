#ifndef HELPER_H
#define HELPER_H

#include <array>
#include <map>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

#include "types.h"

#define BOOST_FILESYSTEM_NO_DEPRECATED
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>

/** \ingroup libhbm
 * @{
 */
#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

namespace piper {
	namespace hbm {

        inline std::istream& safeGetline(std::istream& is, std::string& t)
        {
            t.clear();

            // The characters in the stream are read one-by-one using a std::streambuf.
            // That is faster than reading them one-by-one using the std::istream.
            // Code that uses streambuf this way must be guarded by a sentry object.
            // The sentry object performs various tasks,
            // such as thread synchronization and updating the stream state.

            std::istream::sentry se(is, true);
            std::streambuf* sb = is.rdbuf();

            for (;;) {
                int c = sb->sbumpc();
                switch (c) {
                case '\n':
                    return is;
                case '\r':
                    if (sb->sgetc() == '\n')
                        sb->sbumpc();
                    return is;
                case EOF:
                    // Also handle the case when the last line has no line ending
                    if (t.empty())
                        is.setstate(std::ios::eofbit);
                    return is;
                default:
                    t += (char)c;
                }
            }
        }

        inline std::istream& safeGetline(std::istream& is, std::string& t, std::vector<int>const& comment, unsigned int& count, bool& iscomment)
        {
            t.clear();

            // The characters in the stream are read one-by-one using a std::streambuf.
            // That is faster than reading them one-by-one using the std::istream.
            // Code that uses streambuf this way must be guarded by a sentry object.
            // The sentry object performs various tasks,
            // such as thread synchronization and updating the stream state.

            std::istream::sentry se(is, true);
            std::streambuf* sb = is.rdbuf();
            count++;
            int c = sb->sbumpc();
            // first caractere is a comment
            iscomment = false;
            if (std::find(comment.begin(), comment.end(), c) != comment.end())
                iscomment = true;
            else
                t += (char)c;
        
            if (c == '\n' || c == '\r') {
                return is;
            }
            else if (c == EOF) {
                is.setstate(std::ios::eofbit);
                return is;
            }

            for (;;) {
                int c = sb->sbumpc();

                switch (c) {
                case '\n':
                    return is;
                case '\r':
                    if (sb->sgetc() == '\n')
                        sb->sbumpc();
                    return is;
                case EOF:
                    // Also handle the case when the last line has no line ending
                    if (t.empty())
                        is.setstate(std::ios::eofbit);
                    return is;
                default:
                    if (!iscomment)
                        t += (char)c;
                }
            }
        }

        inline std::istream& safeGetlineNoSkipcomment(std::istream& is, std::string& t, std::vector<int>const& comment, unsigned int& count, bool& iscomment)
        {
            t.clear();

            // The characters in the stream are read one-by-one using a std::streambuf.
            // That is faster than reading them one-by-one using the std::istream.
            // Code that uses streambuf this way must be guarded by a sentry object.
            // The sentry object performs various tasks,
            // such as thread synchronization and updating the stream state.

            std::istream::sentry se(is, true);
            std::streambuf* sb = is.rdbuf();
            count++;

            int c = sb->sbumpc();
            iscomment = false;
            // first caractere is a comment
            if (std::find(comment.begin(), comment.end(), c) != comment.end())
                iscomment = true;
            t += (char)c;

            if (c == '\n' || c == '\r') {
                return is;
            }
            else if (c == EOF) {
                is.setstate(std::ios::eofbit);
                return is;
            }

            for (;;) {
                int c = sb->sbumpc();


                switch (c) {
                case '\n':
                    return is;
                case '\r':
                    if (sb->sgetc() == '\n')
                        sb->sbumpc();
                    return is;
                case EOF:
                    // Also handle the case when the last line has no line ending
                    if (t.empty())
                        is.setstate(std::ios::eofbit);
                    return is;
                default:
                    t += (char)c;
                }
            }
        }

        inline std::istream& safeGetlineNoSkipcomment(std::istream& is, std::string& t, std::vector<int>const& comment, bool& iscomment)
        {
            unsigned int count = 0;
            return safeGetlineNoSkipcomment(is, t, comment, count, iscomment);
        }

        inline std::istream& safeGetlineAndKeywordsNoSkip(std::istream& is, std::string& t, std::vector<int>const& comment, unsigned int& count, bool& iscomment, std::string& kw)
        {
            t.clear();
            kw.clear();
            // The characters in the stream are read one-by-one using a std::streambuf.
            // That is faster than reading them one-by-one using the std::istream.
            // Code that uses streambuf this way must be guarded by a sentry object.
            // The sentry object performs various tasks,
            // such as thread synchronization and updating the stream state.

            std::istream::sentry se(is, true);
            std::streambuf* sb = is.rdbuf();
            count++;


            int c = sb->sbumpc();
            bool firstwordend = false;
            iscomment = false;
            // first caractere is a comment
            if (std::find(comment.begin(), comment.end(), c) != comment.end()) {
                iscomment = true;
                firstwordend = true;
                t += (char)c;
            }
            else {
                t += (char)c;
                kw += (char)c;
            }

            if (c == '\n' || c == '\r') {
                return is;
            }
            else if (c == EOF) {
                is.setstate(std::ios::eofbit);
                return is;
            }


            for (;;) {
                int c = sb->sbumpc();


                if (!firstwordend) {
                    if (c == ' ' || c == '\t')
                        firstwordend = true;
                }

                switch (c) {

                case '\n':
                    return is;
                case '\r':
                    if (sb->sgetc() == '\n')
                        sb->sbumpc();
                    return is;
                case EOF:
                    // Also handle the case when the last line has no line ending
                    if (t.empty())
                        is.setstate(std::ios::eofbit);
                    return is;
                default:
                        t += (char)c;
                    if (!firstwordend)
                        kw += (char)c;

                }
            }
        }

        inline std::istream& safeGetlineAndKeywords(std::istream& is, std::string& t, std::vector<int>const& comment, unsigned int& count, bool& iscomment, std::string& kw)
        {
            t.clear();
            kw.clear();
            // The characters in the stream are read one-by-one using a std::streambuf.
            // That is faster than reading them one-by-one using the std::istream.
            // Code that uses streambuf this way must be guarded by a sentry object.
            // The sentry object performs various tasks,
            // such as thread synchronization and updating the stream state.

            std::istream::sentry se(is, true);
            std::streambuf* sb = is.rdbuf();
            count++;


            int c = sb->sbumpc();
            bool firstwordend = false;
            iscomment = false;
            // first caractere is a comment
            if (std::find(comment.begin(), comment.end(), c) != comment.end()) {
                iscomment = true;
                firstwordend = true;
                t += (char)c;
            }
            else {
                t += (char)c;
                kw += (char)c;
            }

            if (c == '\n' || c == '\r') {
                return is;
            }
            else if (c == EOF) {
                is.setstate(std::ios::eofbit);
                return is;
            }


            for (;;) {
                int c = sb->sbumpc();


                if (!firstwordend) {
                    if (c == ' ' || c == '\t')
                        firstwordend = true;
                }

                switch (c) {
                    
                case '\n':
                    return is;
                case '\r':
                    if (sb->sgetc() == '\n')
                        sb->sbumpc();
                    return is;
                case EOF:
                    // Also handle the case when the last line has no line ending
                    if (t.empty())
                        is.setstate(std::ios::eofbit);
                    return is;
                default:
                    if (!iscomment)
                        t += (char)c;
                    if (!firstwordend)
                        kw += (char)c;

                }
            }
        }

        inline std::istream& safeGetlineAndKeywords(std::istream& is, std::string& t, std::vector<int>const& comment, unsigned int& count, std::string& kw)
        {
            t.clear();
            kw.clear();
            // The characters in the stream are read one-by-one using a std::streambuf.
            // That is faster than reading them one-by-one using the std::istream.
            // Code that uses streambuf this way must be guarded by a sentry object.
            // The sentry object performs various tasks,
            // such as thread synchronization and updating the stream state.

            std::istream::sentry se(is, true);
            std::streambuf* sb = is.rdbuf();
            count++;


            bool firstwordend = false;

            for (;;) {
                int c = sb->sbumpc();

                if (!firstwordend) {
                    if (c == ' ' || c == '\t')
                        firstwordend = true;
                }

                switch (c) {

                case '\n':
                    return is;
                case '\r':
                    if (sb->sgetc() == '\n')
                        sb->sbumpc();
                    return is;
                case EOF:
                    // Also handle the case when the last line has no line ending
                    if (t.empty())
                        is.setstate(std::ios::eofbit);
                    return is;
                default:
                    t += (char)c;
                    if (!firstwordend)
                        kw += (char)c;

                }
            }
        }


        /** Brief returns a string of the absolute path of the file pointed by the parameter path. This is done by adding the prefix path pointed by the parameter originpath.
        * In case the parameter path is already absolute, it is returned as is.
        */
		HBM_EXPORT std::string absolutePath(std::string const& path, std::string const& originpath);


        /** Brief returns a string of the relative path of the file pointed by the parameter path. The returned path is relative to the path pointed by the parameter relative_to.
        */
        HBM_EXPORT boost::filesystem::path relativePath(const boost::filesystem::path &path, const boost::filesystem::path &relative_to);

		std::string space2underscore(std::string const& text);


		std::vector<std::string> split(const std::string &s, char delim);
		bool dirExists(const char *path);
		bool fileExists(const char *file);
		//inline bool isComment(const std::string &line, const std::string& comment) {
		//	return (line[0] == comment[0]);
		//};

		//inline bool isComment(const std::string &line, const std::vector<std::string>& comment) {
		//	return (std::find(comment.begin(), comment.end(), line.substr(0, 1)) != comment.end());
		//};

		//inline bool getline_skipcomments(std::ifstream &file, std::string &line, std::string& comment, unsigned int& count)
		//{
  //          while (safeGetline(file, line)) {
		//		count++;
		//		if (!isComment(line, comment)) {
		//			line.erase(line.find_last_not_of(" \r\t") + 1);
		//			return true;
		//		}
		//	}
		//	return false;
		//};
		//inline bool getline_skipcomments(std::ifstream &file, std::string &line, std::vector<std::string>& comment, unsigned int& count) {
  //          while (!safeGetline(file, line).eof()) {
		//		count++;
		//		if (!isComment(line, comment)) {
		//			line.erase(line.find_last_not_of(" \r\t") + 1);
		//			return true;
		//		}
		//	}
		//	return false;
		//};

		void copyline(std::ofstream &outfile, std::vector<std::string> &line);
		void copyline(std::ofstream &outfile, std::string &line);
		//void copyline_comments(std::ifstream &file, std::ofstream &outfile, std::string &line, std::string& comment);
		//void copyline_onlycomments(std::ifstream &file, std::ofstream &outfile, std::string &line, std::string& comment);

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
		size_t uniqueValue(typename std::vector<T> &v) {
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
