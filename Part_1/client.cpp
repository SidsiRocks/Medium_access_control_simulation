// C++ program to illustrate the client application in the
// socket programming
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int connect_to_server(){
    // creating socket
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    // specifying address
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // sending connection request
    connect(clientSocket, (struct sockaddr *)&serverAddress,
            sizeof(serverAddress));
    return clientSocket;
}

void receive_message(int clientSocket,char* buffer,int buffer_size){
    recv(clientSocket,buffer,buffer_size,0);
}
void send_message(int client_socket,const char* message,int message_len){
    send(client_socket,message,message_len,0);
}
void send_message(int client_socket,const string& message){
    send_message(client_socket,message.c_str(),message.size());
}
int main()
{

    int clientSocket = connect_to_server();
    //recieving server test send message
    char buffer[1024] = {0};    
    //recv(clientSocket,buffer,sizeof(buffer),0);
    receive_message(clientSocket,buffer,sizeof(buffer));
    cout << "Server test message is: " << buffer << endl;
    // sending data
    const char *message = "Hello, server!";
    send_message(clientSocket,message,strlen(message));
    //send(clientSocket, message, strlen(message), 0);
    // closing socket
    close(clientSocket);

    return 0;
}
