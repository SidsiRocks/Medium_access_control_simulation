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
    connect(clientSocket, (struct sockaddr *)&serverAddress,sizeof(serverAddress));
    return clientSocket;
}
void clear_buffer(char* buffer,int buffer_size){
    memset(buffer,'\0',buffer_size);
}
bool char_is_terminator(char cur_chr){
    switch(cur_chr){
        case ' ': case ',': case '\n':
        return true;
        default:
        return false;
    }
    return false;
}
void update_frequencies(map<string,int>& frequency_map , const string& buffer , string& end_buffer)
{
    string cur_word = "";
    for(int i = 0 ; i<buffer.size() ; i++)
    {
        if(char_is_terminator(buffer[i])){
            frequency_map[cur_word] += 1;
            cur_word = "";  
        }else{
            cur_word += buffer[i];
        }
    }
    end_buffer = char_is_terminator(buffer.back()) ? "" : cur_word;
}

int main()
{
    map<string,int> frequency_map;
    int clientSocket = connect_to_server();
    int offset = 0;
    send_message(clientSocket,to_string(offset));

    char buffer[1024] = {0};   
    string end_buffer = "";
    while(true)
    {
        //cout<<"insdie whilw true"<<endl;
        int no_bytes_read = receive_message(clientSocket,buffer,sizeof(buffer));
        cout << "read from buffer:" << buffer << endl;
        cout << "no_bytes_read: " << no_bytes_read << endl;
        //should be ending based on if EOF was encountered? no need to do it this way?
        if(no_bytes_read == 0 && end_buffer == "")
        {
            break;
        }
        string buffer_as_string;
        buffer_as_string = end_buffer + buffer;
        if(no_bytes_read == 0){
            cout << "end buffer is: " << end_buffer << " len(end_buffer): " << end_buffer.size() << " buffer_as_string: " << buffer_as_string << endl;
        }
        update_frequencies(frequency_map,buffer_as_string,end_buffer);
        clear_buffer(buffer,sizeof(buffer));
    }

    cout<<"Output Map"<<endl;
    for(auto x : frequency_map)
    {
        cout<<x.first<<" "<<x.second<<endl;
    }
    return 0;
}
