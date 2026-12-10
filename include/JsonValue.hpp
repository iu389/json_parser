#pragma once 

// cpp headers
#include <variant>
#include <vector>
#include <string>

// my headers


class JsonValue
{

    public:
        using JsonObject = std::map<std::string, JsonValue>;
        using JsonArray  = std::vector<JsonValue>;
        using Storage    = std::variant
                            <
                                std::nullptr_t, std::string, double, 
                                bool, JsonObject, JsonArray
                            >;  

        JsonValue() : value_{}
        {}

        JsonValue(Storage val) 
            : value_ {val}
        {}

        const Storage& get_value() const
        {
            return value_;
        }

       

    private:
        Storage value_;
};