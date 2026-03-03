#include "MenuService.h"
#include <iostream>
#include <algorithm> 
using namespace std;

void Menu::CREATE(const MenuItem& item) {
    m.push_back(item);
}

void Menu::Read(){
    for (const auto& item : m) {
        cout << item.id << " | " << item.price << " | " << item.name << "\n";
    }
}

void Menu::Delete(int id) {
    m.erase(
        remove_if(m.begin(), m.end(),
            [id](const MenuItem& item) { return item.id == id; }),
        m.end()
    );
}

void Menu::Update(int id, const MenuItem& newItem) {
    for (auto& item : m) {
        if (item.id == id) {
            item.price = newItem.price;
            item.name  = newItem.name;
            return;
        }
    }
}


