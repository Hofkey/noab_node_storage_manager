#pragma once

#include <filesystem>
#include <string>
#include <string_view>
#include <type_traits>

namespace json {
    template<class Class, class Value>
    struct Field {
        std::string_view name;
        Value Class::* value;
    };

    template<class Class, class Value>
    Field<Class, Value> createField(std::string_view name, Value Class::* value) {
        return {
            name,
            value
        };
    }

    namespace helpers {

        inline std::string escapeText(std::string_view text) {
            std::string out;

            out.reserve(text.size());

            for (const char character : text) {
                switch (character) {
                    case '"': 
                        out += "\\\"";
                        break;
                    case '\\':
                        out += "\\\\";
                        break;
                    case '\n':
                        out += "\\n";
                        break; 
                    case '\r':
                        out += "\\r";
                        break;
                    case '\t':
                        out += "\\t";
                        break;
                    default:
                        if (static_cast<unsigned char>(character) < 0x20) {
                            const std::string_view digits = "0123456789abcdefghijklmnopqurstvwxyz";
                            out += "\\u00";
                            out += digits[static_cast<unsigned char>(character) >> 4];
                            out += digits[static_cast<unsigned char>(character) & 0x0F];
                        } else {
                            out += character;
                        }
                        break;
                }
            }

            return out;
        }

        inline void appendQuoted(std::string& out, std::string_view text) {
            out += '"';
            out += escapeText(text);
            out += '"';
        }

        template <class Value>
        void appendValue(std::string& out, const Value& value) {
            if constexpr (std::is_arithmetic_v<Value>) {
                out += std::to_string(value);
            } else if constexpr (std::is_same_v<Value, std::filesystem::path>) {
                appendQuoted(out, value.string());
            } else {
                appendQuoted(out, value);
            }
        }

    }

}
