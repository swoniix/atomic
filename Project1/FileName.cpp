#include<iostream>
#include<thread>
#include<mutex>
#include<Windows.h>
#include<fstream>
#include<string>
using namespace std;

mutex m;

void Write()
{
    m.lock(); // начало критической секции

    ofstream file("Log.txt", ios::trunc);
    for (int i = 0; i < 10; i++)
    {
        file << "Hello world\n";
    }
    file.close();

    m.unlock();// конец критической секции
}
void Write2()
{
    m.lock(); // начало критической секции

    ofstream file("Log.txt", ios::app); 
    for (int i = 0; i < 10; i++)
    {
        file << "Привет мир\n";
    }
    file.close();

    m.unlock();// конец критической секции
}
void Read()
{
    m.lock(); // начало критической секции

    ifstream file("Log.txt");
    string buff;
    while (!file.eof())
    {
        getline(file, buff);
        cout << buff << endl;
    }
    file.close();

    m.unlock();// конец критической секции
}
int main()
{
    setlocale(0, "ru");
    thread wr(Write);
    Sleep(100);
    thread wr2(Write2);
   /* Sleep(100);*/

    thread rd(Read);

    wr.join();
    wr2.join();
    rd.join();

    cout << "End main\n";
}