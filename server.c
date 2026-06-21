#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<poll.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>

#define BUFFER_SIZE 1024

struct pollfd fds[2];

void handle_t_soc(int sock_fd){
  char buffer[BUFFER_SIZE];

  //monitor standard input to read
  fds[0].fd = STDIN_FILENO;
  fds[0].events = POLLIN;

  printf("Ready to send data. Type Message:\n");

  //the message loop
  while(1){
    int ret = poll(fds,1,-1);//block indefinitely until activity

    if (ret < 0){
      perror("poll failed");
      break;
    }
//check if terminal has available data
    if (fds[0].revents & POLLIN){
      //extract karo text ko stdin se 
      if(fgets(buffer,sizeof(buffer),stdin) != NULL){
        size_t len = strlen(buffer);

        //push data to the soxket
        ssize_t bytes_sent = send(sock_fd,buffer,len,0);
        if (bytes_sent < 0){
          perror("Send failed");
          break;
        }
      }else{
        //end of file handle 
        printf("terminal input closed.\n");
        break;
      }
    }
    //check for terminal errors
    if (fds[0].revents & (POLLERR | POLLHUP | POLLNVAL))//error,hangup,nullvalue
    {
      fprintf(stderr,"Terminal poll error event triggered.\n");
      break;
    }
  }
}

void reme(int client_fd){//reme receive message
  char buffer[BUFFER_SIZE];

  fds[0].fd = client_fd;
  fds[0].events = POLLIN;

  while(1){
    int ret = poll(fds,1,-1);

    if (ret < 0){
      perror("poll error");
      break;
    }
    if(fds[0].revents & POLLIN){
      memset(buffer,0,BUFFER_SIZE);
      int bytes_received = recv(client_fd,buffer,BUFFER_SIZE-1,0);

      if(bytes_received <= 0){
        if (bytes_received == 0){
          printf("Client disconnected.\n");
        }else{
          perror("Recv error");
        }
        break;
      }
      printf("Received: %s",buffer);
    }
  }
}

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

  handle_t_soc(sockfd);
  reme(clientfd);

  close(clientfd);
  close(sockfd);



  return 0;



}
