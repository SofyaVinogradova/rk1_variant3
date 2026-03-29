#include <atomic>
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>
using namespace std;

struct Zone {
    mutex mtx;
    condition_variable cv_need_refill; 
    condition_variable cv_refill_done; 
    atomic<int> quantity{ 0 };
    const int min_level = 3;  
};

void checker(Zone zones[2], int zone_id) {
    for (int round = 0; round < 5; ++round) {
        Zone& z = zones[zone_id];
        unique_lock<mutex> lk(z.mtx);
        int q = z.quantity.load(memory_order_acquire);
        cout << "[проверка] зона " << zone_id << ", остаток: " << q << "\n";

        if (q < z.min_level) {
            z.cv_need_refill.notify_one();           
            z.cv_refill_done.wait(lk);              
        }
        lk.unlock();
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}

void filler(Zone zones[2], int zone_id) {
    for (;;) {
        Zone& z = zones[zone_id];
        unique_lock<mutex> lk(z.mtx);
        z.cv_need_refill.wait(lk, [&] {
            return z.quantity.load(memory_order_acquire) < z.min_level;
            });

        int added = 10;
        z.quantity.fetch_add(added, memory_order_acq_rel);
        cout << "[пополнение] зона " << zone_id
            << " +" << added << " -> " << z.quantity.load() << "\n";

        z.cv_refill_done.notify_one();  

        if (z.quantity.load() > 100) break;  
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    Zone zones[2];
    zones[0].quantity = 2;
    zones[1].quantity = 5;

    thread t_check0(checker, zones, 0);
    thread t_fill0(filler, zones, 0);
    thread t_check1(checker, zones, 1);
    thread t_fill1(filler, zones, 1);

    t_check0.join();
    t_check1.join();
    t_fill0.join();
    t_fill1.join();
    return 0;
}