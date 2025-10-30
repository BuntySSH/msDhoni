#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<unistd.h>
#include<fcntl.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<stdbool.h>


#define PORT 8080
#define MAX 1024
bool isVowel(char c){
	if(c =='a' || c == 'A' || c == 'e' || c=='E' || c == 'i' || c == 'I' || c == 'o' || c =='O' || c== 'u' || c == 'U') return true;
	
	return false;
}
/*
bool isVowel(char* c){
	if(c[0] =='a' || c[0] == 'A' || c[0] == 'e' || c[0]=='E' || c[0] == 'i' || c[0] == 'I' || c[0] == 'o' || c[0] =='O' || c[0] == 'u' || c == 'U') return true;
	
	return false;
}

*/

bool isDigit(char c){
	
	if(isalnum(c)){
		if(isalpha(c)) return false;
		return true;
	}
	return true;
}

int main(){
	int server_fd, client_fd, f1, f2, s_fd, sum = 0;
	struct sockaddr_in server_addr, client_addr;
	server_fd = socket(AF_INET, SOCK_STREAM, 0);
	int addr_len = sizeof(client_addr);
	
	server_addr.sin_family=AF_INET;
	server_addr.sin_port = htons(PORT);
	server_addr.sin_addr.s_addr = INADDR_ANY;
	
	char buffer[MAX], vowels[MAX], fname[MAX];
	
	if(bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr))<0){
		perror("Binding failed\n");
		exit(1);
	}
	
	if(listen(server_fd, 1) < 0){
		perror("listen failed\n");
		exit(1);
	}
	
	printf("Server is running on port %d ...\n", PORT);
	while(1){
		client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addr_len);
		
		int n = read(client_fd, fname, MAX);
		if(n<0){
			perror("Failed to receive data\n");
			break;
		}
		
		fname[n] = '\0';
		printf("Received file name: %s\n",fname);
		s_fd = open(fname, O_RDONLY);
		
		int bytes_read = read(s_fd, buffer, MAX);
		if(bytes_read < 0){
			perror("failed to read the file\n");
			break;
		}
		buffer[bytes_read] = '\0';
		f1 = open("sum.txt",O_WRONLY);
		f2 = open("vowels.txt",O_WRONLY);
		
		for(int i = 0; i<strlen(buffer); i++){
			char c = buffer[i];
			if(isalpha(c)){
				if(isVowel(c)){
					write(f2, &c, 1);
				}
			}
			if(isDigit(c)){
				printf("%c\n",c);
				sum += (int)c;
			}
		}
		printf("Total sum = %d\n", sum);
		char value[MAX];
		int i=0;
		while(sum>0){
			int rem = sum%10;
			value[i++] = (char) rem;
			sum/=10;
		}
		value[i]='\0';
		write(f1, value, sizeof(sum));
		
		printf("Data has been written to the file\n");
		close(f1);
		close(f2);
		
		
		f1 = open("sum.txt",O_RDONLY);
		f2 = open("vowels.txt",O_RDONLY);
		char *response;
		char* sum, *vowles;
		read(f1,sum, MAX);
		read(f2,vowels, MAX);
		
	
		//write(client_fd, sum, strlen(sum));
		write(client_fd, vowels, strlen(vowels));
		
		close(f1);
		close(f2);
	}
	
	close(client_fd);

	return 0;
}
