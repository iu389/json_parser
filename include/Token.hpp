#pragma once

#include <string>

enum class TokenType {
    // Structural tokens
    LeftBrace,      // {
    RightBrace,     // }
    LeftBracket,    // [
    RightBracket,   // ]
    Colon,          // :
    Comma,          // ,

    // Value tokens
    String,
    Number,
    True,
    False,
    Null,

    // Special token(s)
    EndOfFile,
    Error
};

struct Token
{
    TokenType type;
    std::string value;
    
};