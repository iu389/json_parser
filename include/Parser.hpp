#pragma once

// cpp headers
#include <string>
// my headers
#include "Lexer.hpp"

class Parser
{
    public:
        Parser(const std::string json_data);
        void Parse();
    private:
        Lexer lexer;
};