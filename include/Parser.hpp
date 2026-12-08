#pragma once

// cpp headers
#include <string>
#include <map>

// my headers
#include "Lexer.hpp"
#include "Token.hpp"
#include "JsonValue.hpp"

class Parser
{
    public:
        using Object = std::map<std::string, JsonValue>;
        using Value  = std::variant
                            <
                            std::nullptr_t, std::map<std::string, JsonValue>, 
                            std::string, double, bool
                            >; 

        Parser(const std::string json_data);
        JsonValue Parse();

        const Object& get_root() const;
        
    private:
        Lexer lexer;
        Object root;

        JsonValue parse_value (const Token& value_token);
        JsonValue parse_object(const Token& start_token);
        JsonValue parse_array (const Token& start_token);

        void parse_pair(Token& token, std::string& key, JsonValue& curr_value);
};