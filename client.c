#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include<unistd.h>

char buffer[1000];

int main () {
	int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (sock_fd < 0) {
		perror("Socket()\n");
		exit(1);
	}
	struct sockaddr_in sockaddr_in;
	sockaddr_in.sin_family = AF_INET;
	sockaddr_in.sin_addr.s_addr = inet_addr("127.0.0.1");
	sockaddr_in.sin_port = htons(10001);
	int bind_rc = bind(sock_fd, (const struct sockaddr *) &sockaddr_in, sizeof(struct sockaddr_in));
	if (bind_rc < 0) {
		perror("Bind()\n");
		exit(1);
	}
	struct sockaddr_in sockaddr_server;
	sockaddr_server.sin_family = AF_INET;
	sockaddr_server.sin_addr.s_addr = inet_addr("127.0.0.1");
	sockaddr_server.sin_port = htons(10002);
	int connect_rc = connect(sock_fd, (const struct sockaddr *) &sockaddr_server, sizeof(struct sockaddr_in));
	if (connect_rc < 0) {
		perror("Connect()\n");
		exit(1);
	}
	strcpy(buffer, "Hello");
	while(1) {
		send(sock_fd, buffer, 5, 0);
	}
	return 0;
}
