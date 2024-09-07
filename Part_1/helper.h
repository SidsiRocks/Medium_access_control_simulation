#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
using namespace std;

vector<string> loadWords(string filename);
string fun(int offset,vector<string>& words);
string get_cur_offset_words(int offset,const vector<string>& words,int p);