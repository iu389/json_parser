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

        JsonValue() : value {}
        {}

        JsonValue(Storage val) 
            : value {val}
        {}

        const Storage& get_value() const
        {
            return value;
        }

    private:
        Storage value;
};