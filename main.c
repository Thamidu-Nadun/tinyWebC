#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <string.h>
#include <bits/getopt_core.h>
#include "utils/filehelper.c"

#define ROOT_DIR "./public"

int send_response(int clientfd, const int status_t, const char* status_msg, const char* content_t, const char* body) {

    char HEADER[256];
    snprintf(HEADER, sizeof(HEADER),
    "HTTP/1.1 %d %s\r\n",
    status_t, status_msg);

    size_t size_alloc = strlen(HEADER) + strlen(body) + 200;
    char* response = malloc(size_alloc);
    if (!response) {
        perror("malloc");
        return -1;
    }

    snprintf(response, size_alloc,
    "%s"
    "Content-Type: %s\r\n"
    "Content-Length: %zu\r\n"
    "Connection: close\r\n"
    "\r\n"
    "%s",
    HEADER, content_t, strlen(body), body);

    int sent_n = send(clientfd, response, strlen(response), 0);
    if (sent_n < 0) {
        perror("send");
        free(response);
        return -1;
    }
    free(response);
    return 0;
}

void serve_file(int clientfd, const char* path){
    size_t path_alloc = strlen(ROOT_DIR) + strlen(path) + 20;
    char* full_path = malloc(path_alloc);
    if (!full_path) {
        perror("malloc");
        send_response(clientfd, 500, "Internal Server Error", "text/plain", "Server error");
        return;
    }

    if (strcmp(path, "/") == 0) {
        snprintf(full_path, path_alloc, "%s/index.html", ROOT_DIR);
    } else {
        snprintf(full_path, path_alloc, "%s%s", ROOT_DIR, path);
    }

    FILE* file = fopen(full_path, "rb");
    if (!file) {
        perror("fopen");
        free(full_path);
        send_response(clientfd, 404, "Not Found", "text/plain", "File not found");
        return;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    // send header
    char header[256];
    const char* mime_type = get_mime_type(full_path); 
    int header_len = snprintf(header, sizeof(header),
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: %s\r\n"
    "Content-Length: %ld\r\n"
    "Connection: close\r\n"
    "\r\n",
    mime_type,
    file_size);
    send(clientfd, header, header_len, 0);

    char buffer[4096];
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        if (send(clientfd, buffer, bytesRead, 0) < 0) {
            perror("send");
            break;
        }
    }
    fclose(file);
    free(full_path);
    return;
}

int main(int argc, char* argv[]) {
    struct sockaddr_in srv;
    memset(&srv, 0, sizeof(srv));

    int opt;
    int port;
    while ((opt = getopt(argc, argv, "p:")) != -1)
    {
        switch (opt) {
            case 'p':
                port = atoi(optarg);
                break;
            default:
                fprintf(stderr, "Usage: %s [-p port]\n", argv[0]);
                return 1;
        }
    }
    
    if (port <= 0 || port > 65535) {
        fprintf(stderr, "Invalid port number: %d\n", port);
        exit(EXIT_FAILURE);
    }

    srv.sin_family = AF_INET;
    srv.sin_port = htons(port);
    srv.sin_addr.s_addr = INADDR_ANY;

    int sockfd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    if (bind(sockfd, (struct sockaddr*)&srv, sizeof(srv)) < 0) {
        perror("bind");
        return 1;
    }

    int listenfd = listen(sockfd, 5);
    if (listenfd < 0) {
        perror("listen");
        return 1;
    }

    printf("Server is listening on %s:%d\n", inet_ntoa(srv.sin_addr), ntohs(srv.sin_port));

    while (1){
        int clientfd = accept(sockfd, NULL, NULL);
        if (clientfd < 0) {
            perror("accept");
            continue;
        }
        if (fork() == 0){
            close(listenfd);

            char buffer[1024];
            ssize_t bytesRead = recv(clientfd, buffer, sizeof(buffer) - 1, 0);
            if (bytesRead < 0) {
                perror("recv");
                close(clientfd);
                exit(1);
            }
            buffer[bytesRead] = '\0';
            printf("Received request:\n%s\n", buffer);


            char method[16], path[256];
            sscanf(buffer, "%s %s", method, path);
            printf("Method: %s, Path: %s\n", method, path);
            if (strcmp(method, "GET") == 0) {
                serve_file(clientfd, path);
            } else {
                send_response(clientfd, 405, "Method Not Allowed", "text/plain", "Only GET method is supported");
            }

            close(clientfd);
            exit(0);
        }

        close(clientfd);
    }

    close(sockfd);
    return 0;
}