#pragma once
#include "../../libs/json/json.hpp"

using json = nlohmann::json;

inline bool has_int(const json& j, const char* key) {
    return j.contains(key) && j.at(key).is_number_integer();
}
inline bool has_bool(const json& j, const char* key) {
    return j.contains(key) && j.at(key).is_boolean();
}
inline bool has_string(const json& j, const char* key) {
    return j.contains(key) && j.at(key).is_string();
}
inline bool has_object(const json& j, const char* key) {
    return j.contains(key) && j.at(key).is_object();
}