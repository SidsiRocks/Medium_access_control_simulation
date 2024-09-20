import time
import threading
import subprocess
import statistics
from math import sqrt
import matplotlib.pyplot as plt
import json
from timeit import default_timer as timer
from no_occur import check_occur_file_with_word_file
import sys

def handle_server(): 
    subprocess.run(["./out/new_server"])
    return 

def handle_client(experiment_value) : 
    subprocess.run(["./out/new_client", str(experiment_value)])
    return

def run_experiment(experiment_value) :

    start_time = time.time()

    server_thread = threading.Thread(target=handle_server , args=[])
    server_thread.start()


    client_thread = threading.Thread(target=handle_client , args=[experiment_value])
    client_thread.start()


    server_thread.join()
    client_thread.join()


    end_time = time.time()

    return end_time - start_time

def write_config_file(cur_configs):
    with open("config.json",'w') as config_file:
        json.dump(cur_configs,config_file)
def run_part_1_time(cur_configs):
    write_config_file(cur_configs)

    start_time = timer()
    server_process = subprocess.Popen("./out/server")
    client_process = subprocess.Popen("./out/client")

    server_process.wait()
    client_process.wait()
    end_time = timer()
    
    #simultaneously checking if any of the outputs are incorrect
    test_file_path = cur_configs["input_file"]
    is_correct = check_occur_file_with_word_file("output.txt",test_file_path)
    if not is_correct:
        print("INCORRECT VALUE FOR CONFIGS")
        print(cur_configs)
        sys.exit(-1)
    return end_time - start_time
def get_statistics(times):
    avg_time = statistics.mean(times)
    std_dev = statistics.stdev(times)
    std_err = std_dev/sqrt(len(times))
    t_value = 2.262

    margin_of_error = t_value * std_err

    lower_bound = avg_time - margin_of_error
    upper_bound = avg_time + margin_of_error

    result_dict = {
        "avg_time":avg_time,
        "lower_bound":lower_bound,
        "upper_bound":upper_bound
    }
    return result_dict
def plot_data(value,avg_times,lower_bound,upper_bound,x_lbl,y_lbl):
    #fig,ax = plt.subplots()
    plt.plot(value,avg_times)
    plt.fill_between(value,lower_bound,upper_bound,alpha=0.1)
    plt.xlabel(x_lbl)
    plt.ylabel(y_lbl)
    plt.title("2022CS11604 2022CS11612")
    plt.savefig("plot_test.png")
def get_times(fun,no_times):
    times_arr = []
    for i in range(no_times):
        cur_time = fun()
        print("adding cur_time:",cur_time)
        times_arr.append(cur_time)
    return times_arr
def write_data(avg_time,lower_bound,upper_bound,log_file_name):
    with open(log_file_name,'w') as f:
        print("AVG_TIME")
        print(avg_time,file=f)
        print("LOWER_BOUND")
        print(lower_bound,file=f)
        print("UPPER_BOUND")
        print(upper_bound,file=f)
def plot_part_1():
    p_lower = 1
    p_upper = 10
    p_range = list(range(p_lower,p_upper+1))
    test_config_dict = {
        "server_ip" : "127.0.0.1",
        "server_port" : 8080,
        "k" : 10,
        "input_file" : "test_case.txt",
        "num_clients" : 5
    }
    avg_arr = []
    lower_arr = []
    upper_arr = []
    for p in p_range:
        test_config_dict["p"] = p
        cur_times = get_times(lambda : run_part_1_time(test_config_dict),10)
        print("cur_times is:",cur_times)
        stat_dict = get_statistics(cur_times)
        
        avg_time = stat_dict["avg_time"]
        lower_bound = stat_dict["lower_bound"]
        upper_bound = stat_dict["upper_bound"]
        avg_arr.append(avg_time)
        lower_arr.append(lower_bound)
        upper_arr.append(upper_bound)
    plot_data(p_range,avg_arr,lower_arr,upper_arr,"p","avg_time")
    write_data(avg_arr,lower_arr,upper_arr,"plot_log.txt")
def main() :
    experiment_values = list(range(1,34,4))
    number_of_experiments = len(experiment_values)
    x = []
    y = []
    lb = []
    ub = []
    for i in experiment_values : 
        number_of_iterations = 10
        times = []
        for j in range(number_of_iterations) : 
            times.append(run_experiment(i))

        stat_dict = get_statistics(times)
        avg_time = stat_dict["avg_time"]
        lower_bound = stat_dict["lower_bound"]
        upper_bound = stat_dict["upper_bound"]
        
        x.append(i)
        y.append(avg_time)
        lb.append(lower_bound)
        ub.append(upper_bound)
    
    plot_data(x,y,lb,up)

    
    

if __name__ == "__main__":
    time_taken = plot_part_1()
    print("time_taken:",time_taken)
#main()