// C++ program to illustrate the client application in the
// socket programming
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include "helper.h"
#include <arpa/inet.h>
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
//returns true if contains EOF
bool update_frequencies_new(map<string,int>& frequency_map,const string& word_packet,int& num_words_read){
    string cur_word = "";
    num_words_read = 0;
    for(int i=0;i<word_packet.size();i++){
        //replace with word_sep later
        if(word_packet[i] == ','){
            //ask if can assume words non empty
            //need this because both , and new line at end of packet
            if(cur_word == ""){ break; }
            if(cur_word == "EOF"){
                return true;
            }
            frequency_map[cur_word] += 1;
            num_words_read += 1;
            cur_word = "";
        }else{
            cur_word += word_packet[i];
        }
    }
    if(cur_word == "EOF"){
        return true;
    }
    if(cur_word != ""){
        frequency_map[cur_word] += 1;
        num_words_read += 1;
    }
    return false;
}
int connect_to_server_new(int portNumber,string server_ip){
    int clientSocket = socket(AF_INET,SOCK_STREAM,0);
    //i don't think have to add re use port logic here but will check
    sockaddr_in serverAddress;
    memset(&serverAddress,0,sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(portNumber);
    serverAddress.sin_addr.s_addr = inet_addr(server_ip.c_str());

    //add error checking for this later perhaps
    int conct_error_code = connect(clientSocket,(struct sockaddr*)&serverAddress,sizeof(serverAddress));
    //added this while loop for if server is called before client then would not normally throw connection rejected error
    //while loop ensures it keeps trying to connect
    //might be useful for multi thread
    while(conct_error_code == -1){
        if(errno != 111){
            cerr << "connect() error errno " << errno << endl;
            perror("connect");
            exit(1);        
        }
        //111 corrrespinds to connection rejected
        conct_error_code = connect(clientSocket,(struct sockaddr*)&serverAddress,sizeof(serverAddress));
    }
    return clientSocket;
}
void send_offset(int offset,int clientSocket){
    string offset_str = to_string(offset) + '\n';
    //cout << "offset_str: " << offset_str << endl;
    send_message(clientSocket,offset_str);
    //cout << "sent offset" << endl;
}
string read_word_packet(PacketReader& word_packets){
    string word_packet = word_packets.read_packet_new();
    //cout << "read word_packet is: " << word_packet << endl;
    return word_packet;
}
//returns true if EOF was encountered
bool read_k_words(PacketReader& word_packets,map<string,int>& freqMap,int k){
    int num_word_read = 0;
    while(num_word_read < k){
        string cur_word_packet = read_word_packet(word_packets);
        int cur_word_read;
        bool read_EOF = update_frequencies_new(freqMap,cur_word_packet,cur_word_read);
        num_word_read += cur_word_read;
        //cout << "cur_word_read: " << cur_word_read << " cur_word_packet: " << cur_word_packet << " num_word_read: " << num_word_read << endl;

        //cout << "+++++++++++++++" << endl;
        //cout << "cur_word_packet: " << endl;
        //cout << cur_word_packet << endl;
        //cout << "+++++++++++++++" << endl;

        if(read_EOF){
            return true;
        }
    }
    return false;
}
void print_freq_map(map<string,int>& freq_map,ostream& file_to_write){
    for(const pair<string,int>& key_val:freq_map){
        file_to_write << key_val.first << "," << key_val.second << endl;
    }
}
void client_main(){
    string config_file_path = "config.json";
    ConfigFile config(config_file_path);
    //cout << "read config file" << endl;

    int clientSocket = connect_to_server_new(config.server_port,config.server_ip);
    PacketReader word_packet_reader(clientSocket);
    //cout << "created client socket" << endl;    

    map<string,int> freqMap;
    bool readEOF = false;
    int offset = 0;
    while(!readEOF){
        //cout << "readEOF: " << (readEOF ? "true" : "false" ) << endl;
        send_offset(offset,clientSocket);
        //string word_packet = read_word_packet(word_packet_reader,freqMap,readEOF);
        readEOF = read_k_words(word_packet_reader,freqMap,config.k);
        offset += config.k;
    }    

    //cout << "============================" << endl;
    //cout << "FREQUENCY MAP" << endl;
    ofstream output_file("output.txt");
    print_freq_map(freqMap,output_file);
    output_file.close();
    close(clientSocket);
}

int main()
{
    /*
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
    */
   client_main();
}
