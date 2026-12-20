#pragma once
#include "16steps.h"
#include <string>

struct Track
{
    Pattern pattern{};
    std::string name;
    std::string file_path;

    Track(std::string init_name, std::string init_file_path) : name(init_name), file_path(init_file_path)
    {
    }
};