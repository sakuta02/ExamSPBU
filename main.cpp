#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;


// Класс Employee
class Employee {

private:
    string name = "";
    int id = 0;
    double salary = 0;

public:
    Employee() = default;

    Employee(string n, int i, double s) {
        name = n;
        id = i;
        salary = s;
    }
    
    string getName() const {
        return name;
    }
    int getId() const {
        return id;
    }
    virtual double getSalary() const {
        return salary;
    }
    void setSalary(double newSalary) {
        salary = newSalary;
    }
};


// Провнрка данных
bool isValidEmployeeData(const string& name, int id, double salary) {
    if (name == "") return false;
    if (id <= 0) return false;
    if (salary < 0) return false;
    return true;
}

// Сохранение в файл
void saveToFile(Employee employees[], int size, const string& filename) {
    ofstream fout(filename);
    if (!fout) {
        cout << "Ошибка открытия файла\n";
        return;
    }

    for (int i = 0; i < size; i++) {
        Employee& emp = employees[i];
        if (emp.getId() != 0) {
            fout << emp.getId() << " " << emp.getName() << " " << emp.getSalary() << "\n";
        }
    }
    fout.close();
}

// Класс Manager
class Manager : public Employee {
private:
    string department;

public:
    Manager(string n, int i, double s, string d) : Employee(n, i, s) {
        department = d;
    }

    double getSalary() const override  {
        return Employee::getSalary() * 1.1;
    }

    string getDepartment() const {
        return department;
    }
};

// Поиск максимальной зарплаты в файле
Employee findEmployeeWithHighestSalary(const string& filename) {
    ifstream fin(filename);
    Employee best;
    double maxSalary = -56769;

    if (!fin) {
        cout << "Ошибка чтения файла\n";
        return best;
    }

    string line;
    while (getline(fin, line)) {
        istringstream iss(line);

        int id;
        string name;
        double salary;

        iss >> id >> name >> salary;

        if (salary > maxSalary) {
            maxSalary = salary;
            best = Employee(name, id, salary);
        }
    }

    fin.close();
    return best;
}


int main() {
    // Базовая часть

    Employee employees[5];

    int count = 0;
    while (count < 3) {
        string name;
        int id;
        double salary;

        cout << "Введите имя: ";
        cin >> name;
        cout << "Введите ID: ";
        cin >> id;
        cout << "Введите зарплату: ";
        cin >> salary;

        if (!isValidEmployeeData(name, id, salary)) {
            cout << "Некорректные данные, повторите ввод\n";
            continue;
        }

        employees[count] = Employee(name, id, salary);
        count++;
    }

    cout << "\nСписок сотрудников:\n";
    for (int i = 0; i < 3; i++) {
        cout << "ID: " << employees[i].getId()
             << ", Name: " << employees[i].getName()
             << ", Salary: " << employees[i].getSalary() << "\n";
    }

    saveToFile(employees, 5, "employees.txt");

    // Уровень +

    cout << "\nПолиморфизм:\n";
    Employee* staff[4];

    staff[0] = new Employee("Ме 1", 10, 50000);
    staff[1] = new Employee("Ме 2", 11, 52000);
    staff[2] = new Manager("Ме 3", 12, 60000, "IT");
    staff[3] = new Manager("Ме 4", 13, 65000, "HR");

    for (int i = 0; i < 4; i++) {
        cout << "Зарплата: " << staff[i]->getSalary() << "\n";
    }

    // Уровень ++

    Employee best = findEmployeeWithHighestSalary("employees.txt");
    cout << "\nСотрудник с максимальной зарплатой:\n";
    cout << "ID: " << best.getId() << ", Name: " << best.getName() << ", Salary: " << best.getSalary() << "\n";
}