#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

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
int k = 10 , p = 3;
string fun(int offset , vector<string>&words)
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

int main()
{
    string filename = "test_file.txt";
    
    vector<string>words = loadWords(filename);
    string ans = fun(0,words);
    cout<<ans<<endl;
}