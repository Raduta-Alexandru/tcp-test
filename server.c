#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>

char buffer[1000];
char skip_wait;

int main(int argc, char *argv[]) {
	int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (sock_fd < 0) {
		perror("Socket()\n");
		exit(1);
	}
	struct sockaddr_in sockaddr_in;
	sockaddr_in.sin_family = AF_INET;
	sockaddr_in.sin_addr.s_addr = inet_addr("127.0.0.1");
	sockaddr_in.sin_port = htons(10002);
	int bind_rc = bind(sock_fd, (const struct sockaddr *) &sockaddr_in, sizeof(struct sockaddr_in));
	if (bind_rc < 0) {
		perror("Bind()\n");
		exit(1);
	}
	int listen_rc = listen(sock_fd, 1);
	if (listen_rc < 0) {
		perror("Listen()\n");
		exit(1);
	}
	struct sockaddr_in sockaddr_client;
	socklen_t sockaddr_client_len = sizeof(struct sockaddr_in);
	int cliend_fd = accept(sock_fd, (struct sockaddr *)&sockaddr_client, &sockaddr_client_len);
	if (cliend_fd < 0) {
		perror("Accept()\n");
		exit(1);
	}
	if (argc == 2 && atoi(argv[1]) == 0) {
		skip_wait = 0;
	} else {
		skip_wait = 1;
	}
	if(skip_wait || fgets(buffer, 1000, stdin)) {
		printf("Starting recv\n");
	}
	while(1) {
		recv(cliend_fd, buffer, 5, 0);
		printf("Got message: %s\n", buffer);
	}
	return 0;
}
