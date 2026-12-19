#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <iostream>

int main(int argc, char* argv[]) {
    const char* server = "172.16.40.1";
    int port = 13;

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

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        std::perror("socket");
        return 1;
    }

   
    timeval tv{};
    tv.tv_sec = 5;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (inet_pton(AF_INET, server, &addr.sin_addr) != 1) {
        std::cerr << "Неверный адрес: " << server << "\n";
        close(sock);
        return 1;
    }

   
    const char request[] = "\n";
    if (sendto(sock, request, 1, 0, reinterpret_cast<sockaddr*>(&addr),
               sizeof(addr)) < 0) {
        std::perror("sendto");
        close(sock);
        return 1;
    }

    char buf[512];
    ssize_t n = recvfrom(sock, buf, sizeof(buf) - 1, 0, nullptr, nullptr);
    if (n < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK)
            std::cerr << "Тайм-аут: сервер не ответил\n";
        else
            std::perror("recvfrom");
        close(sock);
        return 1;
    }
    buf[n] = '\0';
    std::cout << buf;
    if (n > 0 && buf[n - 1] != '\n') std::cout << "\n";

    close(sock);
    return 0;
}
