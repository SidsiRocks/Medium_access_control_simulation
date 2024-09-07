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
    int upper_lmt = min((unsigned long)offset + p,words.size());
    for(int j=offset;j<upper_lmt;j++){
        string cur_word = (j == w_size) ? "EOF" : words[j];
        result = (result + ",") + cur_word;
    }
    return result;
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
/*
int main()
{
    string filename = "test_file.txt";
    int k = 10 , p = 3;
    vector<string>words = loadWords(filename);
    string ans = fun(0,words,k,p);
    cout<<ans<<endl;
}*/