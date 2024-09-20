#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <cstring>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <queue>
using namespace std;

#define CONST_K 20
#define CONST_P 2

struct ConfigFile{
    string server_ip;
    int server_port;
    int k;
    int p;
    string input_file;
    int num_clients;

    ConfigFile(string config_file_path);
};
struct PacketReader{
    string prefix;
    char packet_terminator;
    char* buffer;
    int buffer_size;
    int socketId;
    
    queue<string> packet_queue;
    PacketReader(int socketId);
    PacketReader(PacketReader&& reader);
    PacketReader(const PacketReader& reader);
    ~PacketReader();
    bool read_packet_helper(char* buffer,string& cur_packet);
    
    string send_prev_queue_packet();
    void read_packets_into_queue();
    //string read_packet();
    string read_packet_new();
};
string get_word_packet(int cur_offset,int p,vector<string>& allWords,bool& sent_EOF);

bool is_last_offset(int offset,int k,vector<string>& allWords);
bool valid_offset(int offset,int k,vector<string>& allWords);
void clear_buffer(char* buffer,int buffer_size);
vector<string> loadWords(string filename);
string fun(int offset,vector<string>& words);
string get_cur_offset_words(int offset,const vector<string>& words,int p);
vector<string> get_cur_offset_words(int offset,const vector<string>& words,int p, int k);
int receive_message(int clientSocket,char* buffer,int buffer_size);
void send_message(int client_socket,const char* message,int message_len);
void send_message(int client_socket,const string& message);