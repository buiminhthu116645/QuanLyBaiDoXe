#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class Vehicle {
private:
    int vehicleID;
    string vehicleType;
    string entryTime;
    int parkingDuration;
    double parkingFee;

public:
    Vehicle() {
        vehicleID = 0;
        vehicleType = "";
        entryTime = "";
        parkingDuration = 0;
        parkingFee = 0.0;
    }

    Vehicle(int id, const string& type, const string& time, int duration) {
        vehicleID = id;
        vehicleType = type;
        entryTime = time;
        parkingDuration = duration;
        calculateFee();
    }

    int getVehicleID() const { return vehicleID; }
    string getVehicleType() const { return vehicleType; }
    string getEntryTime() const { return entryTime; }
    int getParkingDuration() const { return parkingDuration; }
    double getParkingFee() const { return parkingFee; }

    void setVehicleID(int id) { vehicleID = id; }
    void setVehicleType(const string& type) { vehicleType = type; }
    void setEntryTime(const string& time) { entryTime = time; }
    void setParkingDuration(int duration) { 
        parkingDuration = duration; 
        calculateFee();
    }

    void calculateFee() {
        double rate = 5000.0;
        if (vehicleType == "O to" || vehicleType == "o to") {
            rate = 15000.0;
        } else if (vehicleType == "Xe tai" || vehicleType == "xe tai") {
            rate = 25000.0;
        }
        parkingFee = rate * parkingDuration;
    }

    void display() const {
        cout << "  - Ma xe: " << vehicleID 
             << " | Loai: " << vehicleType 
             << " | Gio vao: " << entryTime 
             << " | Thoi gian: " << parkingDuration << "h"
             << " | Phi: " << fixed << setprecision(0) << parkingFee << " VND\n";
    }
};

class ParkingLot {
private:
    int parkID;
    char size;
    int capacity;
    int currentVehicleCount;
    Vehicle** vehicles;

    void clearMemory() {
        if (vehicles != nullptr) {
            for (int i = 0; i < currentVehicleCount; i++) {
                delete vehicles[i];
                vehicles[i] = nullptr;
            }
            delete[] vehicles;
            vehicles = nullptr;
        }
    }

public:
    ParkingLot(int id, char s) {
        parkID = id;
        size = toupper(s);
        currentVehicleCount = 0;

        if (size == 'S') capacity = 1;
        else if (size == 'M') capacity = 2;
        else capacity = 3;

        vehicles = new Vehicle*[capacity];
        for (int i = 0; i < capacity; i++) {
            vehicles[i] = nullptr;
        }
    }

    ~ParkingLot() {
        clearMemory();
    }

    ParkingLot(const ParkingLot& other) {
        parkID = other.parkID;
        size = other.size;
        capacity = other.capacity;
        currentVehicleCount = other.currentVehicleCount;

        vehicles = new Vehicle*[capacity];
        for (int i = 0; i < capacity; i++) {
            if (i < currentVehicleCount && other.vehicles[i] != nullptr) {
                vehicles[i] = new Vehicle(*(other.vehicles[i]));
            } else {
                vehicles[i] = nullptr;
            }
        }
    }

    ParkingLot& operator=(const ParkingLot& other) {
        if (this == &other) return *this;

        clearMemory();

        parkID = other.parkID;
        size = other.size;
        capacity = other.capacity;
        currentVehicleCount = other.currentVehicleCount;

        vehicles = new Vehicle*[capacity];
        for (int i = 0; i < capacity; i++) {
            if (i < currentVehicleCount && other.vehicles[i] != nullptr) {
                vehicles[i] = new Vehicle(*(other.vehicles[i]));
            } else {
                vehicles[i] = nullptr;
            }
        }
        return *this;
    }

    void resize(int newCapacity) {
        Vehicle** newVehicles = new Vehicle*[newCapacity];
        
        for (int i = 0; i < newCapacity; i++) {
            newVehicles[i] = nullptr;
        }

        for (int i = 0; i < currentVehicleCount; i++) {
            newVehicles[i] = vehicles[i];
        }

        delete[] vehicles;

        vehicles = newVehicles;
        capacity = newCapacity;
        cout << "  [Thong bao] Bai do " << parkID << " da mo rong suc chua len: " << capacity << "\n";
    }

    bool addVehicle(const Vehicle& v) {
        for (int i = 0; i < currentVehicleCount; i++) {
            if (vehicles[i]->getVehicleID() == v.getVehicleID()) {
                cout << "  [Loi] Ma xe " << v.getVehicleID() << " da ton tai trong bai!\n";
                return false;
            }
        }

        if (currentVehicleCount == capacity) {
            resize(capacity * 2);
        }

        vehicles[currentVehicleCount] = new Vehicle(v);
        currentVehicleCount++;
        return true;
    }

    bool removeVehicle(int vID) {
        int index = -1;
        for (int i = 0; i < currentVehicleCount; i++) {
            if (vehicles[i] != nullptr && vehicles[i]->getVehicleID() == vID) {
                index = i;
                break;
            }
        }

        if (index == -1) return false;

        delete vehicles[index];
        vehicles[index] = nullptr;

        for (int i = index; i < currentVehicleCount - 1; i++) {
            vehicles[i] = vehicles[i + 1];
        }

        vehicles[currentVehicleCount - 1] = nullptr;

        currentVehicleCount--;
        return true;
    }

    int getParkID() const { return parkID; }
    char getSize() const { return size; }
    int getCapacity() const { return capacity; }
    int getCurrentVehicleCount() const { return currentVehicleCount; }

    void displayLotInfo() const {
        cout << "Bai do ID: " << parkID 
             << " | Kich thuoc: " << size 
             << " | Dang do: " << currentVehicleCount << "/" << capacity << " xe\n";
    }

    void displayAllVehicles() const {
        displayLotInfo();
        if (currentVehicleCount == 0) {
            cout << "  (Bai trong)\n";
            return;
        }
        for (int i = 0; i < currentVehicleCount; i++) {
            if (vehicles[i] != nullptr) {
                vehicles[i]->display();
            }
        }
    }

    void listVehiclesByType(const string& type) const {
        for (int i = 0; i < currentVehicleCount; i++) {
            if (vehicles[i] != nullptr && vehicles[i]->getVehicleType() == type) {
                cout << "  [Bai " << parkID << "] ";
                vehicles[i]->display();
            }
        }
    }

    void getFeeStats(double& totalFee, int& totalVehicles) const {
        for (int i = 0; i < currentVehicleCount; i++) {
            if (vehicles[i] != nullptr) {
                totalFee += vehicles[i]->getParkingFee();
                totalVehicles++;
            }
        }
    }
};

class SystemInterface {
private:
    int lotCapacity;
    int currentLotCount;
    ParkingLot** parkingLots;

    void clearSystemMemory() {
        if (parkingLots != nullptr) {
            for (int i = 0; i < currentLotCount; i++) {
                delete parkingLots[i];
                parkingLots[i] = nullptr;
            }
            delete[] parkingLots;
            parkingLots = nullptr;
        }
    }

    int findLotIndex(int parkID) const {
        for (int i = 0; i < currentLotCount; i++) {
            if (parkingLots[i] != nullptr && parkingLots[i]->getParkID() == parkID) {
                return i;
            }
        }
        return -1;
    }

public:
    SystemInterface() {
        lotCapacity = 5;
        currentLotCount = 0;
        parkingLots = new ParkingLot*[lotCapacity];
        for (int i = 0; i < lotCapacity; i++) {
            parkingLots[i] = nullptr;
        }
    }

    ~SystemInterface() {
        clearSystemMemory();
        cout << "\n[He thong] Da giai phong 100% bo nho Heap an toan!\n";
    }

    SystemInterface(const SystemInterface& other) {
        lotCapacity = other.lotCapacity;
        currentLotCount = other.currentLotCount;

        parkingLots = new ParkingLot*[lotCapacity];
        for (int i = 0; i < lotCapacity; i++) {
            if (i < currentLotCount && other.parkingLots[i] != nullptr) {
                parkingLots[i] = new ParkingLot(*(other.parkingLots[i]));
            } else {
                parkingLots[i] = nullptr;
            }
        }
    }

    SystemInterface& operator=(const SystemInterface& other) {
        if (this == &other) return *this;

        clearSystemMemory();

        lotCapacity = other.lotCapacity;
        currentLotCount = other.currentLotCount;

        parkingLots = new ParkingLot*[lotCapacity];
        for (int i = 0; i < lotCapacity; i++) {
            if (i < currentLotCount && other.parkingLots[i] != nullptr) {
                parkingLots[i] = new ParkingLot(*(other.parkingLots[i]));
            } else {
                parkingLots[i] = nullptr;
            }
        }
        return *this;
    }

    void resizeSystem(int newCapacity) {
        ParkingLot** newLots = new ParkingLot*[newCapacity];
        for (int i = 0; i < newCapacity; i++) {
            newLots[i] = nullptr;
        }

        for (int i = 0; i < currentLotCount; i++) {
            newLots[i] = parkingLots[i];
        }

        delete[] parkingLots;
        parkingLots = newLots;
        lotCapacity = newCapacity;
        cout << "[Thong bao] He thong da mo rong suc chua bai do len: " << lotCapacity << "\n";
    }

    void createParkingLot() {
        int id;
        char s;
        cout << "Nhap ID bai do: ";
        cin >> id;

        if (findLotIndex(id) != -1) {
            cout << "[Loi] ID bai do da ton tai!\n";
            return;
        }

        cout << "Nhap kich thuoc bai (S / M / L): ";
        cin >> s;

        if (currentLotCount == lotCapacity) {
            resizeSystem(lotCapacity * 2);
        }

        parkingLots[currentLotCount] = new ParkingLot(id, s);
        currentLotCount++;
        cout << "Tao bai do thanh cong!\n";
    }

    void addVehicleToLot() {
        if (currentLotCount == 0) {
            cout << "[Loi] Chua co bai do nao trong he thong!\n";
            return;
        }

        int lotID;
        cout << "Nhap ID bai do muon gui xe: ";
        cin >> lotID;

        int idx = findLotIndex(lotID);
        if (idx == -1) {
            cout << "[Loi] Khong tim thay bai do!\n";
            return;
        }

        int vID, duration;
        string type, time;
        cout << "Nhap ma xe (so nguyen): ";
        cin >> vID;
        cin.ignore();
        cout << "Nhap loai xe (Xe may / O to / Xe tai): ";
        getline(cin, type);
        cout << "Nhap gio vao (VD: 08:30): ";
        getline(cin, time);
        cout << "Nhap thoi gian gui (gio): ";
        cin >> duration;

        Vehicle v(vID, type, time, duration);
        if (parkingLots[idx]->addVehicle(v)) {
            cout << "Them xe vao bai thanh cong!\n";
        }
    }

    void removeParkingLot() {
        if (currentLotCount == 0) {
            cout << "[Loi] He thong dang trong!\n";
            return;
        }

        int lotID;
        cout << "Nhap ID bai do can xoa: ";
        cin >> lotID;

        int idx = findLotIndex(lotID);
        if (idx == -1) {
            cout << "[Loi] Khong tim thay bai do!\n";
            return;
        }

        delete parkingLots[idx];
        parkingLots[idx] = nullptr;

        for (int i = idx; i < currentLotCount - 1; i++) {
            parkingLots[i] = parkingLots[i + 1];
        }
        parkingLots[currentLotCount - 1] = nullptr;
        currentLotCount--;

        cout << "Da xoa bai do va giai phong toan bo xe ben trong!\n";
    }

    void removeVehicleFromLot() {
        if (currentLotCount == 0) {
            cout << "[Loi] He thong dang trong!\n";
            return;
        }

        int lotID, vID;
        cout << "Nhap ID bai do: ";
        cin >> lotID;
        int idx = findLotIndex(lotID);
        if (idx == -1) {
            cout << "[Loi] Khong tim thay bai do!\n";
            return;
        }

        cout << "Nhap ma xe can lay ra: ";
        cin >> vID;
        if (parkingLots[idx]->removeVehicle(vID)) {
            cout << "Da lay xe ra khoi bai va giai phong bo nho!\n";
        } else {
            cout << "[Loi] Khong tim thay ma xe nay trong bai!\n";
        }
    }

    void displayAllLots() const {
        if (currentLotCount == 0) {
            cout << "Danh sach bai do dang trong.\n";
            return;
        }
        cout << "\n--- DANH SACH BAI DO XE ---\n";
        for (int i = 0; i < currentLotCount; i++) {
            if (parkingLots[i] != nullptr) {
                parkingLots[i]->displayLotInfo();
            }
        }
    }

    void displayVehiclesInLot() const {
        int lotID;
        cout << "Nhap ID bai do can xem: ";
        cin >> lotID;
        int idx = findLotIndex(lotID);
        if (idx == -1) {
            cout << "[Loi] Khong tim thay bai do!\n";
            return;
        }
        parkingLots[idx]->displayAllVehicles();
    }

    void listVehiclesByType() const {
        if (currentLotCount == 0) {
            cout << "He thong dang trong.\n";
            return;
        }
        string type;
        cin.ignore();
        cout << "Nhap loai xe can tim (Xe may / O to / Xe tai): ";
        getline(cin, type);

        cout << "\n--- KET QUA TIM KIEM LOAI XE: " << type << " ---\n";
        for (int i = 0; i < currentLotCount; i++) {
            if (parkingLots[i] != nullptr) {
                parkingLots[i]->listVehiclesByType(type);
            }
        }
    }

    void showAverageFee() const {
        double totalFee = 0.0;
        int totalVehicles = 0;

        for (int i = 0; i < currentLotCount; i++) {
            if (parkingLots[i] != nullptr) {
                parkingLots[i]->getFeeStats(totalFee, totalVehicles);
            }
        }

        if (totalVehicles == 0) {
            cout << "Hien chua co xe nao trong he thong de tinh phi.\n";
            return;
        }

        cout << "\n--- THONG KE PHI DO XE ---\n";
        cout << "Tong so xe dang gui: " << totalVehicles << " xe\n";
        cout << "Tong doanh thu du kien: " << fixed << setprecision(0) << totalFee << " VND\n";
        cout << "Phi trung binh moi xe: " << fixed << setprecision(0) << (totalFee / totalVehicles) << " VND\n";
    }

    void runMenu() {
        int choice;
        do {
            cout << "\n================ MENU QUAN LY BAI DO XE ================\n";
            cout << "1. Tao Bai do xe moi\n";
            cout << "2. Them xe vao bai do\n";
            cout << "3. Xoa mot Bai do xe\n";
            cout << "4. Lay xe ra khoi bai do\n";
            cout << "5. Hien thi danh sach tat ca Bai do xe\n";
            cout << "6. Hien thi danh sach xe theo bai cu the\n";
            cout << "7. Liet ke xe theo loai phuong tien\n";
            cout << "8. Tom tat phi do xe trung binh\n";
            cout << "9. Thoat chuong trinh\n";
            cout << "========================================================\n";
            cout << "Nhap lua chon cua ban: ";
            cin >> choice;

            switch (choice) {
                case 1: createParkingLot(); break;
                case 2: addVehicleToLot(); break;
                case 3: removeParkingLot(); break;
                case 4: removeVehicleFromLot(); break;
                case 5: displayAllLots(); break;
                case 6: displayVehiclesInLot(); break;
                case 7: listVehiclesByType(); break;
                case 8: showAverageFee(); break;
                case 9: cout << "Dang thoat chuong trinh...\n"; break;
                default: cout << "Lua chon khong hop le! Vui long nhap lai.\n";
            }
        } while (choice != 9);
    }
};

int main() {
    SystemInterface app;
    app.runMenu();
    return 0;
}