#ifndef CUSTMANAGEMENT_H
#define CUSTMANAGEMENT_H
#include <string>
#include <chrono>
using namespace std;

struct Customer {
    int idCustomer;
    string namaCustomer;
    chrono::steady_clock::time_point waktuKedatangan;
};

struct CustomerNode {
    Customer info;
    CustomerNode* next;
};

struct Queue {
    CustomerNode* head;
    CustomerNode* tail;
};

void createQueue(Queue &Q);
bool isEmpty(Queue Q);
void enqueue(Queue &Q, Customer data);
bool dequeue(Queue &Q, Customer &data);
bool front(Queue Q, Customer &data);
void destroy(Queue &Q);

void displayQueue(Queue Q, int batasWaktu);
int removeExpiredCustomer(Queue &Q, int batasWaktu);

struct ItemNode {
    int idMenu;
    string namaMenu;
    int jumlah;
    ItemNode* next;
};

struct OrderNode {
    int idOrder;
    string status;
    ItemNode* firstItem;
    OrderNode* next;
};

struct CustomerOrderNode {
    int idCustomer;
    string namaCustomer;
    OrderNode* firstOrder;
    CustomerOrderNode* next;
};

using MultiList = CustomerOrderNode*;

void createMultiList(MultiList &L);
CustomerOrderNode* findCustomer(MultiList L, int idCustomer);
void addCustomerRecord(MultiList &L, int idCustomer, string namaCustomer);
bool createOrder(MultiList &L, int idCustomer, string namaCustomer, int idOrder);
bool addOrderItem(MultiList L, int idCustomer, int idOrder, int idMenu, string namaMenu, int jumlah);
bool updateOrderStatus(MultiList L, int idOrder, string status);
void displayOrders(MultiList L);
void destroyMultiList(MultiList &L);

#endif
