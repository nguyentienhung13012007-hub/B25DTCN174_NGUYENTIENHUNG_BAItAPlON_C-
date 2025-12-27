#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Entity {
public:
    virtual void input() = 0;
    virtual void display() = 0;
    virtual void update() = 0;
    virtual string getId() = 0;
    virtual ~Entity() {}
};

class ClassRoom : public Entity {
private:
    string classId;
    string className;
    string major;
    string type; // CNTT / Ngoai ngu

public:
    void input() override {
        cout << "Ma lop: ";
        getline(cin, classId);
        cout << "Ten lop: ";
        getline(cin, className);
        cout << "Chuyen nganh: ";
        getline(cin, major);
        cout << "Phan loai (CNTT / Ngoai ngu): ";
        getline(cin, type);
    }

    void display() override {
        cout << classId << " | " << className
             << " | " << major << " | " << type << endl;
    }

    void update() override {
        cout << "=== Cap nhat lop hoc ===\n";
        input();
    }

    string getId() override {
        return classId;
    }
};

class Student : public Entity {
private:
    string studentId;
    string name;
    string dob;
    string email;
    string phone;

public:
    void input() override {
        cout << "Ma sinh vien: ";
        getline(cin, studentId);
        cout << "Ten sinh vien: ";
        getline(cin, name);
        cout << "Ngay sinh: ";
        getline(cin, dob);
        cout << "Email: ";
        getline(cin, email);
        cout << "So dien thoai: ";
        getline(cin, phone);
    }

    void display() override {
        cout << studentId << " | " << name
             << " | " << dob << " | "
             << email << " | " << phone << endl;
    }

    void update() override {
        cout << "=== Cap nhat sinh vien ===\n";
        input();
    }

    string getId() override {
        return studentId;
    }
};

void showAll(vector<Entity*>& list) {
    if (list.empty()) {
        cout << "Danh sach rong!\n";
        return;
    }
    for (auto e : list) {
        e->display();
    }
}

void addNew(vector<Entity*>& list, Entity* obj) {
    obj->input();
    list.push_back(obj);
}

void deleteById(vector<Entity*>& list, string id) {
    for (int i = 0; i < list.size(); i++) {
        if (list[i]->getId() == id) {
            delete list[i];
            list.erase(list.begin() + i);
            cout << "Xoa thanh cong!\n";
            return;
        }
    }
    cout << "Khong tim thay!\n";
}

void updateById(vector<Entity*>& list, string id) {
    for (auto e : list) {
        if (e->getId() == id) {
            e->update();
            return;
        }
    }
    cout << "Khong tim thay!\n";
}
void menuEntity(vector<Entity*>& list, int type) {
    int choice;
    string id;

    do {
        cout << "\n1. Hien thi";
        cout << "\n2. Them moi";
        cout << "\n3. Xoa";
        cout << "\n4. Cap nhat";
        cout << "\n0. Quay lai\n";
        cout << "Chon: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            showAll(list);
            break;
        case 2:
            if (type == 1)
                addNew(list, new ClassRoom());
            else
                addNew(list, new Student());
            break;
        case 3:
            cout << "Nhap ma: ";
            getline(cin, id);
            deleteById(list, id);
            break;
        case 4:
            cout << "Nhap ma: ";
            getline(cin, id);
            updateById(list, id);
            break;
        }
    } while (choice != 0);
}
int main() {
    vector<Entity*> classList;
    vector<Entity*> studentList;
    int choice;

    do {
        cout << "\n===== RIKKEI EDU =====\n";
        cout << "1. Quan ly lop hoc\n";
        cout << "2. Quan ly sinh vien\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            menuEntity(classList, 1);
            break;
        case 2:
            menuEntity(studentList, 2);
            break;
        }
    } while (choice != 0);

    // Giai phong bo nho
    for (auto e : classList) delete e;
    for (auto e : studentList) delete e;

    return 0;
}

