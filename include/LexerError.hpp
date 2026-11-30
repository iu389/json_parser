#pragma once

// cpp headers
#include <string>
#include <cstddef>
#include <stdexcept>

// my headers


class LexerError : public std::runtime_error
{
    public:
        LexerError(const std::string& message, std::size_t offset_byte) 
                    : runtime_error(message), byte_offset_(offset_byte)
                    {}
        
        std::size_t get_byte_offset() const noexcept
        {
            return byte_offset_;
        }

    private:
        std::size_t byte_offset_;

};