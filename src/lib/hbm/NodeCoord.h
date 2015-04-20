#ifndef NODECOORD__H
#define NODECOORD__H

#include <iostream>

namespace piper {
	namespace hbm {



		class Nodecoord {
		public:
			Nodecoord(): m_x(0), m_y(0), m_z(0) {};
			Nodecoord(double x, double y, double z): m_x(x), m_y(y), m_z(z) {}; 
			double& getX() {return m_x;};
			double& getY() {return m_y;};
			double& getZ() {return m_z;};
			const double& getX() const {return m_x;};
			const double& getY() const {return m_y;};
			const double& getZ() const {return m_z;};
		private:
			double m_x;
			double m_y;
			double m_z;
		};
        inline std::ostream& operator << (std::ostream& ostr, Nodecoord const& node) {return ostr<<node.getX()<<" "<<node.getY()<<" "<<node.getZ();}

	}
}

#endif