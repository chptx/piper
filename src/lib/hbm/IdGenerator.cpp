#include "IdGenerator.h"


namespace piper {
	namespace hbm {
		class Node;
		template <> int IdGenerator<Node>::lastId = -1;
		template <>	unsigned int IdGenerator<Node>::counter = 0;
		class Element1D;
		template <> int IdGenerator<Element1D>::lastId = -1;
		template <>	unsigned int IdGenerator<Element1D>::counter = 0;
		class Element2D;
		template <> int IdGenerator<Element2D>::lastId = -1;
		template <>	unsigned int IdGenerator<Element2D>::counter = 0;
		class Element3D;
		template <> int IdGenerator<Element3D>::lastId = -1;
		template <>	unsigned int IdGenerator<Element3D>::counter = 0;
		class Group;
		template <> int IdGenerator<Group>::lastId = -1;
		template <>	unsigned int IdGenerator<Group>::counter = 0;
		class FEFrame;
		template <> int IdGenerator<FEFrame>::lastId = -1;
		template <>	unsigned int IdGenerator<FEFrame>::counter = 0;
		class FEModelParameter;
		template <> int IdGenerator<FEModelParameter>::lastId = -1;
		template <>	unsigned int IdGenerator<FEModelParameter>::counter = 0;



	}
}

