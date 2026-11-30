// cpp headers
#include <string>
#include <iostream>
// my headers
#include "Parser.hpp"
#include "Lexer.hpp"
#include "Token.hpp"


Parser::Parser(const std::string json_data) : lexer {json_data}
{}

void Parser::Parse()
{
  while( ! lexer.end_of_json_string() )
  {
    Token token = lexer.nextToken();
    if (token.type != TokenType::Error)
    {
        switch( token.type )
        {
            case TokenType::Colon:
                std::cout << "COLON\n";
                break;
            case TokenType::Comma:
                std::cout << "COMMA\n";
                break;
            case TokenType::LeftBrace:
                std::cout << "LEFT_BRACE\n";
                break;
            case TokenType::RightBrace:
                std::cout << "RIGHT_BRACE\n";
                break;
            case TokenType::LeftBracket:
                std::cout << "LEFT_BRACKET\n";
                break;
            case TokenType::RightBracket:
                std::cout << "RIGHT_BRACKET\n";
                break;
            case TokenType::String:
                std::cout << "STRING\n";
                break;
            case TokenType::Number:
                std::cout << "NUMBER\n";
                break;
            case TokenType::True:
                std::cout << "TRUE\n";
                break;
            case TokenType::False:
                std::cout << "FALSE\n";
                break;
            case TokenType::Null:
                std::cout << "NULL\n";
                break;
            case TokenType::EndOfFile:
                std::cout << "END-OF-FILE\n";
                break;
        }
    }
    else
    {
        std::cout << "ERROR PARSING JSON" << std::endl;
        break;
    }
  }
}
