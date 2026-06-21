#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<pthread.h>
#include<poll.h>

#define BUFFER_SIZE 1024

struct pollfd fds[1];

void server_con(int sock_fd){
  char buffer[BUFFER_SIZE];

  fds[0].fd = sock_fd;
  fds[0].events = POLLIN;

  printf("Connected to server. Type messages below:\n");

  while(1){
    printf("> ");
    fflush(stdout);//standard out stream 

    if (fgets(buffer,BUFFER_SIZE,stdin) == NULL){
      break;
    }

    send(sock_fd,buffer,strlen(buffer),0);

    int ret = poll(fds,1,1000);

    if (ret > 0 && (fds[0].revents & POLLIN)){
      memset(buffer,0,BUFFER_SIZE);
      int bytes_received = recv(sock_fd,buffer,BUFFER_SIZE-1,0);
      if (bytes_received > 0){
        printf("Server echoed: %s",buffer);
      }
    }
  }

}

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

  server_con(sockfd);

  close(sockfd);

  return 0;

}
