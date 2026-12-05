#include "database.h"
#include <utility>

using namespace std::string_literals;

void Table::insert(int id, const std::string& name) {
    data_[id] = name;
}
void Table::clear() {
    data_.clear();
}
const Table::table_t& Table::get() const {
    return data_;
}

Database::result_t Database::insert(const std::string& table, int id, const std::string& name) {
    std::lock_guard lock(mutex_);
    if (!tables_.contains(table)) {
        return std::make_pair("No such table: "s + table + "."s, false);
    }
    tables_.at(table).insert(id, name);
    return std::make_pair("OK."s, true);
} 
Database::result_t Database::add_table(const std::string& name) {
    std::lock_guard lock(mutex_);
    result_t result { std::make_pair(std::string(),tables_.insert({name, Table()}).second)};
    result.first = result.second ? "Table "s + name + " added."s : "Table "s + name + " already exists."s;
    return  result;
}
Database::result_t Database::truncate(const std::string& table) {
    std::lock_guard lock(mutex_);
    if (tables_.contains(table)) {
        tables_.at(table).clear();
        return std::make_pair("Table "s + table + " truncated."s, true);
    }
    return std::make_pair("Table "s + table + " does not exist."s, false);
}
const Database::db_t& Database::get_tables() const {
    std::lock_guard lock(mutex_);
    return tables_;
}