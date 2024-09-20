#include "helper.h"
#include <fstream>
#include <iostream>
#include "json.hpp"

#define PACKET_TERMIN '\n'
#define INVALID_OFFSET "$$"
#define END_OF_FILE "EOF"
#define WORD_SEP ','
using namespace std;
using json = nlohmann::json;
// cur_offset need not be original offset sent as it would be in the list [offset,offset+p,offset+2p,.....]
// may want to change cur_offset to long?

string get_word_packet(int cur_offset, int p, vector<string> &allWords, bool &sent_EOF)
{
    // cout << "cur_offset: " << cur_offset << " p: " << p << endl;

    string result = "";
    int upper_limit = min(allWords.size(), (unsigned long)cur_offset + p);

    for (int indx = cur_offset; indx < upper_limit; indx++)
    {
        result = result + allWords[indx] + WORD_SEP;
    }
    // also have to include EOF if sent last word
    if (cur_offset + p >= allWords.size())
    {
        result = result + END_OF_FILE;
        sent_EOF = true;
    }
    else
    {
        sent_EOF = false;
    }
    result = result + PACKET_TERMIN;
    return result;
}
bool is_last_offset(int offset,int k,vector<string>& allWords){
    return (offset + k >= allWords.size());
}
bool valid_offset(int offset, int k, vector<string> &allWords)
{
    return (offset % k == 0 && offset < allWords.size());
}
void clear_buffer(char *buffer, int buffer_size)
{
    memset(buffer, '\0', buffer_size);
}

ConfigFile::ConfigFile(string config_file_path)
{
    ifstream config_file(config_file_path, ios_base::in);
    json j = json::parse(config_file);

    server_ip = j.at("server_ip");
    server_port = j.at("server_port");
    input_file = j.at("input_file");
    num_clients = j.at("num_clients");
    k = j.at("k");
    p = j.at("p");
}

PacketReader::PacketReader(int socketId)
{
    prefix = "";
    packet_terminator = '\n';

    this->socketId = socketId;
    buffer_size = 1024;
    buffer = new char[buffer_size];
}
PacketReader::~PacketReader()
{
    if(buffer != nullptr){
        delete[] buffer;
    }
}
PacketReader::PacketReader(PacketReader&& reader){
    this->prefix = std::move(prefix);
    this->packet_terminator = reader.packet_terminator;
    this->buffer = reader.buffer;
    reader.buffer = nullptr;
    this->buffer_size = reader.buffer_size;
    this->socketId = reader.socketId;
}
PacketReader::PacketReader(const PacketReader& reader){
    this->prefix = reader.prefix;
    this->packet_terminator = reader.packet_terminator;
    this->buffer = new char[buffer_size];
    this->buffer_size = reader.buffer_size;
    this->socketId = reader.socketId; 
    this->packet_queue = reader.packet_queue;
}
void PacketReader::read_packets_into_queue()
{
    clear_buffer(buffer, buffer_size);
    receive_message(socketId, buffer, buffer_size);
    // cout << "buffer after calling receive_message: " << buffer << endl;

    string_view buffer_as_str(buffer);
    int prev_new_line_indx = -1;
    int buffer_str_size = buffer_as_str.size();
    for (int i = 0; i < buffer_str_size; i++)
    {
        if (buffer_as_str[i] == '\n')
        {
            int cur_new_line_indx = i;
            int packet_len = cur_new_line_indx - prev_new_line_indx - 1;

            //cout << "prev_new_line_indx: " << prev_new_line_indx << " cur_new_line_indx: " << cur_new_line_indx << " packet_len: " << packet_len << endl;
            string cur_packet = prefix + string(buffer_as_str.substr(prev_new_line_indx + 1, packet_len));
            prefix = "";

            // cout << "PUSHING " << cur_packet << " INTO THE QUEUE" << endl;
            packet_queue.push(cur_packet);

            prev_new_line_indx = cur_new_line_indx;
        }
    }
    int length_left = buffer_str_size - prev_new_line_indx - 1;
    //cout << "buffer_str_size: " << buffer_str_size << endl;
    //cout << "length_left: " << length_left << endl;
    //cout << "prev_new_line_indx: " << prev_new_line_indx << endl;
    prefix = string(buffer_as_str.substr(prev_new_line_indx + 1, length_left));
}
/*
string PacketReader::read_packet(){
    cout << "entered read packet" << endl;
    string cur_packet = "";

    clear_buffer(buffer,buffer_size);
    receive_message(socketId,buffer,buffer_size);
    cout << "buffer after calling receive_message: " << buffer << endl;
    bool packet_finished = read_packet_helper(buffer,cur_packet);
    while(!packet_finished){
        clear_buffer(buffer,buffer_size);
        receive_message(socketId,buffer,buffer_size);
        cout << "buffer after calling receive_message: " << buffer << endl;
        packet_finished = read_packet_helper(buffer,cur_packet);
    }
    return cur_packet;
}*/
string PacketReader::read_packet_new()
{
    if (packet_queue.empty())
    {
        read_packets_into_queue();
    }
    string result = packet_queue.front();
    packet_queue.pop();
    // cout << "POPED " << result << " FROM THE QUEUE NEW SIZE IS: " << packet_queue.size() << endl;
    return result;
}

bool PacketReader::read_packet_helper(char *buffer, string &cur_packet)
{
    string_view buffer_as_str(buffer);
    int packet_end_indx = -1;
    for (int i = 0; i < buffer_as_str.size(); i++)
    {
        if (buffer_as_str[i] == '\n')
        {
            packet_end_indx = i;
            break;
        }
    }
    // cout << "packet_end_indx: " << packet_end_indx << endl;
    if (packet_end_indx != -1)
    {
        cur_packet = prefix + string(buffer_as_str.substr(0, packet_end_indx));
        int length_left = buffer_as_str.size() - (packet_end_indx + 1);
        prefix = string(buffer_as_str.substr(packet_end_indx + 1, length_left));
        return true;
    }
    prefix = prefix + string(buffer_as_str);
    return false;
}

vector<string> loadWords(string filename)
{
    ifstream file(filename);
    string line;
    string curWord = "";
    vector<string> words;

    // change this to follow exact format changing code like this so that works with both
    while (file >> line)
    {
        // cout << "READ LINE: " << line << endl;
        for (int i = 0; i < line.size(); i++)
        {
            if (line[i] == ',' || line[i] == ' ' || line[i] == '\n')
            {
                words.push_back(curWord);
                curWord = "";
            }
            else
            {
                curWord += line[i];
            }
        }
        words.push_back(curWord);
        curWord = "";
    }
    // cout << "ALL WORDS SIZE: " << words.size() << endl;
    return words;
}
string get_cur_offset_words(int offset, const vector<string> &words, int p)
{
    if (offset > words.size())
    {
        return string(END_OF_FILE) + PACKET_TERMIN;
    }
    string result = "";
    int w_size = words.size();
    int upper_lmt = min((unsigned long)offset + p, words.size() + 1);
    for (int j = offset; j < upper_lmt; j++)
    {
        string cur_word = (j == w_size) ? END_OF_FILE : words[j];
        result = (result + WORD_SEP) + cur_word;
    }
    return result;
}
vector<string> get_cur_offset_words(int offset, const vector<string> &words, int p, int k)
{
    if (offset > words.size())
    {
        return {"$$\n"};
    }
    vector<string> packets;
    string cur_packet = "";

    for (int i = offset; i < offset + k; i++)
    {
        if (i == words.size())
        {
            cur_packet += END_OF_FILE;
            cur_packet += PACKET_TERMIN;
            packets.push_back(cur_packet);
            // cout<<"returning packets"<<endl;
            // for(auto x : packets){ cout<<x<<endl; }
            return packets;
        }
        cur_packet += words[i];

        if (i >= offset + p - 1 && (i - offset + 1) % p == 0)
        {
            cur_packet += PACKET_TERMIN;
            packets.push_back(cur_packet);
            cur_packet = "";
        }
        else
        {
            cur_packet += WORD_SEP;
        }
    }
    // cout<<"returning packets"<<endl;
    // for(auto x : packets){ cout<<x<<endl; }
    return packets;
}

bool update_map_is_EOF(const string &server_msg, map<string, int> &no_occur)
{
    stringstream ss(server_msg);

    while (ss.good())
    {
        string cur_word;
        getline(ss, cur_word, WORD_SEP);
        if (cur_word != END_OF_FILE)
        {
            no_occur[cur_word] += 1;
        }
        else
        {
            return true;
        }
    }
    return false;
}
string fun(int offset, vector<string> &words, int k, int p)
{
    if (offset > words.size())
    {
        return string(INVALID_OFFSET) + PACKET_TERMIN;
    }
    string result = "";

    for (int i = offset; i < offset + k; i += p)
    {
        for (int j = i; j < i + p; j++)
        {
            if (j == words.size())
            {
                result += string(END_OF_FILE) + PACKET_TERMIN;
                return result;
            }
            else
            {
                result += words[j];
                if (j == i + p - 1)
                {
                    result += '\n';
                }
                else
                {
                    result += ',';
                }
            }
        }
    }
    return result;
}

int receive_message(int clientSocket, char *buffer, int buffer_size)
{
    int no_bytes_read = recv(clientSocket, buffer, buffer_size, 0);
    if (no_bytes_read == -1)
    {
        cout << "recv() err_no: " << errno << endl;
        perror("recv");
        exit(1);
    }
    return no_bytes_read;
}
int send_message_helper(int client_socket,const char* message,int message_len){
    int length_sent = send(client_socket,message,message_len,0);
    if(length_sent == -1){
        cerr << "send() err_no: " << errno << endl;
        perror("send");
        exit(1);        
    }
    return length_sent;
}
void send_message(int client_socket,const char* message,int message_len){
    const char* cur_msg_send = message;
    const char* msg_end = message + message_len;
    while(cur_msg_send < msg_end){
        int len_sent = send_message_helper(client_socket,message,message_len);
        cur_msg_send = cur_msg_send + len_sent;
    }
     /*
     int error_code_or_len = send(client_socket,message,message_len,0);
     if(error_code_or_len == -1){
          cout << "send() err_no: " << errno << endl;
          perror("send");
          exit(1);
     }else{

     }
     */
}
void send_message(int client_socket, const string &message)
{
    send_message(client_socket, message.c_str(), message.size());
}