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

void transfer(Account& acc1, Account& acc2, int amount) {
    Account* first = &acc1 < &acc2 ? &acc1 : &acc2;
    Account* second = &acc1 < &acc2 ? &acc2 : &acc1;

    std::cout << "Thread attempting to lock " << first->name << "..." << std::endl;
    first->mtx.lock();
    std::cout << "[LOCKED] " << first->name << " by " << std::this_thread::get_id() << std::endl;

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    std::cout << "Thread waiting for " << second->name << "..." << std::endl;
    second->mtx.lock();

    if (&acc1 == first) {
        acc1.balance -= amount;
        acc2.balance += amount;
    } else {
        acc2.balance -= amount;
        acc1.balance += amount;
    }

    second->mtx.unlock();
    first->mtx.unlock();
}

int main() {
    Account acc1("Account 1", 1000);
    Account acc2("Account 2", 1000);

    std::thread t1(transfer, std::ref(acc1), std::ref(acc2), 100);
    std::thread t2(transfer, std::ref(acc2), std::ref(acc1), 50);

    t1.join();
    t2.join();

    std::cout << "Final balances:\n";
    std::cout << acc1.name << ": " << acc1.balance << "\n";
    std::cout << acc2.name << ": " << acc2.balance << "\n";
    std::cout << "Transfers completed successfully." << std::endl;

    return 0;
}
