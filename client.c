#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<pthread.h>

void *receive_messages(void *socket_desc){
  int sock = *(int *)socket_desc;
  char buffer[1024];
  int read_size;

  while((read_size = recv(sock,buffer,1024,0)) > 0){
    buffer[read_size] = '\0';
    printf("%s",buffer);
  }
  return 0;
}

int main(int argc,char** argv){

  int sockfd = socket(AF_INET,SOCK_STREAM,0);
  char message[1024];
  pthread_t receiver_thread;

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

  pthread_create(&receiver_thread,NULL,receive_messages, (void *)&sockfd);
  pthread_detach(receiver_thread);

  while(fgets(message,1024,stdin) != NULL){
    send(sockfd,message,strlen(message),0);
  }

  close(sockfd);

  return 0;

}
