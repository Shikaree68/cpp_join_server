#pragma once

#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/read_until.hpp>
#include <boost/asio/streambuf.hpp>
#include <boost/asio/write.hpp>
#include <boost/system/error_code.hpp>
#include <memory>
#include <boost/asio.hpp>
#include "database.h"

using boost::asio::ip::tcp;

class Session : public std::enable_shared_from_this<Session> {
public:
    Session(tcp::socket socket, std::shared_ptr<Database> db) :
        socket_(std::move(socket)),
        db_(db) {};
    void start() {
        read_command();
    }

private:
    tcp::socket socket_;
    boost::asio::streambuf buffer_;
    std::shared_ptr<Database> db_;

private:
    void read_command();
    void process_command(const std::string& line);
    void send_response(const std::string& response);
};