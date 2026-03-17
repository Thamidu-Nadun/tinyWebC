#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <string.h>


char HEADER[] = "HTTP/1.1 200 OK\r\nUser-Agent: MyServer\r\n";;

int send_response(int clientfd, const char* content_t, const char* body) {
    char response[1024];
    snprintf(response, sizeof(response),
    "%sContent-Length: %zu\r\n"
    "Content-Type: %s\r\n"
    "\r\n"
    "%s",
    HEADER, strlen(body), content_t, body);

    write(clientfd, response, strlen(response));
    return 0;
}

int main(){
    struct sockaddr_in srv;
    srv.sin_family = AF_INET;
    srv.sin_port = htons(8080);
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

            char body[] = "<html><body><h1>Hello, World!</h1></body></html>";
            send_response(clientfd, "text/html", body);

            close(clientfd);
            exit(0);
        }

        close(clientfd);
    }

    close(sockfd);
    return 0;
}