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
        // public interface
        Parser(const std::string json_data);
        const JsonValue& getRoot() const;
        void Parse();
        void printJson() const;     
        
    private:
        Lexer lexer;
        JsonValue root_;

        void printObject (const JsonValue::Storage& object_store) const;
        void printArray  (const JsonValue::Storage& array_store)  const;
        void printValue  (const JsonValue::Storage& value_store)  const;

        JsonValue parse_value  (const Token& value_token);
        JsonValue parse_object (const Token& start_token);
        JsonValue parse_array  (const Token& start_token);

        void parse_pair (Token& token, std::string& key, JsonValue& curr_value);
};