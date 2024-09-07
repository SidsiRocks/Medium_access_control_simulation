// C++ program to show the example of server application in
// socket programming
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fstream>
#include <vector>
#include "helper.h"
using namespace std;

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

pair<int,int> connect_to_client(){
     // creating socket
     string test_file_path = "test_file.txt";
     vector<string> all_words = loadWords(test_file_path);
     int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

     // specifying the address
     sockaddr_in serverAddress;
     serverAddress.sin_family = AF_INET;
     serverAddress.sin_port = htons(8080);
     serverAddress.sin_addr.s_addr = INADDR_ANY;

     // binding socket.
     bind(serverSocket, (struct sockaddr *)&serverAddress,
          sizeof(serverAddress));

     // listening to the assigned socket
     listen(serverSocket, 5);

     // accepting connection request
     int clientSocket = accept(serverSocket, nullptr, nullptr);
     return {serverSocket,clientSocket};
}

int main()
{
     pair<int,int> client_server_socket = connect_to_client();
     int serverSocket = client_server_socket.first;
     int clientSocket = client_server_socket.second;
     
     /*
          // sending server test end message
          const char* test_send_to_client = "Test Send to client";
          //send(clientSocket,test_send_to_client,strlen(test_send_to_client),0);
          send_message(clientSocket,test_send_to_client,strlen(test_send_to_client));
          // recieving data
          char buffer[1024] = {0};
          //recv(clientSocket, buffer, sizeof(buffer), 0);
          receive_message(clientSocket,buffer,sizeof(buffer));
          cout << "Message from client: " << buffer
               << endl;

          // closing the socket.
          close(serverSocket);
     */
     char buffer[1024] = {0};
     receive_message(clientSocket,buffer,sizeof(buffer));
     int offset = stoi(buffer);
     cout << "offset from server is: " << offset << endl;
     vector<string>all_words = loadWords("test_file.txt");
     cout<<"All words are"<<endl;
     for(auto x : all_words){
          cout<<x<<endl;
     }
     vector<string> all_packet_contents = get_cur_offset_words(offset,all_words,CONST_P,CONST_K);
     for(const string& cur_data:all_packet_contents){
          send_message(clientSocket,cur_data);
     }
     return 0;
}
