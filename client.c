#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

int main(int argc,char** argv){

  int sockfd = socket(AF_INET,SOCK_STREAM,0);

  struct sockaddr_in c_addr;
  c_addr.sin_family = AF_INET;
  c_addr.sin_port = htons(8080);
  c_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  if(connect(sockfd,(struct sockaddr *)&c_addr,sizeof(c_addr))){
    perror("Connection Failed");
    close(sockfd);
    exit(EXIT_FAILURE);
  }

  printf("connected to 127.0.0.1\n");

  close(sockfd);

  return 0;

}
