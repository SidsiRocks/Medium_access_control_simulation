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
void clear_buffer(char* buffer,int buffer_size){
    memset(buffer,'\0',buffer_size);
}
int receive_message(int clientSocket,char* buffer,int buffer_size){
    int no_bytes_read = recv(clientSocket,buffer,buffer_size,0);
    return no_bytes_read;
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
    /*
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
    */
    int offset = 0;
    send_message(clientSocket,to_string(offset));

    char buffer[1024] = {0};   
    //reading one message to see its contents
    int no_bytes_read = receive_message(clientSocket,buffer,sizeof(buffer));
    cout << "read no_bytes:" << no_bytes_read << endl;
    cout << "message read is:" << buffer << endl;
    return 0;
}
