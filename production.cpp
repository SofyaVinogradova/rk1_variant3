//#include <chrono>
//#include <iostream>
//#include <semaphore>
//#include <thread>
//using namespace std;
//
//int main() {
//    setlocale(LC_ALL, "Russian");
//    binary_semaphore stage2_can_start{ 0 };  
//    binary_semaphore stage3_can_start{ 0 };  
//
//    auto load = [&] {
//        cout << "1. загрузка материала\n";
//        this_thread::sleep_for(std::chrono::milliseconds(200));
//        stage2_can_start.release();  
//        };
//
//    auto process = [&] {
//        stage2_can_start.acquire();  
//        cout << "2. обработка материала\n";
//        this_thread::sleep_for(std::chrono::milliseconds(200));
//        stage3_can_start.release();  
//        };
//
//    auto pack = [&] {
//        stage3_can_start.acquire(); 
//        cout << "3. упаковка\n";
//        this_thread::sleep_for(std::chrono::milliseconds(200));
//        };
//
//    thread t1(load);
//    thread t2(process);
//    thread t3(pack);
//
//    t1.join();
//    t2.join();
//    t3.join();
//    return 0;
//}