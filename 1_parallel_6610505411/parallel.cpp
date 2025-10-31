#include <iostream>
#include <iomanip>
#include <fstream>
#include <omp.h>
#include <vector>
#include <thread>
#include <cmath>
#include <locale>
//#define OUTPUT_FILE "./output/average_times.txt"
using namespace std;


struct comma_numpunct : numpunct<char> {
protected:
    char do_thousands_sep() const override { return ','; }
    string do_grouping() const override { return "\3"; }
};


void print_result(unsigned long long int n, int runs, double avg_time, int threads = 0){
    cout.imbue(locale(cout.getloc(), new comma_numpunct));
    cout << "Average time of N = " << n << ", ";

    if (threads == 0) cout << "serial, ";
    else cout << threads << " threads, ";

    cout << runs << " runs: " << avg_time << " seconds" << endl;

    return;
}


void append_result_to_file(string file_name, const vector<double>& results, unsigned long long int n){
    ofstream outputFile(file_name, ios::app);
    if (!outputFile.is_open()){
        cerr << "Error opening file!" << endl;
        return;
    }

    outputFile << n << ", [";
    for (int i = 0; i < results.size() + 1; ++i){
        if (i == results.size())
            outputFile << results[i];
        else outputFile << results[i] << ", ";
    }
    outputFile << "]" << endl;
    outputFile.close();

    return;
}


void parallel(unsigned long long int n, int runs, int threads, vector<double>& results){
    omp_set_num_threads(threads);
    double total_time = 0.0;

    for (int r = 0; r < runs; ++r){
        double start_time = omp_get_wtime();
        vector<vector<unsigned long long>> thread_factors(omp_get_max_threads());

        #pragma omp parallel
        {
            int tid = omp_get_thread_num();
            unsigned long long int limit = sqrt((double)n);

            #pragma omp for schedule(static)
            for (unsigned long long i = 1; i <= limit; ++i)
                    if (n % i == 0) thread_factors[tid].push_back(i);
        }

        total_time += omp_get_wtime() - start_time;
    }


    double avg_time = total_time / runs;
    print_result(n, runs, avg_time, threads);
    results[threads] = avg_time;

    return;
}


void serial(unsigned long long int n, int runs, vector<double>& results){
    double total_time = 0.0;

    for (int r = 0; r < runs; ++r){
        double start_time = omp_get_wtime();
        vector<unsigned long long int> v;

        unsigned long long int limit = sqrt((double)n);
        for (unsigned long long int i = 1; i <= limit; ++i)
                if (n % i == 0) v.push_back(i);

        total_time += omp_get_wtime() - start_time;
    }

    double avg_time = total_time / runs;
    print_result(n, runs, avg_time);
    results[0] = avg_time;

    return;
}


void run(unsigned long long int n, int runs, int num_threads){
    vector<double> results(num_threads + 1, -1); // results[i] = i-threads-parallel, results[0] = serial
    serial(n, runs, results);
    for (int i = 1; i < num_threads + 1; ++i)
        parallel(n, runs, i, results);
    //append_result_to_file(OUTPUT_FILE, results, n);
    return;
}


int main() {
    /*
    ofstream outputFile(OUTPUT_FILE, ios::out | ios::trunc);
    if (outputFile.is_open()) outputFile.close();
    else cerr << "Error opening file." << endl;
    */

    unsigned int num_threads = thread::hardware_concurrency();
    cout << "Hardware concurrency detected: " << num_threads << endl;

    int runs = 10;
    vector<unsigned long long int> Ns = {
        1'000'000'000'000'000'000,
        100'000'000'000'000'000,
        10'000'000'000'000'000,
        1'000'000'000'000'000,
        100'000'000'000'000,
    };
    for (const auto& N : Ns){
        run(N, runs, num_threads);
        cout << endl;
    }
    return 0;
}
