#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Student {
private:
    char* name;
    int age;
    int* marks;
    int marksCount;
    double averageMark;

    void SetAverageMark() {
        if (marksCount == 0) {
            averageMark = 0;
            return;
        }
        int sum = 0;
        for (int i = 0; i < marksCount; i++) {
            sum += marks[i];
        }
        averageMark = (double)sum / marksCount;
    }

public:
    Student() {
        name = new char[8];
        strcpy_s(name, 8, "Unknown");
        age = 18;
        marks = nullptr;
        marksCount = 0;
        averageMark = 0;
    }

    Student(const char* name, int age) : Student() {
        setName(name);
        setAge(age);
    }

    ~Student() {
        delete[] name;
        delete[] marks;
    }

    void setName(const char* newName) {
        if (newName == nullptr) return;
        delete[] name;
        int len = strlen(newName) + 1;
        name = new char[len];
        strcpy_s(name, len, newName);
    }

    void setAge(int newAge) {
        if (newAge > 0 && newAge < 120) {
            age = newAge;
        }
    }

    const char* getName() { return name; }
    int getAge() { return age; }
    int getMarksCount() { return marksCount; }
    double getAverageMark() { return averageMark; }

    void AddMark(int mark) {
        if (mark < 1 || mark > 12) return;

        int* newMarks = new int[marksCount + 1];
        for (int i = 0; i < marksCount; i++) {
            newMarks[i] = marks[i];
        }
        newMarks[marksCount] = mark;

        delete[] marks;
        marks = newMarks;
        marksCount++;

        SetAverageMark();
    }

    void Print() {
        cout << "Ім'я: " << name << endl;
        cout << "Вік: " << age << endl;
        cout << "Оцінки (" << marksCount << "): ";
        for (int i = 0; i < marksCount; i++) {
            cout << marks[i] << " ";
        }
        cout << endl;
        cout << "Середній бал: " << averageMark << endl;
    }

    void Save(const char* filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Помилка відкриття файлу!" << endl;
            return;
        }

        file << name << endl;
        file << age << endl;
        file << marksCount << endl;
        for (int i = 0; i < marksCount; i++) {
            file << marks[i] << " ";
        }
        file << endl;

        file.close();
    }

    void Load(const char* filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Файл не знайдено!" << endl;
            return;
        }

        char buffer[256];
        file.getline(buffer, 256);
        setName(buffer);

        int loadedAge;
        file >> loadedAge;
        setAge(loadedAge);

        int count;
        file >> count;

        delete[] marks;
        marks = nullptr;
        marksCount = 0;
        averageMark = 0;

        for (int i = 0; i < count; i++) {
            int m;
            file >> m;
            AddMark(m);
        }

        file.close();
    }
};

int main() {
    Student st1("Олександр", 19);
    st1.AddMark(10);
    st1.AddMark(12);
    st1.AddMark(8);

    cout << "Студент 1:" << endl;
    st1.Print();

    st1.Save("student.txt");

    Student st2;
    st2.Load("student.txt");
    cout << "\nЗчитаний з файлу Студент 2:" << endl;
    st2.Print();

    return 0;
}
