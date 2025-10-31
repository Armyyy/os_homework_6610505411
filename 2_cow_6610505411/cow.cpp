#include <iostream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <algorithm>

using namespace std;

size_t getRSS(pid_t pid) {
    string path = "/proc/" + to_string(pid) + "/statm";
    ifstream file(path);
    size_t total, resident;
    if (file >> total >> resident) {
        long page_size = sysconf(_SC_PAGESIZE);
        return resident * page_size;
    }
    return 0;
}

void run(int func){
    const size_t SIZE_MB = 50;
    const size_t SIZE = (SIZE_MB * 1024 * 1024) / sizeof(int);

    cout << "Allocating array of " << SIZE_MB << " MB..." << endl;
    vector<int> v(SIZE, 1);

    pid_t pid = fork();

    if (pid < 0) {
        cerr << "Fork failed!" << endl;
        return;
    }
    else if (pid == 0) {
        // Child process
        pid_t child_pid = getpid();
        cout << "[CHILD] PID = " << child_pid << endl;
        cout << "[CHILD] Initial RSS (before modify): "
             << getRSS(child_pid) / 1024 << " KB" << endl;

        // trigger COW
        switch (func){
            case 1:{
                // do nothing
                break;
            }
            case 2:{
                for (size_t i = 0; i < SIZE; ++i)
                    if (!v.empty()) v.pop_back();
                break;
            }
            case 3: {
                for (size_t i = 0; i < SIZE; ++i)
                    v.push_back(123);
                break;
            }
            case 4: {
                vector<int> v2(SIZE/2, 123);
                v.insert(v.end(), v2.begin(), v2.end());
                break;
            }
            case 5: {
                vector<int> v2(SIZE, 123);
                v.insert(v.end(), v2.begin(), v2.end());
                break;
            }
            default: {
                break;
            }
        }

        cout << "[CHILD] RSS after modification: "
             << getRSS(child_pid) / 1024 << " KB" << endl;

        exit(0);
    } else {
        // Parent process
        pid_t parent_pid = getpid();
        cout << "[PARENT] PID = " << parent_pid << endl;
        cout << "[PARENT] Initial RSS (before fork): "
             << getRSS(parent_pid) / 1024 << " KB" << endl;

        sleep(1); // child
        cout << "[PARENT] RSS while child running: "
             << getRSS(parent_pid) / 1024 << " KB" << endl;

        wait(nullptr);
        cout << "[PARENT] RSS after child exit: "
             << getRSS(parent_pid) / 1024 << " KB" << endl;
    }
}

int main() {
    for (int r=1; r <= 5; r++){
        cout << "--- start --- run: " << r << " ---------------" << endl;
        run(r);
        cout << "--- end ----- run: " << r << " ---------------" << endl << endl;
    }
    return 0;
}
