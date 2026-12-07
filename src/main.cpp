#include <iostream>
#include <cerrno>
#include <cstring>
#include <thread>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/socket.h>
#include "../include/concurrency/thread_pool.HPP"
// this will handle the communication of clients to server in seperate threads
void handle_client(int client_fd)
{
    while (true)
    {
        // Receiving and sending data
        char buffer[1024]; // Temporary storage

        // I/0 Blocking and epoll
        //  auto flags = fcntl();

        // Receive data using recv()
        ssize_t bytes_recevied = recv(client_fd, buffer, sizeof(buffer), 0);
        if (bytes_recevied == 0)
        {
            std::cout << "Client Disconnected.\n";
            break;
        }

        if (bytes_recevied == -1)
        {
            if (errno == EINTR)
            {
                continue;
            }
            std::perror("recv");
            break;
        }

        // Send the data
        ssize_t total_sent = 0;
        while (total_sent < bytes_recevied)
        {
            ssize_t bytes_sent = send(client_fd, total_sent + buffer, bytes_recevied - total_sent, MSG_NOSIGNAL);
            if (bytes_sent == -1)
            {
                if (errno == EINTR)
                {
                    continue;
                }

                perror("send");
                break;
            }

            if (bytes_sent == 0)
            {
                std::cerr << "Send made no progress\n";
                break;
            }
            total_sent += bytes_sent;
        }
    }
    close(client_fd);
}

int main()
{

    // Create TCP socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1)
    {
        perror("Socket");
        return 1;
    }

    // Configure TCP server Options using setsocketopt()
    int opt = 1;
    if (setsockopt(
            server_fd,
            SOL_SOCKET,
            SO_REUSEADDR,
            &opt,
            sizeof(opt)) == -1)
    {
        perror("socketopt");
        close(server_fd);
        return 1;
    }

    // IPV4 address strucutre
    sockaddr_in server_address{};
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(9000);

    // Bind the socket
    if (bind(server_fd, reinterpret_cast<sockaddr *>(&server_address), sizeof(server_address)) == -1)
    {
        perror("bind");
        close(server_fd);
        return 1;
    }

    // start listening
    if (listen(server_fd, 128) == -1)
    {
        perror("listen");
        close(server_fd);
        return 1;
    }
    ThreadPool pool(4);
    while (true)
    {
        
        // Accept a client
        sockaddr client_address{};
        socklen_t client_length = sizeof(client_address);
        int client_fd = accept(server_fd, reinterpret_cast<sockaddr *>(&client_address), &client_length);
        std::cout << "New client. Active: " << pool.activeCount() << "\n";
        if (client_fd == -1)
        {
            perror("accept");
            close(server_fd);
            return 1;
        }

        pool.enqueue([client_fd]
                     { handle_client(client_fd); });
        std::cout<<"Client connected :"<<&client_address<<'\n';
        
    }
}
