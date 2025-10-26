#include <iostream>
using namespace std;

const int SIZE = 10;

enum SlotState { EMPTY, OCCUPIED, DELETED };

struct Entry {
    string name;
    int npm;
    SlotState state;
};

int hashFunction(int npm) {
    return (npm % SIZE + SIZE) % SIZE; 
}

void initTable(Entry table[]) {
    for (int i = 0; i < SIZE; i++)
        table[i].state = EMPTY;
}

bool insert(Entry table[], string name, int npm) {
    int idx = hashFunction(npm);
    int firstDeleted = -1;

    for (int step = 0; step < SIZE; ++step) {
        int i = (idx + step) % SIZE;

        if (table[i].state == OCCUPIED && table[i].npm == npm) {
            table[i].name = name;
            return true;
        } 
        else if (table[i].state == DELETED && firstDeleted == -1) {
            firstDeleted = i;
        } 
        else if (table[i].state == EMPTY) {
            if (firstDeleted != -1) i = firstDeleted;
            table[i].name = name;
            table[i].npm = npm;
            table[i].state = OCCUPIED;
            return true;
        }
    }
    return false;
}

Entry* search(Entry table[], int npm) {
    int idx = hashFunction(npm);
    for (int step = 0; step < SIZE; ++step) {
        int i = (idx + step) % SIZE;

        if (table[i].state == EMPTY)
            return nullptr;

        if (table[i].state == OCCUPIED && table[i].npm == npm)
            return &table[i];
    }
    return nullptr;
}

bool removeKey(Entry table[], int npm) {
    Entry* e = search(table, npm);
    if (!e) return false;
    e->state = DELETED;
    return true;
}

void display(Entry table[]) {
    cout << "\nDaftar NPM Mahasiswa:\n";
    for (int i = 0; i < SIZE; ++i) {
        cout << i << ": ";
        if (table[i].state == EMPTY)
            cout << "EMPTY\n";
        else if (table[i].state == DELETED)
            cout << "DELETED\n";
        else
            cout << "(" << table[i].name << ", " << table[i].npm << ")\n";
    }
}

int main() {
    Entry table[SIZE];
    initTable(table);

    insert(table, "Manda", 2415061112);
    insert(table, "Chalisa", 2415061010);
    insert(table, "Nabila", 2415061025);

    display(table);

    Entry* hasil = search(table, 2415061010);
    if (hasil)
        cout << "\nMahasiswa dengan NPM 2415061010 ditemukan: " << hasil->name << endl;
    else
        cout << "\nNPM 110 tidak ditemukan\n";

    removeKey(table, 2415061010);
    cout << "\nSetelah menghapus NPM 2415061010:\n";
    display(table);

    return 0;
}
