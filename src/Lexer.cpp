// cpp headers
#include <string>
#include <optional>
#include <regex>
#include <iostream>

// my headers
#include "Lexer.hpp"
#include "Token.hpp"
#include "LexerError.hpp"

Lexer::Lexer(const std::string& json_data) : json {json_data}  
{}

std::size_t Lexer::get_position()
{
    return position;
}

Token Lexer::nextToken()
{
    skipWhiteSpace();

    std::optional<char> curr_char = peek();
    if ( ! curr_char.has_value() )
    {
        Token token {TokenType::EndOfFile, ""};
        return token;
    }
    
    Token token {}; 
    switch( curr_char.value() )
    {
        case '{':
            token.type = TokenType::LeftBrace;
            token.value = std::string(1, curr_char.value());
             ++position;
            break;
            
        case '}':
            token.type = TokenType::RightBrace;
            token.value = std::string(1, curr_char.value());
             ++position;
            break;
        
        case '[':
            token.type = TokenType::LeftBracket;
            token.value = std::string(1, curr_char.value());
             ++position;
            break;
        
        case ']':
            token.type = TokenType::RightBracket;
            token.value = std::string(1, curr_char.value());
             ++position;
            break;
        
        case ':':
            
            token.type = TokenType::Colon;
            token.value = std::string(1, curr_char.value());
             ++position;
            break;

        case ',':
            token.type = TokenType::Comma;
            token.value = std::string(1, curr_char.value());
             ++position;
            break;

        case '"':
            token = process_string();
            break;
        
        default:
            token = process_value(curr_char.value());
    }
   
    return token;
}

Token Lexer::process_string()
{
    // get string token
    std::string str_token = "";
    std::optional<char> c = peek();

    if ( ! c.has_value() || c.value() != '"')
    {
        throw LexerError{"Missing opening quote for STRING token. ", position};     
    }

    while( ! end_of_json_string() )
    {
        str_token.push_back( c.value() );
        ++position;   
        c = peek();
        if ( c.has_value() && c.value() == '"' )
        {
            str_token.push_back( c.value() );
            ++position;
            break;   
        }
    }  
    // validates string token 
    // validates closing ' " ' in string token
    if ( str_token[ str_token.size() - 1 ] != '"' )
    {
        throw LexerError{"Missing closing quote for STRING token.", position}; 
    }

    static const std::regex string_token_pattern
        {
            R"("(?:[^"\\\x00-\x1F]|\\(?:["\\/bfnrt]|u[0-9a-fA-F]{4}))*")"
        };
    bool is_valid_str_token = std::regex_match(str_token, string_token_pattern);
    if ( is_valid_str_token )
    {
        Token token {TokenType::String, str_token};
        return token;
    }
    throw LexerError{"STRING token is invalid.", position};
}

Token Lexer::process_value(std::optional<char> start_char)
{
    if ( is_number_digit(start_char) )
    { 
        return process_number(); 
    }
    return process_keyword(); 
}

Token Lexer::process_keyword()
{
    // accumulate valid keyword tokens
    std::string keyword_token_str = "";
    std::optional<char> curr_char = peek();
    while ( ! end_of_json_string() && ! is_value_boundary(curr_char) )
    {
        keyword_token_str.push_back(curr_char.value());
        ++position;
        curr_char = peek();
    }
    // validate keyword string
    if (keyword_token_str == "null")
    {
        Token token {TokenType::Null, keyword_token_str};
        return token;

    }
    if( keyword_token_str == "true")
    {
        Token token {TokenType::True, keyword_token_str};
        return token;
    } 
    if (keyword_token_str == "false")
    {
        Token token {TokenType::False, keyword_token_str};
        return token;
    }
    throw LexerError{"Invalid KEYWORD Token.", position};
}

Token Lexer::process_number()
{
    // accumulate valid chars from number token
    std::string number = "";
    std::optional<char> curr_char = peek();
    
    while ( ! end_of_json_string() && ! is_value_boundary(curr_char) )
    {
        number.push_back(curr_char.value());
        ++position;
        curr_char = peek();
    }

    // validate number token
     static const std::regex json_number_pattern
        {
            R"(-?(0|[1-9][0-9]*)(\.[0-9]+)?([eE][+-]?[0-9]+)?)"
        };

    bool valid = std::regex_match(number, json_number_pattern);
    if (valid)
    {
        Token token {TokenType::Number, number};
        return token;
    }
    throw LexerError {"Invalid NUMBER token.", position};
}

bool Lexer::is_value_boundary(std::optional<char> curr_char)
{   
    if ( curr_char.has_value() )
    {
        char c = curr_char.value();
        if (c == SPACE || c == TAB || 
            c == NEWLINE || c == CARRIAGE_RETURN || c == ']' || c == '}' || c == ',')
            {
                return true;
            }
            return false;
    }
    return false;
}

bool Lexer::is_number_digit(std::optional<char> curr_char)
{
    if (curr_char.has_value())
    {
        char c = curr_char.value();
        if ( c == '.' || c == '-' || c == 'e' || c == 'E' )
        { 
            return true; 
        }
        else
        {
            int digit = c - '0';
            return (digit >= 0 && digit <= 9);
        }
    }
    return false;
}

bool Lexer::is_keyword_digit(std::optional<char> curr_char)
{
    if (curr_char.has_value())
    {
        char c = curr_char.value();
        switch(c)
        {
            case 'a':
            case 'e':
            case 'f':
            case 'l':
            case 'n':
            case 'r':
            case 's':
            case 't':
            case 'u':
                return true;
            default:
                return false;
        }
    }
    return false;
}

void Lexer::skipWhiteSpace()
{
    // continue advancing inside the string as long as whitespace is encountered
    std::optional<char> curr_char = peek();
    while ( curr_char == SPACE || curr_char == TAB || curr_char == NEWLINE || curr_char == CARRIAGE_RETURN )
    {
        ++position;
        curr_char = json[position];
    }
}

std::optional<char> Lexer::peek() const
{
    std::optional<char> currChar;

    if ( ! end_of_json_string() )
    {
        return currChar = json[position];
    }
    return std::nullopt;
}

bool Lexer::end_of_json_string() const
{
    if (position >= json.size())
    {
        return true;
    }
    return false;
}
