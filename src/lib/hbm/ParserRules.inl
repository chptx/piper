#include <iomanip>


namespace piper {
	namespace hbm {

		template<class T>
		void catchParameterValueinLineFixeFormat(std::stringstream& ss, Var<T>* var, int offset, int length, int repeat) {
			if (offset>0)
				ss.seekg(offset, std::ios_base::cur);
			int n=0;
			while ((!ss.eof()) & (n<repeat)) {
				//for (int r=0; r<catchrule.m_repeat; r++) {
				//ss >> std::setw(length) >> *var;
				T tmp;
				ss >> fixedwidth_read( tmp, length);
				var->setValue( n, tmp);
				n++;
			}

		}


		template<class T>
		std::istream& operator>>(std::istream& is, Var<T>& obj)
		{
			// read obj from stream
			T tmp;
			is >> tmp;
			obj.m_var.push_back( tmp);
			return is;
		}

		template<class T>
		std::ostream& operator<<(std::ostream& is, const Var<T>& obj)
		{
			// read obj from stream
			for (size_t s=0; s< obj.getSize(); s++) {
				is << obj.m_var[s];
			}
			return is;
		}




	}
}
