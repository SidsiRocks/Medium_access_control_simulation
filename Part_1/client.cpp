// C++ program to illustrate the client application in the
// socket programming
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include "helper.h"
#include <map>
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

void update_frequencies(map<string,int>& frequency_map , const string& buffer , string& end_buffer)
{
    cout<<"Inside update_frequencies"<<endl;
    string cur_word = "";
    for(int i = 0 ; i<buffer.size() ; i++)
    {
        if(buffer[i] == ' ' || buffer[i] == ',' || buffer[i] == '\n')
        {
            frequency_map[cur_word] += 1;
            cur_word = "";  
        }
        else 
        {
            cur_word += buffer[i];
        }
    }

    if(buffer.back() == '\n' || buffer.back() == ',' || buffer.back() == ' ')
    {
        end_buffer = "";
    }
    else
    {
        end_buffer = cur_word;
    }
}

int main()
{
    map<string,int> frequency_map;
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
    // int no_bytes_read = receive_message(clientSocket,buffer,sizeof(buffer));
    // while(no_bytes_read > 0)
    // {
    //     cout<<"no_bytes_read: "<<no_bytes_read<<endl;
    //     cout<<"buffer "<< buffer<<endl;

    //     clear_buffer(buffer,sizeof(buffer));
    //     // cout<<"buffer "<< buffer<<endl;
    //     no_bytes_read = receive_message(clientSocket,buffer,sizeof(buffer));
    
    // }
    
    string end_buffer = "";
    while(true)
    {
        cout<<"insdie whilw true"<<endl;
        int no_bytes_read = receive_message(clientSocket,buffer,sizeof(buffer));
        if(no_bytes_read == 0 && end_buffer == "")
        {
            break;
        }
        string buffer_as_string;
        buffer_as_string = end_buffer + buffer;
        cout<<"buffer_as_string is "<<buffer_as_string<<endl;
        update_frequencies(frequency_map,buffer_as_string,end_buffer);
    }
    // cout << "read no_bytes:" << no_bytes_read << endl;
    // cout << "message read is:" << buffer << endl;

    cout<<"Output Map"<<endl;
    for(auto x : frequency_map)
    {
        cout<<x.first<<" "<<x.second<<endl;
    }
    return 0;
}
