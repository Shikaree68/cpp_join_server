#pragma once

#include <boost/asio/io_context.hpp>
#include <boost/asio.hpp>
#include <boost/system/error_code.hpp>
#include <memory>

#include "database/database.h"
#include "database/session.h"

using boost::asio::ip::tcp;
class Server {
public:
    Server(boost::asio::io_context& io_context, short port) :
        acceptor_(io_context, tcp::endpoint(tcp::v4(), port)),
        db_(std::make_shared<Database>()) {
            do_accept();
    }

private:
    tcp::acceptor acceptor_;
    std::shared_ptr<Database> db_;

private:
    void do_accept() {
        acceptor_.async_accept(
            [this](boost::system::error_code ec, tcp::socket socket) {
                if (!ec) {
                    std::make_shared<Session>(std::move(socket), db_)->start();
                }
                do_accept();
            }
        );
    }
};