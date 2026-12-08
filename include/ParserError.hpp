#pragma once

// cpp headers
#include <string>
#include <stdexcept>

// my headers




class ParserError : public std::runtime_error 
{
    public:
        ParserError(std::string message, std::size_t offset) 
            : runtime_error(message), byte_offset_(offset)
        {}

        std::size_t get_byte_offset() const noexcept
        {
            return byte_offset_;
        }

    private:
        std::size_t byte_offset_;


};