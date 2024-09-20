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
#include <arpa/inet.h>
#include <pthread.h>
#include <queue>
#include <map>
using namespace std;

queue<int> fifo_queue;
pthread_mutex_t queue_mutex = PTHREAD_MUTEX_INITIALIZER;

struct ThreadArgs
{
    int clientSocket;
    vector<string> &allWords;
    int k;
    int p;
    ThreadArgs(vector<string> &words, int k, int p, int clientSocket) : allWords(words), k(k), p(p), clientSocket(clientSocket) {}
};

struct HandleKargs{
    int k;
    int p;
    int offset;
    int clientSocket;
    vector<string>& all_words;
    HandleKargs(int k,int p,int offset,int clientSocket,vector<string>& all_words): 
    all_words(all_words),k(k),p(p),
    offset(offset),clientSocket(clientSocket){}
};
struct ListenReqArgs{
    queue<pair<int,int>>& client_id_offset_q;
    ListenReqArgs(queue<pair<int,int>>& client_id_offset_q):client_id_offset_q(client_id_offset_q){}
};
// pair<int,int> connect_to_clients(){
//      // creating socket
//      string test_file_path = "test_file.txt";
//      vector<string> all_words = loadWords(test_file_path);
//      int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
//      if(serverSocket == -1){
//           cerr << "socket() err_no: " << errno << endl;
//           perror("socket");
//           exit(1);
//      }

//      // specifying the address
//      sockaddr_in serverAddress;
//      serverAddress.sin_family = AF_INET;
//      serverAddress.sin_port = htons(8080);
//      serverAddress.sin_addr.s_addr = INADDR_ANY;

//      int opt = 1;

//      if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
//         std::cerr << "setsockopt failed" << std::endl;
//         return {-1,-1};
//      }

//      // binding socket.
//      int bind_err_code =  bind(serverSocket, (struct sockaddr *)&serverAddress,
//           sizeof(serverAddress));
//      if(bind_err_code == -1){
//           cerr << "bind() err_no: " << errno << endl;
//           perror("bind");
//           exit(1);
//      }
//      // listening to the assigned socket
//      int listen_err_code = listen(serverSocket, 5);
//      if(listen_err_code == -1){
//           cerr << "listen() err_no: " << listen << endl;
//           perror("listen");
//           exit(1);
//      }
//      // accepting connection request
//      int clientSocket = accept(serverSocket, nullptr, nullptr);
//      if(clientSocket == -1){
//           cerr << "accept() err_no: " << listen << endl;
//           perror("accept");
//           exit(1);
//      }
//      return {serverSocket,clientSocket};
// }

map<string, int> vector_to_map(const vector<string> &arr)
{
    map<string, int> result;
    for (const string &elm : arr)
    {
        result[elm] += 1;
    }
    return result;
}
int create_server_listen_socket(int port_number, string server_ip)
{
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1)
    {
        cerr << "socket() err_no: " << errno << endl;
        cerr << "port_number: " << port_number << " server_ip: " << server_ip << endl;
        perror("socket");
        exit(1);
    }
    int optval = 1;
    int sock_opt_error = setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));
    if (sock_opt_error == -1)
    {
        cerr << "setsockopt() err_no: " << errno << endl;
        cerr << "port_number: " << port_number << " server_ip: " << server_ip << endl;
        perror("setsockopt");
        exit(1);
    }

    sockaddr_in serverAddress;
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port_number);
    serverAddress.sin_addr.s_addr = inet_addr(server_ip.c_str());

    int opt = 1;

    int bind_error_code = bind(serverSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress));
    if (bind_error_code == -1)
    {
        cerr << "bind() err_no: " << errno << endl;
        cerr << "port_number: " << port_number << " server_ip: " << server_ip << endl;
        perror("bind");
        exit(1);
    }
    return serverSocket;
}
// int listen_and_accept_client(int serverSocket){
//      // listening to the assigned socket
//      int listen_err_code = listen(serverSocket, 5);
//      if(listen_err_code == -1){
//           cerr << "listen() err_no: " << listen << endl;
//           cerr << "serverSocket: " << serverSocket << endl;
//           perror("listen");
//           exit(1);
//      }
//      // accepting connection request
//      int clientSocket = accept(serverSocket,nullptr,nullptr);
//      if(clientSocket == -1){
//           cerr << "accept() err_no: " << listen << endl;
//           cerr << "serverSocket: " << serverSocket << endl;
//           perror("accept");
//           exit(1);
//      }
//      return clientSocket;
// }
bool send_k_words(int i_offset, int k, int p, vector<string> &all_words, int clientSocket)
{
    int words_left = k;
    int cur_offset = i_offset;

    bool sent_EOF = false;
    while (words_left >= p)
    {
        string word_packet = get_word_packet(cur_offset, p, all_words, sent_EOF);
        // cout << "sending word_packet: " << word_packet << endl;
        send_message(clientSocket, word_packet);
        cur_offset += p;
        words_left = words_left - p;
        if (sent_EOF)
        {
            break;
        }
    }
    if (words_left != 0 && !sent_EOF)
    {
        string word_packet = get_word_packet(cur_offset, words_left, all_words, sent_EOF);
        // cout << "sending word_packet: " << word_packet << endl;
        send_message(clientSocket, word_packet);
    }
    return sent_EOF;
}
int read_offset(PacketReader &read_client)
{
    string offset = read_client.read_packet_new();
    // cout << "OFFSET IS: " << offset << endl;
    int i_offset = stoi(offset);
    // cout << "i_offset is: " << i_offset << endl;
    return i_offset;
}
void handle_k_word_client(int k,int p,int offset,int clientSocket,vector<string>& all_words,vector<bool>& con_stat){
    bool sent_EOF = send_k_words(offset,k,p,all_words,clientSocket);
    //how to close connection when received sent EOF
    if(sent_EOF){
        con_stat[client_id] = false;
        close(clientSocket);
    }
}
void* handle_k_word_wrapper(void* args){
    HandleKargs* k_args = (HandleKargs*) args;
    handle_k_word_client(k_args->k,k_args->p,k_args->offset,k_args->clientSocket,k_args->all_words);
    return NULL;
}
void read_offset_handler(PacketReader& reader,queue<pair<int,int>>& q){
    
}
void *handle_client(void *args)
{
    ThreadArgs *config = (ThreadArgs *)args;

    int k = config->k;
    int p = config->p;
    int clientSocket = config->clientSocket;
    vector<string> &all_words = config->allWords;
    // cout << "config.k: " << config.k << endl;
    // cout << "config.p: " << config.p << endl;
    PacketReader read_client(clientSocket);
    int i_offset = read_offset(read_client);
    cout<<"Received "<<i_offset<<" on server side"<<endl;
    bool sent_EOF = send_k_words(i_offset, k, p, all_words, clientSocket);
    while (!sent_EOF)
    {
        i_offset = read_offset(read_client);
        sent_EOF = send_k_words(i_offset, k, p, all_words, clientSocket);
    }

    // string word_packet = get_word_packet(i_offset,p,all_words,sent_EOF);
    // send_message(clientSocket,word_packet);

    close(clientSocket);
    delete config;
    return NULL;
}

void *fifo(void *args)
{
    ThreadArgs *config = (ThreadArgs *)args;
    int k_val = config->k;
    int p_val = config->p;
    vector<string>& all_words = config->allWords;

    delete config;
    while(true)
    {
        pthread_mutex_lock(&queue_mutex);
        if(fifo_queue.empty())
        {
            pthread_mutex_unlock(&queue_mutex);
            continue;
        }
        int clientSocket = fifo_queue.front();
        fifo_queue.pop();
        pthread_mutex_unlock(&queue_mutex);

        ThreadArgs *args = new ThreadArgs(all_words, k_val, p_val, clientSocket);
        handle_client((void *)args);
    }
}

void server_main()
{
    // server initialisation
    string config_file_path = "config.json";
    ConfigFile config(config_file_path);
    vector<string> allWords = loadWords(config.input_file);
    cout << "Loaded all words " << endl;
    int serverSocket = create_server_listen_socket(config.server_port, config.server_ip);
    cout << "created server socket" << endl;

    int listen_err_code = listen(serverSocket, 100);
    if (listen_err_code == -1)
    {
        cerr << "listen() err_no: " << listen << endl;
        cerr << "serverSocket: " << serverSocket << endl;
        perror("listen");
        exit(1);
    }
    // vector<pthread_t> threads;

    // while (true)
    // {
    //     int clientSocket = accept(serverSocket, nullptr, nullptr);
    //     if (clientSocket == -1)
    //     {
    //         cerr << "accept() err_no: " << errno << endl;
    //         cerr << "serverSocket: " << serverSocket << endl;
    //         perror("accept");
    //         exit(1);
    //     }

    //     pthread_t new_client_thread;
    //     ThreadArgs *args = new ThreadArgs(allWords, config.k, config.p, clientSocket);
    //     // args->clientSocket = clientSocket;
    //     // args->k = config.k;
    //     // args->p = config.p;
    //     // args->allWords = &allWords;
    //     if (pthread_create(&new_client_thread, NULL, handle_client, (void *)args) != 0)
    //     {
    //         cerr << "pthread_create() err_no: " << errno << endl;
    //         cerr << "serverSocket: " << serverSocket << endl;
    //         perror("pthread_create");
    //         exit(1);
    //     }
    //     threads.push_back(new_client_thread);
    // }

    // // client management code
    // //  int clientSocket = listen_and_accept_client(serverSocket);
    // //  //cout << "received client socket" << endl;
    // //  handle_client(clientSocket,allWords,config);
    // //  close(serverSocket);

    // for (pthread_t thread : threads)
    // {
    //     pthread_join(thread, NULL);
    // }
    ThreadArgs *args = new ThreadArgs(allWords, config.k, config.p, -1);
    pthread_t SchedulerThread;
    pthread_create(&SchedulerThread, NULL, fifo, (void*)args);

    while (true)
    {
        int clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket == -1)
        {
            cerr << "accept() err_no: " << errno << endl;
            cerr << "serverSocket: " << serverSocket << endl;
            perror("accept");
            exit(1);
        }

        pthread_mutex_lock(&queue_mutex);
        fifo_queue.push(clientSocket);
        pthread_mutex_unlock(&queue_mutex);
    }

    close(serverSocket);
}
int main()
{
    /*
    pair<int,int> client_server_socket = connect_to_clients();
    int serverSocket = client_server_socket.first;
    int clientSocket = client_server_socket.second;

    char buffer[1024] = {0};
    receive_message(clientSocket,buffer,sizeof(buffer));
    int offset = stoi(buffer);
    vector<string> all_words = loadWords("test_file.txt");
    vector<string> all_packet_contents = get_cur_offset_words(offset,all_words,CONST_P,CONST_K);
    for(const string& cur_data:all_packet_contents){
         send_message(clientSocket,cur_data);
    }

    map<string,int> correct_result = vector_to_map(all_packet_contents);
    for(auto key_occr_pair : correct_result){
         /cout << key_occr_pair.first << " " << key_occr_pair.second << endl;
    }
    return 0;
    */
    server_main();
}
