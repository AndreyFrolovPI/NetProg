#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    const char* server = "172.16.40.1";
    int port = 7;

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "-s") == 0 && i + 1 < argc) {
            server = argv[++i];
        } else if (std::strcmp(argv[i], "-p") == 0 && i + 1 < argc) {
            port = std::atoi(argv[++i]);
        } else {
            std::cerr << "Использование: " << argv[0]
                      << " [-s адрес] [-p порт]\n";
            return 1;
        }
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        std::perror("socket");
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (inet_pton(AF_INET, server, &addr.sin_addr) != 1) {
        std::cerr << "Неверный адрес: " << server << "\n";
        close(sock);
        return 1;
    }

    if (connect(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::perror("connect");
        close(sock);
        return 1;
    }
    std::cout << "Соединение установлено. Вводите строки (Ctrl+D - выход).\n";

    std::string line;
    while (std::getline(std::cin, line)) {
        line += '\n';

        // Отправляем всю строку (send может отправить не всё за раз)
        size_t sent = 0;
        while (sent < line.size()) {
            ssize_t n = send(sock, line.data() + sent, line.size() - sent, 0);
            if (n < 0) {
                std::perror("send");
                close(sock);
                return 1;
            }
            sent += n;
        }

       
        std::string reply;
        char buf[1024];
        while (reply.size() < line.size()) {
            ssize_t n = recv(sock, buf, sizeof(buf), 0);
            if (n < 0) {
                std::perror("recv");
                close(sock);
                return 1;
            }
            if (n == 0) {
                std::cerr << "Сервер закрыл соединение\n";
                close(sock);
                return 1;
            }
            reply.append(buf, n);
        }
        std::cout << "Ответ: " << reply;
    }

    close(sock);
    return 0;
}
