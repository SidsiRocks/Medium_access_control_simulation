#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
using namespace std;

#define CONST_K 20
#define CONST_P 2

vector<string> loadWords(string filename);
string fun(int offset,vector<string>& words);
string get_cur_offset_words(int offset,const vector<string>& words,int p);
vector<string> get_cur_offset_words(int offset,const vector<string>& words,int p, int k);