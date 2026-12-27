#pragma once
#include <map>
#include <string>
#include <variant>
#include <stdint.h>

class Preferences {
public:
    using Value = std::variant<double, uint32_t, bool>;
    inline static std::map<std::string, Value> data;
    inline static bool fail = false;
    bool begin(const char*, bool) { return !fail; }
    void end() {}
    double getDouble(const char* key, double fallback) { return get(key, fallback); }
    uint32_t getUInt(const char* key, uint32_t fallback) { return get(key, fallback); }
    bool getBool(const char* key, bool fallback) { return get(key, fallback); }
    size_t putDouble(const char* key, double value) { return put(key, value); }
    size_t putUInt(const char* key, uint32_t value) { return put(key, value); }
    size_t putBool(const char* key, bool value) { return put(key, value); }
private:
    template <class T> T get(const char* key, T fallback) {
        auto it = data.find(key);
        if (it == data.end()) return fallback;
        const T* value = std::get_if<T>(&it->second);
        return value ? *value : fallback;
    }
    template <class T> size_t put(const char* key, T value) {
        if (fail) return 0;
        data[key] = value;
        return sizeof(T);
    }
};
