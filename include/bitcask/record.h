#pragma once

#include <cstdint>
#include <string>

class Record {
    public:
        Record(const string& key, const string& value);
        ~Record();

        std::string encode() const;
        static Record decode(const std::string& data);
    private:
        std::string key;
        std::string value;
        std::uint32_t crc;
        std::uint32_t timestamp;
        std::uint32_t key_size;
        std::uint32_t value_size;
};
