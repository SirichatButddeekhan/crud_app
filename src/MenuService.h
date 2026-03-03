#pragma once
#include <vector>
#include <string>

struct MenuItem {
    int id;
    double price;
    std::string name;
};

class Menu {
    private:
        std::vector<MenuItem> m;

    public:
        void CREATE(const MenuItem& item);
        void Read() ;
        void Delete(int id);
        void Update(int id, const MenuItem& newItem);
};