#ifndef CACHE_HPP
#define CACHE_HPP

#include <unordered_map>
#include <list>
#include <string>
#include <utility>

using namespace std;

class LRUCache {
private:
    size_t capacity;
    list<pair<string, string>> cacheList;
    unordered_map<string, list<pair<string, string>>::iterator> cacheMap;
    mutex cacheMutex;

public:
    LRUCache(size_t cap) : capacity(cap) {}

    string get(const string& key) {
        lock_guard<mutex> lock(cacheMutex);
        auto it = cacheMap.find(key);
        if (it == cacheMap.end()) {
            return "";
        }
        cacheList.splice(cacheList.begin(), cacheList, it->second);
        return it->second->second;
    }

    void set(const string& key, const string& value) {
        lock_guard<mutex> lock(cacheMutex);
        auto it = cacheMap.find(key);
        if (it != cacheMap.end()) {
            it->second->second = value;
            cacheList.splice(cacheList.begin(), cacheList, it->second);
            return;
        }

        if (cacheList.size() >= capacity) {
            string oldestKey = cacheList.back().first;
            cacheMap.erase(oldestKey);
            cacheList.pop_back();
        }

        cacheList.push_front({key, value});
        cacheMap[key] = cacheList.begin();
    }

    bool del(const string& key) {
        lock_guard<mutex> lock(cacheMutex);
        auto it = cacheMap.find(key);
        if (it == cacheMap.end()) {
            return false;
        }
        cacheList.erase(it->second);
        cacheMap.erase(it);
        return true;
    }
};

#endif