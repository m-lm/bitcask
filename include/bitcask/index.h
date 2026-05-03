#pragma once

#include <string>
#include <unordered_map>

class Index {
    public:
        Index();

        void put(const std::string& key, const std::string& value);
        std::string get(const std::string& key);
        void del(const std::string& key);
    private:
        std::unordered_map<std::string, std::string> keydir;
};
