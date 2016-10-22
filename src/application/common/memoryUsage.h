#ifndef MEMORYUSAGE_H
#define MEMORYUSAGE_H

#include <cstdlib>

namespace piper {
/// \returns the process memory usage in bytes
std::size_t getMemoryUsage();
}

#endif
