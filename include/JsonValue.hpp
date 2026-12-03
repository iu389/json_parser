#pragma once 

// cpp headers
#include <variant>
#include <string>

// my headers


class JsonValue
{
    public:
        JsonValue(std::variant<std::string, double, bool, std::nullptr_t> val) 
            : value {val}
        {
            
        }

        const std::variant<std::string, double, bool, std::nullptr_t>& get_value() const
        {
            return value;
        }


    private:
        std::variant<std::string, double, bool, std::nullptr_t> value;

};