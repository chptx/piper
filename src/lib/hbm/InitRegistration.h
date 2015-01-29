#ifndef INITREGISTATION__H
#define INITREGISTATION__H

// msvc linker issue: (check on linux)
// Require to generate registration using static variable when link as static library with an application

//READER




namespace piper {
	namespace hbm{
		void Register();

	}
}
#endif