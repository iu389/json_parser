// include main cpp library stuff
#include <iostream>
#include <fstream>

// include headers
#include "Lexer.hpp"
#include "Token.hpp"
#include "Parser.hpp"
#include "FileReader.hpp"

// main
int main()
{
    std::string json {""};

    try
    {
        json = file_io::readFile( "data/sample.json" );
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }

    Parser parser {json};
    parser.Parse();

    return 0;
}