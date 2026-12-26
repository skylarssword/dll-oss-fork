#pragma once

// Replacement without the rift library. {value} and color tags still work;
// expressions such as {colorRange(...)} or {if(...)} are left as typed.

#include <cmath>
#include <initializer_list>
#include <sstream>
#include <string>

namespace ExpressionFormat {

    inline void initialize() {}

    inline bool hasExpressions(const std::string& text) {
        return text.find('{') != std::string::npos;
    }

    inline std::string format(const std::string& formatString, double value, const std::string& stringValue = "") {
        std::string replacement = stringValue;
        if (replacement.empty()) {
            std::ostringstream oss;
            if (std::isfinite(value) && value == std::floor(value) && std::fabs(value) < 1e15)
                oss << static_cast<long long>(value);
            else
                oss << value;
            replacement = oss.str();
        }

        std::string result = formatString;
        for (const char* token : {"{value}", "{v}", "{val}", "{VALUE}", "{Value}"}) {
            const std::string key = token;
            for (size_t pos = result.find(key); pos != std::string::npos; pos = result.find(key, pos + replacement.size()))
                result.replace(pos, key.size(), replacement);
        }
        return result;
    }

} // namespace ExpressionFormat
