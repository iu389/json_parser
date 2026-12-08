// cpp headers
#include <string>
#include <iostream>
#include <variant>

// my headers
#include "Parser.hpp"
#include "Lexer.hpp"
#include "Token.hpp"
#include "JsonValue.hpp"
#include "ParserError.hpp"

Parser::Parser(const std::string json_data) 
    : lexer {json_data}, root {}
{}

JsonValue Parser::Parse()
{
    Token token = lexer.nextToken();
    // if '{':
    if (token.type == TokenType::LeftBrace)
    {
        return parse_object(token);
    }
    // if '[':
    if (token.type == TokenType::LeftBracket)
    {
        return parse_array(token);
    }
    // if neither '{' nor ']'
    return parse_value(token);
}

const Parser::Object& Parser::get_root() const
{ 
    return root; 
}

JsonValue Parser::parse_value (const Token& value_token)
{
    JsonValue::Storage val {};

    switch (value_token.type)
    {
        case TokenType::String:
            val = value_token.value;
            break;
        case TokenType::True:
            val = true;
            break;
        case TokenType::False:
            val = false;
            break;
        case TokenType::Null:
            val = nullptr;
            break;
        case TokenType::Number:
            val = std::stod(value_token.value);
            break;
        default:
            // throw error   
            break;  
    }
    
    JsonValue json_value { val };
    return json_value;
}

JsonValue Parser::parse_object(const Token& start_token)
{
    // error case
    if ( start_token.type != TokenType::LeftBrace )
    {
         // throw error
    }   
    
    Token curr_token = lexer.nextToken();    

    if (curr_token.type == TokenType::RightBrace)
    {
        JsonValue root { Parser::Object {} };
        return root;
    }

    // parse the object
    std::map<std::string, JsonValue> obj {};
    std::string curr_key   {};
    JsonValue   curr_value {};

    while ( ! lexer.end_of_json_string() && curr_token.type != TokenType::RightBrace )
    {
        parse_pair(curr_token, curr_key, curr_value);
        auto [iter, inserted] = obj.emplace(curr_key, curr_value);
        if (! inserted)
        {
            // throw parser error - duplicate key found
        }
    }

    // final error cases (object wasn't terminated with '}' properly)
    if ( curr_token.type != TokenType::RightBrace )
    {
        // throw error 
    }
    JsonValue::Storage value { obj };
    JsonValue root { value };
    return root;
}


void Parser::parse_pair(Token& token, std::string& key, JsonValue& curr_value)
{
    if ( token.type != TokenType::String )
    {
        // throw error 
    }

    key = token.value;

    token = lexer.nextToken(); 
    if (token.type != TokenType::Colon)
    {
        // throw error 
    }
    token = lexer.nextToken();
    
    if (token.type == TokenType::LeftBrace)
    {
        curr_value = parse_object(token);
        return;
    }

    if (token.type == TokenType::LeftBracket)
    {
        curr_value = parse_array(token);
        return;
    }
    curr_value = parse_value(token);

    token = lexer.nextToken();
    if (token.type == TokenType::Comma)
    {
        token = lexer.nextToken();
        return;
    }
    if (token.type == TokenType::RightBrace)
    {
        return;
    }
    // throw error
}


JsonValue Parser::parse_array (const Token& start_token)
{
    if (start_token.type != TokenType::LeftBracket)
    {
        // throw error 
    }

    JsonValue curr_array_value {};
    std::vector<JsonValue> json_array_vector {}; 
    
    Token curr_token = lexer.nextToken();
    while ( ! lexer.end_of_json_string() && curr_token.type != TokenType::RightBracket )
    {
        // validate curr_token
        switch ( curr_token.type )
        {
            case TokenType::LeftBrace:
                curr_array_value = parse_object(curr_token);
                break;
            case TokenType::LeftBracket:
                curr_array_value = parse_array(curr_token);
                break;
            default:
                curr_array_value = parse_value(curr_token);
        }
        json_array_vector.push_back( curr_array_value );
        // get next token and validate it
        curr_token = lexer.nextToken();
        if (curr_token.type == TokenType::Comma)
        {
            curr_token = lexer.nextToken();
            continue;
        }
        else if ( curr_token.type == TokenType::RightBracket )
        { 
            continue; 
        }            
        else
        {
            // throw error 
        }
    }
    JsonValue::Storage store { json_array_vector };
    JsonValue json_array { store };
    return json_array;
}



