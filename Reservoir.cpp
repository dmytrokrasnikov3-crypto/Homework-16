#include <iostream>
#include <cstring>
#include <fstream>
#include <string>

class Reservoir {
private:
    char* name;
    char* type;
    double width;
    double length;
    double maxDepth;

public:
    Reservoir() : width(0), length(0), maxDepth(0) {
        name = new char[8] {"Unknown"};
        type = new char[8] {"Unknown"};
    }

    explicit Reservoir(const char* nameVal, const char* typeVal, double w, double l, double d) 
        : width(w), length(l), maxDepth(d) {
        name = new char[strlen(nameVal) + 1];
        strcpy(name, nameVal);
        type = new char[strlen(typeVal) + 1];
        strcpy(type, typeVal);
    }

    Reservoir(const Reservoir& other) {
        width = other.width;
        length = other.length;
        maxDepth = other.maxDepth;
        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);
        type = new char[strlen(other.type) + 1];
        strcpy(type, other.type);
    }

    ~Reservoir() {
        delete[] name;
        delete[] type;
    }

    double calculateSurfaceArea() const {
        return width * length;
    }

    double calculateVolume() const {
        return width * length * maxDepth;
    }

    bool isSameType(const Reservoir& other) const {
        return strcmp(this->type, other.type) == 0;
    }

    bool hasLargerSurfaceThan(const Reservoir& other) const {
        if (!isSameType(other)) {
            std::cout << "Cannot compare: different types!" << std::endl;
            return false;
        }
        return this->calculateSurfaceArea() > other.calculateSurfaceArea();
    }

    const char* getName() const { return name; }
    void setName(const char* newName) {
        delete[] name;
        name = new char[strlen(newName) + 1];
        strcpy(name, newName);
    }

    void display() const {
        std::cout << "Reservoir: " << name << " [" << type << "]\n"
        << "Dimensions: " << width << "x" << length << "m, Depth: " << maxDepth << "m\n"
        << "Surface Area: " << calculateSurfaceArea() << " m2\n"
        << "Volume: " << calculateVolume() << " m3\n" << "----------------------" << std::endl;
    }

    void saveBinary(std::ofstream& out) const {
        size_t nameLen = strlen(name) + 1;
        size_t typeLen = strlen(type) + 1;
        out.write((char*)&nameLen, sizeof(nameLen));
        out.write(name, nameLen);
        out.write((char*)&typeLen, sizeof(typeLen));
        out.write(type, typeLen);
        out.write((char*)&width, sizeof(double));
        out.write((char*)&length, sizeof(double));
        out.write((char*)&maxDepth, sizeof(double));
    }
};

void addReservoir(Reservoir*& arr, int& size, const Reservoir& res) {
    Reservoir* newArr = new Reservoir[size + 1];
    for (int i = 0; i < size; ++i) {
        newArr[i] = res;
    }
    delete[] arr;
    arr = newArr;
}

int main() {
    Reservoir sea("Black Sea", "Sea", 100000, 50000, 2212);
    Reservoir pool("Sport Center", "Pool", 25, 10, 3);
    Reservoir pool2("Garden Pool", "Pool", 10, 5, 2);

    sea.display();
    pool.display();

    if (pool.isSameType(pool2)) {
        std::cout << "Pools have the same type." << std::endl;
        if (pool.hasLargerSurfaceThan(pool2)) {
            std::cout << pool.getName() << " is larger than " << pool2.getName() << std::endl;
        }
    }

    std::ofstream outFile("reservoirs.txt");
    outFile << "Name: " << sea.getName() << ", Area: " << sea.calculateSurfaceArea() << " m2" << std::endl;
    outFile.close();

    std::cout << "\nData saved to reservoirs.txt" << std::endl;

    return 0;
}