#ifndef PLATFORM_FILESYSTEM_H_
#define PLATFORM_FILESYSTEM_H_

#include <cstdint>
#include <string>

namespace pf
{

// Resolve lower-cased path components relative to root (a folder ending in '/') to their on-disk spelling.
// Mixed-case components are preserved for paths, such as save-profile names, where guest case is significant.
std::string resolveCase(const std::string& root, const std::string& path);

// Total and free bytes of the volume that holds the folder; false if unknown.
bool diskSpace(const std::string& folder, uint64_t* total, uint64_t* free);

}

#endif
