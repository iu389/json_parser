// include main cpp library stuff
#include <iostream>
#include <fstream>

// include headers
#include "Lexer.hpp"
#include "Token.hpp"
#include "Parser.hpp"
#include "FileReader.hpp"
#include "LexerError.hpp"
#include "ParserError.hpp"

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

    try
    {
        parser.Parse();
    }
    catch(const LexerError& lexer_error)
    {
        std::cerr << lexer_error.what() << '\n';
        return 1;
    } 
    catch(const ParserError& parser_error)
    {
        
        std::cerr << parser_error.what() << '\n'; 
        return 1;
    }
    parser.printJson();
    return 0;
}