import re

def file_to_word_lst(file_name):
    result = ""
    for line in open(file_name):
        result += line
    result = re.split(r',| |\n',result)
    return result
def arr_to_dict(arr):
    result = {}
    for elm in arr:
        if elm not in result:
            result[elm] = 0
        result[elm] += 1
    return result
def print_dict(d):
    for key in d:
        print(key,d[key],sep=',')
def occr_file_to_dict(file_name):
    result = {}
    for line in open(file_name):
        if line[-1] == '\n':
            line = line[:-1]
        word,occr = line.split(',')
        result[word] = int(occr)
    return result
def check_occur_file_with_word_file(occur_file_path,word_file_path):
    occur_dict_cal =  arr_to_dict(file_to_word_lst(word_file_path))
    occur_dict_actual = occr_file_to_dict(occur_file_path)
    #print(occur_dict_cal)
    #print(occur_dict_actual)
    return occur_dict_cal == occur_dict_actual

if __name__ == "__main__":
    for i in range(1,6):
        word_file_name = "test_case.txt"
        freq_file_name = "output" + str(i) + ".txt"

        result = check_occur_file_with_word_file(freq_file_name,word_file_name)
        if result:
            print("FREQUENCY AND WORD FILE MATCH")
        else:
            print("FREQUENCY AND WORD FILE DO NOT MATCH")
