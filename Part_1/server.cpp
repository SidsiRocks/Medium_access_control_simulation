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


pair<int,int> connect_to_client(){
     // creating socket
     string test_file_path = "test_file.txt";
     vector<string> all_words = loadWords(test_file_path);
     int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
     if(serverSocket == -1){
          cout << "socket() err_no: " << errno << endl;
          perror("socket");
          exit(1);
     }

     // specifying the address
     sockaddr_in serverAddress;
     serverAddress.sin_family = AF_INET;
     serverAddress.sin_port = htons(8080);
     serverAddress.sin_addr.s_addr = INADDR_ANY;

     int opt = 1;

     if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        std::cerr << "setsockopt failed" << std::endl;
        return {-1,-1};
     }

     // binding socket.
     int bind_err_code =  bind(serverSocket, (struct sockaddr *)&serverAddress,
          sizeof(serverAddress));
     if(bind_err_code == -1){
          cout << "bind() err_no: " << errno << endl;
          perror("bind");
          exit(1);
     }
     // listening to the assigned socket
     int listen_err_code = listen(serverSocket, 5);
     if(listen_err_code == -1){
          cout << "listen() err_no: " << listen << endl;
          perror("listen");
          exit(1);
     }
     // accepting connection request
     int clientSocket = accept(serverSocket, nullptr, nullptr);
     if(clientSocket == -1){
          cout << "accept() err_no: " << listen << endl;
          perror("accept");
          exit(1); 
     }
     return {serverSocket,clientSocket};
}
map<string,int> vector_to_map(const vector<string>& arr){
     map<string,int> result;
     for(const string& elm:arr){ result[elm] += 1;}
     return result;
}
int main()
{
     pair<int,int> client_server_socket = connect_to_client();
     int serverSocket = client_server_socket.first;
     int clientSocket = client_server_socket.second;
     
     char buffer[1024] = {0};
     receive_message(clientSocket,buffer,sizeof(buffer));
     int offset = stoi(buffer);
     vector<string>all_words = loadWords("test_file.txt");
     vector<string> all_packet_contents = get_cur_offset_words(offset,all_words,CONST_P,CONST_K);
     for(const string& cur_data:all_packet_contents){
          send_message(clientSocket,cur_data);
     }

     map<string,int> correct_result = vector_to_map(all_packet_contents);
     for(auto key_occr_pair : correct_result){
          cout << key_occr_pair.first << " " << key_occr_pair.second << endl;
     }
     return 0;
}
