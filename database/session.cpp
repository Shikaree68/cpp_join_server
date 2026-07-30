#include "session.h"

using namespace std::string_literals;

    void Session::read_command() {
        auto self(shared_from_this());
        boost::asio::async_read_until(socket_, buffer_, '\n',
        [this, self](boost::system::error_code ec, std::size_t length) {
            if (!ec) {
                std::istream is(&buffer_);
                std::string line;
                std::getline(is, line);
                if(!line.empty() && line.back() == '\r') {
                    line.pop_back();
                }
                process_command(line);
            }
        });
    }
    void Session::process_command(const std::string& line) {
        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;
        if (cmd == "CREATE"s) {
            if(std::string table; iss >> table) {
                auto result {db_->add_table(table)};
                send_response(result.first + '\n');
            } else {
                send_response("ERR invalid arguments\n"s);
            }
        }
        else if (cmd == "INSERT"s) {
            std::string table, name;
            int id;
            if (iss >> table >> id >> name) {
                auto result {db_->insert(table, id, name)};
                send_response(result.first + '\n');
            }
            else {
                send_response("ERR invalid arguments\n"s);
            }
        }
        else if (cmd == "TRUNCATE"s) {
            std::string table;
            if (iss >> table) {
                auto result {db_->truncate(table)};
                send_response(result.first + '\n');
            }
            else {
                send_response("ERR invalid arguments\n"s);
            }
        }
        else if (cmd == "INTERSECTION"s) {
            auto tables {db_->get_tables()};
            std::ostringstream oss;            
            if (std::string t1_name, t2_name; iss >> t1_name >> t2_name) {
                if (!tables.contains(t1_name)) {
                    send_response("ERR no such table: "s  +  t1_name + '\n');
                } else if (!tables.contains(t2_name)) {
                    send_response("ERR no such table: "s  +  t2_name + '\n');
                }
                else {
                    const auto& t1 {tables.at(t1_name).get()};
                    const auto& t2 {tables.at(t2_name).get()};
                    for (const auto& [id, name] : t1) {
                        auto it {t2.find(id)};
                        if (it != t2.end()) {
                            oss << id << ',' << name << ',' << it->second << '\n';
                        }
                    }
                    oss << "OK\n"s;
                    send_response(oss.str());                    
                }
            }
            else {
                send_response("ERR invalid arguments\n"s);
            }
        }
        else if (cmd == "SYMMETRIC_DIFFERENCE"s) {
            auto tables {db_->get_tables()};
            std::ostringstream oss;            
            if (std::string t1_name, t2_name; iss >> t1_name >> t2_name) {
                if (!tables.contains(t1_name)) {
                    send_response("ERR no such table: "s  +  t1_name + '\n');
                } else if (!tables.contains(t2_name)) {
                    send_response("ERR no such table: "s  +  t2_name + '\n');
                }
                else {
                    const auto& t1 {tables.at(t1_name).get()};
                    const auto& t2 {tables.at(t2_name).get()};
                    auto t1_it {t1.begin()};
                    auto t2_it {t2.begin()};
                    while (t1_it != t1.end() || t2_it != t2.end()) {
                        bool t1_ok {t1_it != t1.end()};
                        bool t2_ok {t2_it != t2.end()};
                        if (t1_ok && (!t2_ok || t1_it->first < t2_it->first)) {
                            oss << t1_it->first << '|' << t1_it->second << "|\t|\n"s;
                            ++t1_it;
                        } else if (t2_ok && (!t1_ok || t2_it->first < t1_it->first)) {
                            oss << t2_it->first << "|\t|"s << t2_it->second << "|\n"s;
                            ++t2_it;
                        } else {
                            ++t1_it;
                            ++t2_it;
                        }
                    }
                    oss << "OK\n";
                    send_response(oss.str());
                }
            }
            else {
                send_response("ERR invalid arguments\n"s);
            }
        }
        else {
            send_response("ERR unknown command\n"s);
        }
    }
    void Session::send_response(const std::string& response) {
        auto self(shared_from_this());
        auto response_ptr { std::make_shared<std::string>(response) };
        boost::asio::async_write(socket_, boost::asio::buffer(*response_ptr),
    [this, self, response_ptr](boost::system::error_code ec, std::size_t ){
        if(!ec) {
            read_command();
        }
    });
    }