#include<iostream>
#include<fstream>
#include<string>
#include<mutex>
#include<thread>
using namespace std;	

/*
* Использование многопоточности в ООП
* 1. Создать класс Студент с полями Имя, фамилия, возраст, вуз, оценка
* конструкторы, ввод, вывод, аксессоры
* 2. Создать функцию (не метод!!!), и реализовать запись объекта в текстовый файл
* 3. Создать функцию для чтения объекта из текстового файла!
* Использовать Мьютекс для синхронизации!!!
*/

mutex mtx;

class Student {
	private:
	string name;
	string surname;
	int age;
	string university;
	double grade;
public:
	Student() : name(""), surname(""), age(0), university(""), grade(0.0) {}
	Student(string n, string s, int a, string u, double g) : name(n), surname(s), age(a), university(u), grade(g) {}
	void input() {
		cout << "Enter name: ";
		cin >> name;
		cout << "Enter surname: ";
		cin >> surname;
		cout << "Enter age: ";
		cin >> age;
		cout << "Enter university: ";
		cin >> university;
		cout << "Enter grade: ";
		cin >> grade;
	}

	void output() {
		cout << "Name: " << name << endl;
		cout << "Surname: " << surname << endl;
		cout << "Age: " << age << endl;
		cout << "University: " << university << endl;
		cout << "Grade: " << grade << endl;
	}
	string getName() { return name; }
	string getSurname() { return surname; }
	int getAge() { return age; }
	string getUniversity() { return university; }
	double getGrade() { return grade; }
};

void writeToFile(Student s) {
	lock_guard<mutex> lock(mtx);
	ofstream outFile("student.txt");
	if (outFile.is_open()) {
		outFile << s.getName() << endl;
		outFile << s.getSurname() << endl;
		outFile << s.getAge() << endl;
		outFile << s.getUniversity() << endl;
		outFile << s.getGrade() << endl;
		outFile.close();
	} else {
		cout << "Unable to open file for writing." << endl;
	}
}

void readFromFile() {
	lock_guard<mutex> lock(mtx);
	ifstream inFile("student.txt");
	if (inFile.is_open()) {
		string name, surname, university;
		int age;
		double grade;
		getline(inFile, name);
		getline(inFile, surname);
		inFile >> age;
		inFile.ignore();
		getline(inFile, university);
		inFile >> grade;
		inFile.close();
		cout << "Student information read from file:" << endl;
		cout << "Name: " << name << endl;
		cout << "Surname: " << surname << endl;
		cout << "Age: " << age << endl;
		cout << "University: " << university << endl;
		cout << "Grade: " << grade << endl;
	} else {
		cout << "Unable to open file for reading." << endl;
	}
}

int main() {
	Student s1("John", "Doe", 20, "MIT", 3.5);
	thread t1(writeToFile, s1);
	thread t2(readFromFile);
	t1.join();
	t2.join();
	return 0;
}

