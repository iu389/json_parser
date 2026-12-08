#pragma once

// cpp headers
#include <string>
#include <optional>

// my headers
#include "Token.hpp"

class Lexer
{
    public:
        Lexer(const std::string& json_data);
        
        std::size_t get_position();
        
        Token nextToken();
        bool end_of_json_string() const;
        std::optional<char>  peek() const;
        
    private:
        static constexpr char SPACE = ' ';
        static constexpr char TAB = '\t';
        static constexpr char NEWLINE = '\n';
        static constexpr char CARRIAGE_RETURN = '\r';

        std::size_t position = 0;
        std::string json;

        void skipWhiteSpace();
       
        
        Token process_string();
        Token process_value(std::optional<char> curr_char);
        Token process_number();
        Token process_keyword();
        bool is_value_boundary(std::optional<char> curr_char);
        bool is_number_digit(std::optional<char> curr_char);
        bool is_keyword_digit(std::optional<char> curr_char);
};