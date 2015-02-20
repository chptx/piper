#include <iomanip>


namespace piper {
	namespace hbm {
		namespace parser {

			template<class T>
			void catchParameterValueinLineFixeFormat(std::stringstream& ss, Var<T>* var, const int& offset, const int& length, const int& repeat) {
				if (offset>0)
					ss.seekg(offset, std::ios_base::cur);
				int n=0;
				while ((!ss.eof()) & (n<repeat)) {
					ss >> fixedwidth_read( var, length);
					n++;
				}

			}


			template<class T>
			std::istream& operator>>(std::istream& is, Var<T>* obj)
			{
				// read obj from stream
				T tmp;
				is >> tmp;
				obj->m_var.push_back( tmp);
				//obj.setValue( tmp);
				return is;
			}

			template<class T>
			std::ostream& operator<<(std::ostream& is, const Var<T>* obj)
			{
				// read obj from stream
				for (size_t s=0; s< obj.getSize(); s++) {
					is << obj->m_var[s];
				}
				return is;
			}

		}



	}
}
