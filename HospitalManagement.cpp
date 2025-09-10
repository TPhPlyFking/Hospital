//Author: Tran Phat
//ID Student: 24110119
//Last update: 27/09/2025
//Project: Hospital Management System

#include <iostream>
#include <string>
using namespace std;
//CLASS Appointments
class Appointments {
private:
    string date;       // Ngay hen
    string time;       // Gio hen
    string IDDoctor;   // Ma bac si phu trach
    string namePatien; // Ten benh nhan
    string reason;     // Ly do kham
    string status;     // Trang thai: scheduled, completed, canceled
public:
    // Ham khoi tao mac dinh
    Appointments() {
        date = time = IDDoctor = namePatien = reason = status = "";
    }
    // Ham khoi tao co tham so
    Appointments(string d, string t, string ID, string n, string r, string s) {
        date = d;
        time = t;
        IDDoctor = ID;
        namePatien = n;
        reason = r;
        status = s;
    }
    // In thong tin lich hen
    void displayInfo() {
        cout << "Benh nhan " << namePatien 
             << " co cuoc hen vao ngay: " << date
             << ", luc: " << time 
             << " voi nguyen nhan: " << reason << '\n';
        cout << "Status: " << status << '\n';
    }
    string getIDDoctor() { return IDDoctor; }   // Lay ID bac si
    void setStatus(string s) { status = s; }    // Cap nhat trang thai
};

// DANH SACH TOAN CUC 
// Mang tinh de luu tat ca lich hen (thay cho vector)
// appointmentCount dung de dem so luong lich hen hien co
Appointments appointments[100];
int appointmentCount = 0;


// CLASS Patients 
class Patients {
protected:
    string name;   // Ten benh nhan
    string ID;     // Ma benh nhan
    int age;       // Tuoi
    string medicalHistory[50]; // Lich su benh (mang tinh)
    int mhCount;               // So luong benh trong lich su
public:
    // Ham khoi tao co tham so
    Patients(string n, string id, int a, string mhArr[] = {}, int mhC = 0) {
        name = n;
        ID = id;
        age = a;
        mhCount = mhC;
        for (int i = 0; i < mhC; i++) {
            medicalHistory[i] = mhArr[i];
        }
    }
    // Ham khoi tao mac dinh
    Patients() {
        name = "";
        ID = "";
        age = 0;
        mhCount = 0;
    }
    // In thong tin benh nhan
    void displayInfo() {
        cout << "Benh nhan: \n";
        cout << "Ten: " << name << '\n';
        cout << "ID: " << ID << '\n';
        cout << "Tuoi: " << age << '\n';
    }
    // Cac ham getter
    string getname() { return name; }
    int getAge() { return age; }
    string getID() { return ID; }

    // Cap nhat lich su benh
    void updateMH(string newHM) {
        if (mhCount < 50) {
            medicalHistory[mhCount++] = newHM; // them benh moi vao mang
            cout << "Da cap nhat lich su benh cua " << name << ": " << newHM << '\n';
        }
    }
    // Len lich hen moi
    void scheduleAppointment(string date, string time, string IDDoctor, string reason, string status) {
        if (appointmentCount < 100) { // kiem tra con cho trong mang khong
            appointments[appointmentCount++] = Appointments(date, time, IDDoctor, name, reason, status);
            cout << "Da len lich hen cho " << name << " vao ngay: " << date << ", luc: " << time << '\n';
        }
    }
    // Hien thi lich su benh
    void showMH() {
        cout << "Danh sach benh tien su cua " << name << ": \n";
        for (int i = 0; i < mhCount; i++) {
            cout << medicalHistory[i] << '\n';
        }
    }
};


// CLASS Doctor 
class Doctor {
private:
    string name;      // Ten bac si
    string ID;        // Ma bac si
    string specialty; // Chuyen khoa
    Appointments apm[100]; // Mang lich hen rieng cua bac si
    int apmCount;           // So lich hen cua bac si
    // Ham tai lai danh sach hen cho bac si tu mang toan cuc
    void loadAppointment() {
        apmCount = 0;
        for (int i = 0; i < appointmentCount; i++) {
            if (appointments[i].getIDDoctor() == ID) {
                apm[apmCount++] = appointments[i];
            }
        }
    }
public:
    Doctor(string n, string id, string s) {
        name = n;
        ID = id;
        specialty = s;
        apmCount = 0;
        loadAppointment();
    }
    // In danh sach lich hen
    void showAppointments() {
        loadAppointment();
        cout << "Danh sach lich hen cua bac si " << name << " (ID: " << ID << "):\n";
        for (int i = 0; i < apmCount; i++) {
            cout << i + 1 << ". ";
            apm[i].displayInfo();
        }
    }
    // Cap nhat trang thai cua 1 cuoc hen
    void updateStatus(string status) {
        loadAppointment();
        int order;
        // Nhap so thu tu hop le
        do {
            cout << "Ban muon cap nhat trang thai cua cuoc hen thu: ";
            cin >> order;
        } while (order < 1 || order > apmCount);

        // Cap nhat trong danh sach rieng cua bac si
        apm[order - 1].setStatus(status);

        // Dong bo lai vao mang tong
        int count = 0;
        for (int i = 0; i < appointmentCount; i++) {
            if (appointments[i].getIDDoctor() == ID) {
                count++;
                if (count == order) {
                    appointments[i].setStatus(status);
                    break;
                }
            }
        }
        cout << "Da cap nhat trang thai cho lich hen.\n";
        showAppointments();
    }
    // In thong tin bac si
    void displayInfo() {
        cout << "Bac si: " << name << '\n';
        cout << "ID: " << ID << '\n';
        cout << "Chuyen khoa: " << specialty << '\n';
    }
};


// CLASS ChronicPatient 
class ChronicPatient : public Patients {
public:
    ChronicPatient(string n, string id, int a, string mhArr[] = {}, int mhC = 0)
        : Patients(n, id, a, mhArr, mhC) {}
    ChronicPatient() : Patients("", "", 0) {}
    void displayIF() {
        cout << "Benh nhan man tinh:\n";
        displayInfo();
    }
};


// CLASS AcutePatient 
class AcutePatient : public Patients {
private:
    string symptom; // trieu chung dac trung
public:
    AcutePatient(string n, string id, int a, string mhArr[] = {}, int mhC = 0, string s = "")
        : Patients(n, id, a, mhArr, mhC), symptom(s) {}
    AcutePatient() : Patients("", "", 0), symptom("") {}
    void displayIF() {
        cout << "Benh nhan cap tinh:\n";
        displayInfo();
        cout << "Trieu chung: " << symptom << '\n';
    }
};


// HAM MAIN 
int main() {
    // 1. Tao benh nhan thuong
    string mh1[] = {"Sot", "Non"};
    Patients p1("Nhien", "BN001", 20, mh1, 2);
    p1.displayInfo();
    p1.updateMH("Dau dau");
    p1.showMH();
    cout << "--------------------------\n";

    // 2. Tao benh nhan man tinh
    string mh2[] = {"Tieu duong"};
    ChronicPatient c1("Phat", "BN002", 45, mh2, 1);
    c1.displayIF();
    c1.updateMH("Huyet ap cao");
    c1.showMH();
    cout << "--------------------------\n";

    // 3. Tao benh nhan cap tinh
    AcutePatient a1("Trang", "BN003", 30, {}, 0, "Sot cao");
    a1.displayIF();
    a1.updateMH("Viem hong");
    a1.showMH();
    cout << "--------------------------\n";

    // 4. Dat lich hen cho cac benh nhan
    p1.scheduleAppointment("12/09/2025", "09:00", "BS01", "Kham dinh ky", "scheduled");
    c1.scheduleAppointment("13/09/2025", "10:00", "BS01", "Kham tieu duong", "scheduled");
    a1.scheduleAppointment("14/09/2025", "14:00", "BS02", "Kham sot", "scheduled");
    cout << "--------------------------\n";

    // 5. Tao bac si va xem lich hen
    Doctor d1("Mai Mai La Bao Lau", "BS01", "Noi khoa");
    d1.displayInfo();
    d1.showAppointments();
    cout << "--------------------------\n";

    Doctor d2("Mai Viet Thanh", "BS02", "Nhi khoa");
    d2.displayInfo();
    d2.showAppointments();
    cout << "--------------------------\n";

    // 6. Cap nhat trang thai lich hen
    cout << ">>> Bac si 1 cap nhat trang thai hen:\n";
    d1.updateStatus("completed");
    cout << "--------------------------\n";

    cout << ">>> Bac si 2 cap nhat trang thai hen:\n";
    d2.updateStatus("canceled");
    cout << "--------------------------\n";

    return 0;
}
