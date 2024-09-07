#include "helper.h"

vector<string> loadWords(string filename)
{
    ifstream file(filename);
    string word;
    string line ;
    file>>line;
    string curWord = "";
    vector<string>words;
    for(int i = 0 ; i<line.size() ; i++)
    {
        if(line[i] == ',')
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
    return words;
}
string get_cur_offset_words(int offset,const vector<string>& words,int p){
    if(offset > words.size()){ return "$$\n"; }
    string result = "";
    int w_size = words.size();
    int upper_lmt = min((unsigned long)offset + p,words.size()+1);
    for(int j=offset;j<upper_lmt;j++){
        string cur_word = (j == w_size) ? "EOF" : words[j];
        result = (result + ",") + cur_word;
    }
    return result;
}

vector<string> get_cur_offset_words(int offset, const vector<string>& words, int p , int k)
{
    if(offset > words.size())
    {
        return {"$$\n"};
    }
    vector<string> packets ;
    string cur_packet = "";
    
    for(int i = offset ; i<offset+k ; i++)
    {

        if(i == words.size())
        {
            cur_packet += "EOF";
            packets.push_back(cur_packet);
            cout<<"returning packets"<<endl;
            for(auto x : packets)
            {
                cout<<x<<endl;
            }
            return packets;
        }
        cur_packet += words[i];

        if(i>=offset+p-1  && (i-offset+1)%p == 0)
        {
            cur_packet += '\n';
            packets.push_back(cur_packet);
            cur_packet = "";
        }
        else 
        {
            cur_packet += ',';
        }
    }
    cout<<"returning packets"<<endl;
    for(auto x : packets)
    {
        cout<<x<<endl;
    }
    return packets ;
}

bool update_map_is_EOF(const string& server_msg,map<string,int>& no_occur){
    stringstream ss(server_msg);

    while(ss.good()){
        string cur_word;
        getline(ss,cur_word,',');
        if(cur_word != "EOF"){
            no_occur[cur_word] += 1;        
        }else{
            return true;
        }
    }
    return false;
}
string fun(int offset , vector<string>&words,int k,int p)
{
    if(offset>words.size())
    {
        return "$$\n";
    }
    string result = "";
    
    for(int i = offset ; i<offset+k;  i+=p)
    {
        for(int j = i ; j<i+p ; j++)
        {
            if(j == words.size())
            {
                result += "EOF\n";
                return result;
            }
            else 
            {
                result += words[j];
                if(j == i+p-1)
                {
                    result += '\n';
                }
                else
                {
                    result += ',';
                }
                // result += ',';
            }
        }
        // result += "\n";
    }
    return result;

}

int receive_message(int clientSocket,char* buffer,int buffer_size){
     int no_bytes_read = recv(clientSocket,buffer,buffer_size,0);
     if(no_bytes_read == -1){
          cout << "recv() err_no: " << errno << endl;
          perror("recv");
          exit(1);
     }
     return no_bytes_read;
}
void send_message(int client_socket,const char* message,int message_len){
     int error_code = send(client_socket,message,message_len,0);
     if(error_code == -1){
          cout << "send() err_no: " << errno << endl;
          perror("send");
          exit(1);
     }
}
void send_message(int client_socket,const string& message){
    send_message(client_socket,message.c_str(),message.size());
}
/*
int main()
{
    string filename = "test_file.txt";
    int k = 10 , p = 3;
    vector<string>words = loadWords(filename);
    string ans = fun(0,words,k,p);
    cout<<ans<<endl;
}*/