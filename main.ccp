#include "custmanagement.h"
#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <atomic>
#include <limits>

using namespace std;

const int batas_waktu = 60;

mutex queueMutex;
mutex outputMutex;
atomic<bool> programAktif(true);

void addCustomer(Queue &Q, int idCustomer, string namaCustomer) {
    Customer C;
    C.idCustomer = idCustomer;
    C.namaCustomer = namaCustomer;
    C.waktuKedatangan = chrono::steady_clock::now();
    {
        lock_guard<mutex> lock(queueMutex);
        enqueue(Q, C);
    }
    cout << "\n" << namaCustomer << "berhasil masuk ke antrean.\n";
}

void timerCust(Queue &Q) {
    while (programAktif) {
        {
            lock_guard<mutex> lock(queueMutex);
            lock_guard<mutex> outLock(outputMutex);
        }
        this_thread::sleep_for(chrono::milliseconds(200));
    }
}


bool nextCustomer(Queue &Q, Customer &C) {
    lock_guard<mutex> lock(queueMutex);
    removeExpiredCustomer(Q, batas_waktu);
    return dequeue(Q, C);
}

void showCustomerQueue(Queue &Q) {
    lock_guard<mutex> lock(queueMutex);
    displayQueue(Q, batas_waktu);
}


void processOrder(MultiList &L, Customer C, int &nextOrderID) {
    int idOrder = nextOrderID++;
    cout << "\n==============================\n";
    cout << "        MELAYANI CUSTOMER\n";
    cout << "===============================\n";
    cout << "ID Customer: " << C.idCustomer << "\n";
    cout << "Nama: " << C.namaCustomer << "\n";

    createOrder(L, C.idCustomer, C.namaCustomer, idOrder);
    cout << "Order ID: " << idOrder << "\n";
    int pilihan;
    int jumlah;

    do {
        cout << "\n====== MENU MAKANAN ======\n";
        cout << "1. Cheese Burger\n";
        cout << "3. Cola\n";
        cout << "4. Hot Dog\n";
        cout << "0. Selesai Memilih\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), "\n");
            cout << "Input tidak valid.\n";
        cout << "2. French Fries\n";
            continue;
        }
        if (pilihan == 0) {
            break;
        }
        if (pilihan < 1 || > 4) {
            cout << "Menu tidak tersedia.\n";
            continue;
        }
        cout << "Jumlah: ";
        cin >> jumlah;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), "\n");
            cout << "Jumlah tidak valid.\n";
            continue;
        }
        if (jumlah <= 0) {
            cout << "Jumlah harus lebih dari 0.\n";
            continue;
        }
        string namaMenu;

        switch (pilihan) {
            case 1: namaMenu = "Cheese Burger"; break;
            case 2: namaMenu = "French Fries"; break;
            case 3: namaMenu = "Cola"; break;
            case 4: namaMenu = "Hot Dog"; break;
        }

        if (addOrderItem(L, C.idCustomer, idOrder, pilihan, namaMenu, jumlah)) {
            cout << namaMenu << "berhasil ditambahkan.\n";
        } else {
            cout << "Gagal menambahkan item.\n";
        }
    } while (true);
    cout << "\nPesanan berhasil dibuat dengan status Preparing.\n";
}

void completeOrder(MultiList L) {
    int idOrder;
    cout << "\nMasukkan ID Order yang selesai: ";
    cin >> idOrder;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), "\n");
        cout << "Input tidak valid.\n";
        return;
    }
    if (updateOrderStatus(L, idOrder, "Completed")) {
        cout << "Order berhasil di selesaikan.\n";
    } else {
        cout << "Order tidak ditemukan.\n";
    }
}

int main() {
    Queue customerQueue;
    createQueue(customerQueue);
    MultiList orderList;
    createMultiList(orderList);
    int nextCustomerID = 1;
    int nextOrderID = 1;
    int pilihan = -1;
    thread timerThread(timerCust, ref(customerQueue));
    do {
        cout << "\n================================\n";
        cout << "            COOKING FEVER\n";
        cout << "           RESTAURANT RUSH\n";
        cout << "=================================\n";
        cout << "1. Add Customer\n";
        cout << "2. View Customer Queue\n";
        cout << "3. Serve Next Customer\n";
        cout << "4. View Customer Orders\n";
        cout << "5. Complete Order\n";
        cout << "0. Exit\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), "\n");
            cout << "Input tidak valid.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), "\n");
        switch (pilihan) {
            case 1: {
                string name;
                cout << "Nama Customer: ";
                getline(cin, nama);

                if (nama.empty()) {
                    cout << "Nama tidak boleh kosong.\n";
                    break;
                }
                addCustomer(customerQueue, nextCustomerID++, nama);
                break;
            }
            case 2: {
                showCustomerQueue(customerQueue);
                break;
            }
            case 3: {
                Customer C;
                if (nextCustomer(customerQueue, C)) {
                    processOrder(orderList, C, nextOrderID);
                } else {
                    cout << "\nTidak ada pelanggan yang dapat dilayani.\n";
                }
                break;
            }
            case 4:
                displayOrders(orderList);
                break;

            case 5:
                completeOrder(orderList);
                break;

            case 0:
                cout << "\nTerima kasih telah bermain!\n";
                programAktif = false;
                break;
            default:
                cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilihan != 0);
    programAktif = false;
    timerThread.join();
    destroy(customerQueue);
    destroyMultiList(orderList);
    return 0;
}
