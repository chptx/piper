#include <iomanip>

namespace piper {
	namespace hbm {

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
