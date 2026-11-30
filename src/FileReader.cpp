#include "FileReader.hpp"

#include <fstream>
#include <stdexcept>
#include <string>
#include <filesystem>

namespace file_io
{
    std::string readFile(const std::filesystem::path& p)
    {
        std::ifstream file(
            p,
            std::ios::binary | std::ios::ate
        );

        if (!file)
        {
            throw std::runtime_error(
                "Failed to open file: " + p.string()
            );
        }

        const std::streamoff size = file.tellg();

        if (size < 0)
        {
            throw std::runtime_error(
                "Failed to determine file size"
            );
        }

        std::string contents(
            static_cast<std::size_t>(size), '\0'
        );

        file.seekg(0, std::ios::beg);

        if (!file.read(contents.data(), size))
        {
            throw std::runtime_error(
                "Failed to read file: " + p.string()
            );
        }

        return contents;
    }
}