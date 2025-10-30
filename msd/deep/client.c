#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<unistd.h>
#include<fcntl.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<stdbool.h>
#include<sys/socket.h>

#define PORT 8080
#define MAX 1024
int main(){
	int sockfd;
	char fname[MAX];
	struct sockaddr_in server_addr;
	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	
	server_addr.sin_family=AF_INET;
	server_addr.sin_port = htons(PORT);
	server_addr.sin_addr.s_addr = INADDR_ANY;
	
	if(connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr))<0){
		perror("connection failed\n");
		exit(1);
	}
	
	printf("Connected to server...\n");
	
	printf("Enter the file name: ");
	scanf("%s", fname);
	
	write(sockfd, fname, strlen(fname));
	printf("File name sent to the server\n");
	
	char *response;
	int n = read(sockfd, response, MAX);
	if(n<0){
		perror("failed to receive data\n");
		exit(1);
	}
	
	response[n] = '\0';
	printf("%s\n",response);
	close(sockfd);
	return 0;
}
