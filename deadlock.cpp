#include <iostream>
#include <thread>
#include <mutex>
#include <string>
#include <chrono>

class Account {
public:
    std::string name;
    int balance;
    std::mutex mtx;

    Account(std::string n, int b) : name(n), balance(b) {}
};

void transfer(Account& from, Account& to, int amount) {
    std::cout << "Thread attempting to lock " << from.name << "..." << std::endl;
    from.mtx.lock();
    std::cout << "[LOCKED] " << from.name << " by " << std::this_thread::get_id() << std::endl;

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    std::cout << "Thread waiting for " << to.name << "..." << std::endl;
    to.mtx.lock();

    from.balance -= amount;
    to.balance += amount;

    to.mtx.unlock();
    from.mtx.unlock();
}

int main() {
    Account acc1("Account 1", 1000);
    Account acc2("Account 2", 1000);

    std::thread t1(transfer, std::ref(acc1), std::ref(acc2), 100);
    std::thread t2(transfer, std::ref(acc2), std::ref(acc1), 50);

    t1.join();
    t2.join();

    return 0;
}
