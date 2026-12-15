#include "cust_management.h"
#include <iostream>
#include <iomanip>

using namespace std;
g
// IMPLEMENTASI QUEUE ANTREAN PELANGGAN (LINIER)

void createQueue(Queue &Q) {
    Q.head = nullptr;
    Q.tail = nullptr;
}

bool isEmpty(Queue Q) {
    return Q.head == nullptr;
}

void enqueue(Queue &Q, Customer data) {
    CustomerNode* newNode = new CustomerNode;
    newNode->info = data;
    newNode->next = nullptr;

    if (isEmpty(Q)) {
        Q.head = newNode;
        Q.tail = newNode;
    } else {
        Q.tail->next = newNode;
        Q.tail = newNode;
    }
}

bool dequeue(Queue &Q, Customer &data) {
    if (isEmpty(Q)) {
        return false;
    }

    CustomerNode* temp = Q.head;
    data = temp->info;
    Q.head = Q.head->next;

    if (Q.head == nullptr) {
        Q.tail = nullptr;
    }

    delete temp;
    return true;
}

bool front(Queue Q, Customer &data) {
    if (isEmpty(Q)) {
        return false;
    }

    data = Q.head->info;
    return true;
}

void destroy(Queue &Q) {
    Customer dummy;
    while (dequeue(Q, dummy)) {}
}

void displayQueue(Queue Q, int batasWaktu) {
    if (isEmpty(Q)) {
        cout << "\nAntrean pelanggan sedang kosong.\n";
        return;
    }

    auto now = chrono::steady_clock::now();
    CustomerNode* curr = Q.head;
    int nomor = 1;

    cout << "\n==================== ANTREAN PELANGGAN ====================\n";
    cout << left << setw(5) << "No"
         << setw(8) << "ID"
         << setw(18) << "Nama"
         << setw(14) << "Menunggu"
         << "Sisa Waktu\n";
    cout << "-----------------------------------------------------------\n";

    while (curr != nullptr) {
        auto elapsed = chrono::duration_cast<chrono::seconds>(now - curr->info.waktuKedatangan).count();
        long long sisa = batasWaktu - elapsed;
        if (sisa < 0) {
            sisa = 0;
        }

        cout << left << setw(5) << nomor++
             << setw(8) << curr->info.idCustomer
             << setw(18) << curr->info.namaCustomer
             << setw(14) << (to_string(elapsed) + " dtk")
             << sisa << " dtk\n";

        curr = curr->next;
    }
}

int removeExpiredCustomer(Queue &Q, int batasWaktu) {
    if (isEmpty(Q)) {
        return 0;
    }

    auto now = chrono::steady_clock::now();
    CustomerNode* curr = Q.head;
    CustomerNode* prev = nullptr;
    int removedCount = 0;

    while (curr != nullptr) {
        auto elapsed = chrono::duration_cast<chrono::seconds>(now - curr->info.waktuKedatangan).count();
        if (elapsed >= batasWaktu) {
            CustomerNode* expired = curr;
            cout << "[!] Pelanggan #" << expired->info.idCustomer << " (" << expired->info.namaCustomer
                 << ") keluar karena menunggu lebih dari " << batasWaktu << " detik.\n";

            curr = curr->next;

            if (prev == nullptr) {
                Q.head = curr;
            } else {
                prev->next = curr;
            }

            if (expired == Q.tail) {
                Q.tail = prev;
            }

            delete expired;
            removedCount++;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    if (Q.head == nullptr) {
        Q.tail = nullptr;
    }

    return removedCount;
}

// IMPLEMENTASI MULTI LINKED 
void createMultiList(MultiList &L) {
    L = nullptr;
}

CustomerOrderNode* findCustomer(MultiList L, int idCustomer) {
    CustomerOrderNode* curr = L;
    while (curr != nullptr) {
        if (curr->idCustomer == idCustomer) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

void addCustomerRecord(MultiList &L, int idCustomer, string namaCustomer) {
    if (findCustomer(L, idCustomer) != nullptr) {
        return;
    }

    CustomerOrderNode* newCust = new CustomerOrderNode;
    newCust->idCustomer = idCustomer;
    newCust->namaCustomer = namaCustomer;
    newCust->firstOrder = nullptr;
    newCust->next = nullptr;

    if (L == nullptr) {
        L = newCust;
    } else {
        CustomerOrderNode* curr = L;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newCust;
    }
}

bool createOrder(MultiList &L, int idCustomer, string namaCustomer, int idOrder) {
    CustomerOrderNode* custNode = findCustomer(L, idCustomer);
    if (custNode == nullptr) {
        addCustomerRecord(L, idCustomer, namaCustomer);
        custNode = findCustomer(L, idCustomer);
        if (custNode == nullptr) {
            return false;
        }
    }

    OrderNode* checkOrder = custNode->firstOrder;
    while (checkOrder != nullptr) {
        if (checkOrder->idOrder == idOrder) {
            return false;
        }
        checkOrder = checkOrder->next;
    }

    OrderNode* newOrder = new OrderNode;
    newOrder->idOrder = idOrder;
    newOrder->status = "Menunggu";
    newOrder->firstItem = nullptr;
    newOrder->next = nullptr;

    if (custNode->firstOrder == nullptr) {
        custNode->firstOrder = newOrder;
    } else {
        OrderNode* currOrder = custNode->firstOrder;
        while (currOrder->next != nullptr) {
            currOrder = currOrder->next;
        }
        currOrder->next = newOrder;
    }

    return true;
}

bool addOrderItem(MultiList L, int idCustomer, int idOrder, int idMenu, string namaMenu, int jumlah) {
    if (jumlah <= 0) {
        return false;
    }

    CustomerOrderNode* custNode = findCustomer(L, idCustomer);
    if (custNode == nullptr) {
        return false;
    }

    OrderNode* targetOrder = custNode->firstOrder;
    while (targetOrder != nullptr && targetOrder->idOrder != idOrder) {
        targetOrder = targetOrder->next;
    }
    if (targetOrder == nullptr) {
        return false;
    }

    ItemNode* currItem = targetOrder->firstItem;
    while (currItem != nullptr) {
        if (currItem->idMenu == idMenu) {
            currItem->jumlah += jumlah;
            return true;
        }
        currItem = currItem->next;
    }

    ItemNode* newItem = new ItemNode;
    newItem->idMenu = idMenu;
    newItem->namaMenu = namaMenu;
    newItem->jumlah = jumlah;
    newItem->next = nullptr;

    if (targetOrder->firstItem == nullptr) {
        targetOrder->firstItem = newItem;
    } else {
        ItemNode* tailItem = targetOrder->firstItem;
        while (tailItem->next != nullptr) {
            tailItem = tailItem->next;
        }
        tailItem->next = newItem;
    }

    return true;
}

bool updateOrderStatus(MultiList L, int idOrder, string status) {
    CustomerOrderNode* currCust = L;
    while (currCust != nullptr) {
        OrderNode* currOrder = currCust->firstOrder;
        while (currOrder != nullptr) {
            if (currOrder->idOrder == idOrder) {
                currOrder->status = status;
                return true;
            }
            currOrder = currOrder->next;
        }
        currCust = currCust->next;
    }
    return false;
}

void displayOrders(MultiList L) {
    if (L == nullptr) {
        cout << "\nBelum ada data pesanan tersimpan.\n";
        return;
    }

    cout << "\n==================== DAFTAR PESANAN PELANGGAN ====================\n";
    CustomerOrderNode* currCust = L;
    while (currCust != nullptr) {
        cout << "\nPelanggan: " << currCust->namaCustomer << " (ID: " << currCust->idCustomer << ")\n";

        if (currCust->firstOrder == nullptr) {
            cout << "  - Belum ada order.\n";
        } else {
            OrderNode* currOrder = currCust->firstOrder;
            while (currOrder != nullptr) {
                cout << "  * Order #" << currOrder->idOrder << " | Status: " << currOrder->status << endl;

                if (currOrder->firstItem == nullptr) {
                    cout << "      (Tidak ada item)\n";
                } else {
                    ItemNode* currItem = currOrder->firstItem;
                    while (currItem != nullptr) {
                        cout << "      - [" << currItem->idMenu << "] " << currItem->namaMenu
                             << " x" << currItem->jumlah << endl;
                        currItem = currItem->next;
                    }
                }
                currOrder = currOrder->next;
            }
        }
        currCust = currCust->next;
    }
}

void destroyMultiList(MultiList &L) {
    CustomerOrderNode* currCust = L;
    while (currCust != nullptr) {
        OrderNode* currOrder = currCust->firstOrder;
        while (currOrder != nullptr) {
            ItemNode* currItem = currOrder->firstItem;
            while (currItem != nullptr) {
                ItemNode* tempItem = currItem;
                currItem = currItem->next;
                delete tempItem;
            }
            OrderNode* tempOrder = currOrder;
            currOrder = currOrder->next;
            delete tempOrder;
        }
        CustomerOrderNode* tempCust = currCust;
        currCust = currCust->next;
        delete tempCust;
    }
    L = nullptr;
}
