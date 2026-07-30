#pragma once

#include <map>
#include <unordered_map>
#include <mutex>
#include <string>
#include <boost/asio.hpp>
#include <utility>

class Table {
public:
    using table_t = std::map<int, std::string>;
    void insert(int id, const std::string& name);
    void clear();
    const table_t& get() const;
private:
    table_t data_;
};

class Database {
public:
    using db_t = std::unordered_map<std::string, Table>;
    using result_t = std::pair<std::string, bool>;
    result_t insert(const std::string& table, int id, const std::string& name);
    result_t add_table(const std::string& name);
    result_t truncate(const std::string& table);
    const db_t& get_tables() const;

private:
    mutable std::mutex mutex_;
    db_t tables_;
};