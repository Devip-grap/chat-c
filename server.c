#include<stdio.h>
#include<sys/socket.h>
#include<netinet/in.h>

int main(int argc,char** argv){
  int sockfd = socket(AF_INET,SOCK_STREAM,0);

  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);
  addr.sin_addr.s_addr = INADDR_ANY;
  socklen_t addrs = sizeof(addr);

  bind(sockfd,(struct sockaddr *)&addr,sizeof(addr));//add sizeof(addr) agar addrs wwork nahi kare
  
  listen(sockfd,10);

  int clientfd = accept(sockfd,(struct sockaddr *)&addr,&addrs);

  return 0;



}
