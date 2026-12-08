#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
using namespace std;

struct Student {
    string name;
    double marks[5];
    double total = 0;
    double percentage = 0;
    int rank = 0;
};

void calculateResult(Student &s) {
    s.total = 0;
    for (int i = 0; i < 5; i++) {
        s.total += s.marks[i];
    }
    s.percentage = s.total / 5.0;
}

void selectionSort(vector<Student> &students) {
    int n = students.size();
    for (int i = 0; i < n - 1; i++) {
        int maxIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (students[j].percentage > students[maxIndex].percentage) {
                maxIndex = j;
            }
        }
        if (maxIndex != i) {
            swap(students[i], students[maxIndex]);
        }
    }
}

void assignRanks(vector<Student> &students) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (i > 0 && students[i].percentage == students[i - 1].percentage) {
            students[i].rank = students[i - 1].rank;
        } else {
            students[i].rank = i + 1;
        }
    }
}

void displayResults(const vector<Student> &students) {
    cout << "\n========== STUDENT RESULT RANKING ==========\n";
    cout << left << setw(8) << "Rank"
         << setw(18) << "Name"
         << setw(12) << "Total"
         << setw(15) << "Percentage" << "\n";
    cout << string(53, '-') << "\n";

    for (const Student &s : students) {
        cout << left << setw(8) << s.rank
             << setw(18) << s.name
             << setw(12) << fixed << setprecision(2) << s.total
             << setw(15) << s.percentage << "%\n";
    }

    if (!students.empty()) {
        cout << "\nTopper: " << students[0].name
             << " (" << fixed << setprecision(2)
             << students[0].percentage << "%)\n";
    }
}

int main() {
    int n;
    cout << "Enter number of students: ";

    while (!(cin >> n) || n <= 0) {
        cout << "Please enter a valid positive number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    vector<Student> students(n);

    for (int i = 0; i < n; i++) {
        cout << "\nEnter details of student " << i + 1 << "\n";
        cout << "Name: ";
        cin >> ws;
        getline(cin, students[i].name);

        for (int j = 0; j < 5; j++) {
            cout << "Enter marks for subject " << j + 1 << " (0-100): ";
            while (!(cin >> students[i].marks[j]) ||
                   students[i].marks[j] < 0 ||
                   students[i].marks[j] > 100) {
                cout << "Invalid marks. Enter a value between 0 and 100: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
        calculateResult(students[i]);
    }

    selectionSort(students);
    assignRanks(students);
    displayResults(students);

    return 0;
}
