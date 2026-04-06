﻿#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <semaphore>
#include <string>
#include <fstream>

using std::string;
using std::cout;
using std::endl;
using std::vector;
using std::thread;
using std::ofstream;

class Car
{
private:
    string model;
    string plates;
public:
    Car(string model, string plates) { model = model; plates = plates; }
    void nearParck() { cout << "Car near parcking" << endl; }
};



void car(int id) {
    using namespace std::chrono;

    std::cout << "Машина " << id << " подъехала и пытается припарковаться...\n";

  
    parking.acquire();
    std::cout << "Машина " << id << " припарковалась.\n";

    
    std::this_thread::sleep_for(seconds(1));

    std::cout << "Машина " << id << " уехала.\n";
    parking.release(); 
}

string fileName = "log.txt";
const int thCount = 6;
std::counting_semaphore<2> logFile(2);

string thStroke(int n) { return ("Поток " + std::to_string(n) + " записал данные"); }

void logToFile(string stroke)
{
    ofstream file(fileName, std::ios::app);
    cout << stroke << endl;
    logFile.acquire();
    file << stroke << "\n";
    logFile.release();
    file.close();
}



int arr[20];
std::counting_semaphore<2> writeToArr(2);

void initArr(int n) {
    writeToArr.acquire();
    for (size_t i = 0; i < 20; i++)
    {
        if (arr[i] == 0)
        {
            arr[i] = n;
            break;
        }

    }
    writeToArr.release();
}

int main() {
    setlocale(0, "ru");
    

    ofstream clearFile(fileName, std::ios::trunc);
    clearFile.close();

    vector<thread> logs;
    for (size_t i = 1; i <= thCount; i++)
    {
        logs.emplace_back(logToFile, thStroke(i));
    }

    for (auto& n : logs) n.join();

    for (size_t i = 0; i < 20; i++)
    {
        arr[i] = 0;
    }

  

    for (size_t i = 0; i < 4; i++)
    {
        vector<thread> arrWriters;

        for (size_t i = 1; i <= 5; i++)
        {
            arrWriters.emplace_back(initArr, i);
        }

        for (auto& n : arrWriters) n.join();
    }

    for (auto& i : arr) cout << i << "\n";

    return 0;
}