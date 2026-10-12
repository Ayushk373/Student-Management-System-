#include <iostream>
#include <fstream>
#include <map>
#include <string>
using namespace std;

// ======================================================
// BASE CLASS
// ======================================================
class Person
{
protected:
    string name;
    int age;

public:

    // Default Constructor
    Person()
    {
        name = "Unknown";
        age = 0;
    }

    // Parameterized Constructor
    Person(string n, int a)
    {
        name = n;
        age = a;
    }

    void displayPerson()
    {
        cout << "Name : " << name << endl;
        cout << "Age  : " << age << endl;
    }
};


// ======================================================
// DERIVED CLASS
// ======================================================
class Student : public Person
{
private:
    int rollNo;
    float marks[3];

public:

    // Default Constructor
    Student() : Person()
    {
        rollNo = 0;
        marks[0] = marks[1] = marks[2] = 0;
    }

    // Parameterized Constructor
    Student(int r, string n, int a,
            float m1, float m2, float m3)
        : Person(n, a)
    {
        rollNo = r;
        marks[0] = m1;
        marks[1] = m2;
        marks[2] = m3;
    }

    // Copy Constructor
    Student(const Student &s) : Person(s.name, s.age)
    {
        rollNo = s.rollNo;

        for (int i = 0; i < 3; i++)
        {
            marks[i] = s.marks[i];
        }
    }

    // Function to accept student data
    void accept()
    {
        cout << "\nEnter Roll Number: ";
        cin >> rollNo;

        cout << "Enter Name: ";
        cin >> name;

        cout << "Enter Age: ";
        cin >> age;

        cout << "Enter marks of 3 subjects:\n";

        for (int i = 0; i < 3; i++)
        {
            cin >> marks[i];

            if (marks[i] < 0 || marks[i] > 100)
            {
                throw invalid_argument("Marks must be between 0 and 100!");
            }
        }
    }

    // Calculate total
    float total()
    {
        return marks[0] + marks[1] + marks[2];
    }

    // Calculate percentage
    float percentage()
    {
        return total() / 3;
    }

    // Display student
    void display()
    {
        cout << "\n-----------------------------\n";
        cout << "Roll Number : " << rollNo << endl;
        cout << "Name        : " << name << endl;
        cout << "Age         : " << age << endl;

        cout << "Marks       : ";

        for (int i = 0; i < 3; i++)
        {
            cout << marks[i] << " ";
        }

        cout << endl;
        cout << "Total       : " << total() << endl;
        cout << "Percentage  : " << percentage() << "%" << endl;

        if (percentage() >= 40)
            cout << "Result      : PASS" << endl;
        else
            cout << "Result      : FAIL" << endl;

        cout << "-----------------------------\n";
    }

    // ==================================================
    // OPERATOR OVERLOADING
    // Adds marks of two students
    // ==================================================
    Student operator+(Student s)
    {
        Student temp;

        temp.marks[0] = marks[0] + s.marks[0];
        temp.marks[1] = marks[1] + s.marks[1];
        temp.marks[2] = marks[2] + s.marks[2];

        return temp;
    }

    // Get roll number
    int getRollNo()
    {
        return rollNo;
    }

    // Get name
    string getName()
    {
        return name;
    }
};


// ======================================================
// TEMPLATE FUNCTION
// ======================================================
template <class T>
void showValue(T value)
{
    cout << "Template Value: " << value << endl;
}


// ======================================================
// FILE HANDLING
// ======================================================
void saveToFile(Student s)
{
    ofstream file("students.txt", ios::app);

    if (!file)
    {
        cout << "File could not be opened!" << endl;
        return;
    }

    file << "Roll Number: " << s.getRollNo() << endl;
    file << "Name: " << s.getName() << endl;
    file << "Percentage: " << s.percentage() << endl;
    file << "--------------------------\n";

    file.close();

    cout << "\nStudent data saved to file successfully.\n";
}


// ======================================================
// READ FILE
// ======================================================
void readFile()
{
    ifstream file("students.txt");

    if (!file)
    {
        cout << "No file found.\n";
        return;
    }

    string line;

    cout << "\n===== STUDENT FILE DATA =====\n";

    while (getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}


// ======================================================
// MAIN FUNCTION
// ======================================================
int main()
{
    try
    {
        cout << "====================================\n";
        cout << "   STUDENT RESULT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";

        // ------------------------------------------------
        // Parameterized Constructor
        // ------------------------------------------------
        Student s1(101, "Ayush", 19, 85, 78, 90);

        cout << "\nStudent 1:";
        s1.display();


        // ------------------------------------------------
        // Parameterized Constructor
        // ------------------------------------------------
        Student s2(102, "Rahul", 20, 70, 82, 75);

        cout << "\nStudent 2:";
        s2.display();


        // ------------------------------------------------
        // Copy Constructor
        // ------------------------------------------------
        Student s3(s1);

        cout << "\nStudent 3 (Copied from Student 1):";
        s3.display();


        // ------------------------------------------------
        // Operator Overloading
        // ------------------------------------------------
        Student s4 = s1 + s2;

        cout << "\nResult after adding marks of Student 1 and Student 2:";
        cout << "\nSubject 1 Total: " << s4.percentage() * 3 << endl;


        // ------------------------------------------------
        // Template Function
        // ------------------------------------------------
        cout << "\nUsing Template Function:\n";
        showValue(s1.percentage());
        showValue(100);


        // ------------------------------------------------
        // MAP
        // ------------------------------------------------
        map<int, string> studentMap;

        studentMap[101] = "Ayush";
        studentMap[102] = "Rahul";
        studentMap[103] = "Amit";

        cout << "\n===== MAP DATA =====\n";

        for (auto x : studentMap)
        {
            cout << "Roll No: " << x.first
                 << "  Name: " << x.second << endl;
        }


        // ------------------------------------------------
        // FILE HANDLING
        // ------------------------------------------------
        saveToFile(s1);
        saveToFile(s2);

        readFile();


        // ------------------------------------------------
        // EXCEPTION HANDLING
        // ------------------------------------------------
        cout << "\nTesting Exception Handling:\n";

        float marks = 120;

        if (marks < 0 || marks > 100)
        {
            throw invalid_argument("Invalid marks entered!");
        }
    }

    catch (exception &e)
    {
        cout << "\nException Caught: "
             << e.what() << endl;
    }

    cout << "\nProgram executed successfully.\n";

    return 0;
}
