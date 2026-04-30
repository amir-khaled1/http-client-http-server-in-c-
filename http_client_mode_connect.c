#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>

void error(const char * message) {
	perror(message);
	exit(1);
}
int main(int args, char ** argv) {
	if (args < 3) 
		error("you lack the ip address");
	
	int sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd < 0 ) 
		error("Failure on creating the socket\n");
	char * ip = argv[2];
	char * action  = argv[1];
	struct sockaddr_in address;
	address.sin_port = htons(80);
	address.sin_family = AF_INET;
	inet_pton(AF_INET, ip, &address.sin_addr.s_addr);
	int con_return = connect(sockfd, (const struct sockaddr*)&address,(socklen_t) sizeof(address));
	if (con_return < 0) {
		printf("connect fuction returned: %d\n", con_return);
		error("Failure on connect\n");
		
	} 
	if (con_return == 0) 
		printf("connection successfully established\n");
	char message [50];
	sprintf(message, "%s / HTTP/1.1 \r\nConnection: close\r\n\r\n", action); 
	int send_return = send(sockfd, message, strlen(message), 0);
	if (send_return < 0) 
		error("failure on send");
	char buffer[1024];
	while (1) {
		int recv_return = recv(sockfd, &buffer, 1024, 0);
		if (recv_return < 0)
			error("error on recieving");
		else if (recv_return == 0)
			break;
		else {
		
			buffer[recv_return] = '\0';
			printf("%s", buffer);
		}
	}	
	return 0;
}
