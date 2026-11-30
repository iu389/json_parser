#pragma once

#include <fstream>
#include <string>
#include <filesystem>

namespace file_io
{
    std::string readFile(const std::filesystem::path& p);
}