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
    : lexer {json_data}, root_ {}
{}

const JsonValue& Parser::getRoot() const{
    return root_;
}

void Parser::printJson() const
{
    // test if a .json file was parsed first
    if ( lexer.end_of_json_string() )
    {
        std::cout << "\nNO .json FILE WAS PARSED" << std::endl;
    }

    const JsonValue::Storage& store = root_.get_value();
    // if store contains std::map<std::string, JsonValue>
    if ( std::holds_alternative< std::map<std::string, JsonValue> >(store) )
    {
        std::map<std::string, JsonValue> json_object = std::get<std::map<std::string, JsonValue>>(store);
        if ( json_object.empty() )
        {
            std::cout << std::endl << "{}" << std::endl;
            return;
        }
        // print contents of json_object
        return;
              
    }
    // if store contains std::vector<JsonValues> i.e. a json array
    if ( std::holds_alternative< std::vector<JsonValue> >(store) )
    {
        std::vector<JsonValue> json_array = std::get<std::vector<JsonValue>>(store);
        // if json array is empty - print "[]"
        if (json_array.empty())
        {
            std::cout << std::endl << "[]" << std::endl;
            return;
        }
        return;
    }
    // if store contains std::string
    if ( std::holds_alternative< std::string >(store) )
    {
        std::cout << std::endl << std::get<double>(store) << std::endl;
        return;
    }
    // else if store contains std::double
    if ( std::holds_alternative< double >(store) )
    {
        std::cout << std::endl << std::get<double>(store) << std::endl;
        return;
    }
    // else if store contains std::bool
    if ( std::holds_alternative< bool >(store) )
    {
        bool json_bool = std::get<bool>(store);
        if (json_bool)
        {
            std::cout << "\ntrue" << std::endl;
            return;
        }
        std::cout << "\nfalse" << std::endl;
        return;
    }
    // else store contains std::nullptr_t
    if ( std::holds_alternative< std::nullptr_t >(store) )
    {
        std::cout << "\nnull" << std::endl;
    }    
}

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
            try 
            {
                val = std::stod(value_token.value);
            }
            catch (std::invalid_argument)
            {
                std::cout << "unable to convert string to double"         << "\n";
                std::cout << "INVALID NUMBER TOKEN:" << value_token.value << "\n";
            }
            break;
        default:
            throw ParserError( "Invalid VALUE token. Expected STRING, TRUE, FALSE, NULL, or NUMBER.", 
                               lexer.get_position() ); 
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
         throw ParserError( "Expected '{' at the start of json object.", lexer.get_position() ); 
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
            throw ParserError( "Parser Error - Duplicate key found in json document: "+curr_key , lexer.get_position() ); 
        }
    }

    // final error cases (object wasn't terminated with '}' properly)
    if ( curr_token.type != TokenType::RightBrace )
    {
        throw ParserError( "Parser Error - Expected '}' at the end of JSON object.", lexer.get_position() ); 
    }
    JsonValue::Storage value { obj };
    JsonValue root { value };
    return root;
}


void Parser::parse_pair(Token& token, std::string& key, JsonValue& curr_value)
{
    if ( token.type != TokenType::String )
    {
        throw ParserError( "Expected STRING token for JSON object key.", lexer.get_position() ); 
    }

    key = token.value;

    token = lexer.nextToken(); 
    if (token.type != TokenType::Colon)
    {
        throw ParserError( "Parser Error - Expected ':' after JSON key.", lexer.get_position() );  
    }

    token = lexer.nextToken();
    
    if (token.type == TokenType::LeftBrace)
    {
        curr_value = parse_object(token);
    }

    else if (token.type == TokenType::LeftBracket)
    {
        curr_value = parse_array(token);
    }
    else
    {
        curr_value = parse_value(token);
    }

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
    throw ParserError( "Expected ',' or '}' after JSON object key-value pair.", lexer.get_position() ); 
}


JsonValue Parser::parse_array (const Token& start_token)
{
    if (start_token.type != TokenType::LeftBracket)
    {
        throw ParserError( "Expected '[' at the start of JSON Array.", lexer.get_position() ); 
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
        
        // get next token past the comma and validate it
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
            throw ParserError( "Expected ',' or ']' after Json Array value", lexer.get_position() );
        }
    }

    JsonValue::Storage store { json_array_vector };
    JsonValue json_array { store };
    return json_array;
}



