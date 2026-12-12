#include <platform/filesystem.h>
#include <psp2/io/devctl.h>
#include <dirent.h>
#include <cstring>
#include <strings.h>

namespace pf
{

std::string resolveCase(const std::string& root, const std::string& path)
{
    // The guest Win32 layer lower-cases ordinary paths, but the user's game files retain names such as
    // GLOBAL/GLOBALA.BUN. Resolve each lowercase component against the actual directory entry spelling.
    // Mixed-case components are kept as requested: C:\\save paths preserve the game's profile prefix ("Aname").
    std::string resolved;
    std::string directory = root;
    size_t start = 0;
    while (start < path.size())
    {
        const size_t slash = path.find('/', start);
        const size_t end = slash == std::string::npos ? path.size() : slash;
        const std::string component = path.substr(start, end - start);
        if (component.empty())
        {
            if (!resolved.empty() && resolved.back() != '/')
                resolved += '/';
        }
        else
        {
            std::string actual = component;
            const bool hasWildcard = component.find_first_of("*?") != std::string::npos;
            bool lowercase = true;
            for (char c : component)
            {
                if (c >= 'A' && c <= 'Z')
                {
                    lowercase = false;
                    break;
                }
            }
            if (!hasWildcard && lowercase)
            {
                DIR* dir = opendir(directory.c_str());
                if (dir)
                {
                    struct dirent* entry;
                    while ((entry = readdir(dir)) != nullptr)
                    {
                        if (strcasecmp(entry->d_name, component.c_str()) == 0)
                        {
                            actual = entry->d_name;
                            break;
                        }
                    }
                    closedir(dir);
                }
            }
            resolved += actual;
            if (slash != std::string::npos)
            {
                resolved += '/';
                directory += actual + '/';
            }
        }
        if (slash == std::string::npos)
            break;
        start = slash + 1;
    }
    return resolved;
}

bool diskSpace(const std::string& folder, uint64_t* total, uint64_t* free)
{
    // The device of the folder ("ux0:"), queried with devctl 0x3001.
    SceIoDevInfo info;
    memset(&info, 0, sizeof(info));
    const std::string device = folder.substr(0, folder.find(':') + 1);
    if (sceIoDevctl(device.c_str(), 0x3001, nullptr, 0, &info, sizeof(info)) < 0)
        return false;
    *total = uint64_t(info.max_size);
    *free = uint64_t(info.free_size);
    return true;
}

}
