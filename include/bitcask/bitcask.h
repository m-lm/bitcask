#pragma once

#include "bitcask/index.h"
#include "bitcask/record.h"
#include <string>
#include <unordered_map>

class Bitcask {
    public:
        Bitcask(const std::string& db_path);

        void put(const std::string& key, const std::string& value);
        std::string get(const std::string& key);
        void del(const std::string& key);
    private:
        std::string db_path_;
        Index index_;
};
