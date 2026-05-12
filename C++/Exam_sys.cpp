#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

// =======================================================
// QUESTION CLASS
// =======================================================
class Question {
private:
    int id;
    string question;
    string options[4];
    int correct;

public:
    Question(int i, string q, string a, string b, string c, string d, int ans) {
        id = i;
        question = q;
        options[0] = a;
        options[1] = b;
        options[2] = c;
        options[3] = d;
        correct = ans;
    }

    int getId() {
        return id;
    }

    void display() {
        cout << "\nQ" << id << ": " << question << endl;
        for (int i = 0; i < 4; i++) {
            cout << i + 1 << ") " << options[i] << endl;
        }
    }

    bool check(int answer) {
        return answer == correct;
    }
};

// =======================================================
// STUDENT CLASS
// =======================================================
class Student {
private:
    string name;
    int score;

public:
    Student(string n) {
        name = n;
        score = 0;
    }

    void addScore() {
        score++;
    }

    int getScore() {
        return score;
    }

    string getName() {
        return name;
    }

    void reset() {
        score = 0;
    }
};

// =======================================================
// EXAM SYSTEM CLASS
// =======================================================
class ExamSystem {
private:
    vector<Question> questions;

public:

    void addQuestion(Question q) {
        questions.push_back(q);
    }

    void showQuestions() {
        cout << "\n===== ALL QUESTIONS =====\n";
        for (int i = 0; i < questions.size(); i++) {
            questions[i].display();
        }
    }

    void startExam(Student &s) {
        int answer;

        cout << "\n=========================\n";
        cout << " EXAM STARTED FOR " << s.getName() << endl;
        cout << "=========================\n";

        s.reset();

        for (int i = 0; i < questions.size(); i++) {
            questions[i].display();

            cout << "Your answer (1-4): ";
            cin >> answer;

            // input validation
            if (answer < 1 || answer > 4) {
                cout << "Invalid choice. Skipping question.\n";
                continue;
            }

            if (questions[i].check(answer)) {
                cout << "Correct!\n";
                s.addScore();
            } else {
                cout << "Wrong!\n";
            }
        }

        cout << "\n===== RESULT =====\n";
        cout << "Student: " << s.getName() << endl;
        cout << "Score: " << s.getScore() << "/" << questions.size() << endl;
    }

    int totalQuestions() {
        return questions.size();
    }
};

// =======================================================
// ADMIN FUNCTIONS
// =======================================================
void adminMenu(ExamSystem &exam) {
    int choice;

    do {
        cout << "\n===== ADMIN MENU =====\n";
        cout << "1. Add Question\n";
        cout << "2. View Questions\n";
        cout << "0. Back\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {

            int id, ans;
            string q, a, b, c, d;

            cout << "Enter Question ID: ";
            cin >> id;

            cin.ignore();
            cout << "Enter Question: ";
            getline(cin, q);

            cout << "Option 1: ";
            getline(cin, a);

            cout << "Option 2: ";
            getline(cin, b);

            cout << "Option 3: ";
            getline(cin, c);

            cout << "Option 4: ";
            getline(cin, d);

            cout << "Correct option (1-4): ";
            cin >> ans;

            exam.addQuestion(Question(id, q, a, b, c, d, ans));
            cout << "Question added successfully!\n";
        }

        else if (choice == 2) {
            exam.showQuestions();
        }

    } while (choice != 0);
}

// =======================================================
// MAIN FUNCTION
// =======================================================
int main() {

    ExamSystem exam;

    // Preloaded questions
    exam.addQuestion(Question(1,
        "What is C++?",
        "Language", "Database", "OS", "Browser", 1));

    exam.addQuestion(Question(2,
        "Which symbol is used for output in C++?",
        ">>", "<<", "//", "##", 2));

    exam.addQuestion(Question(3,
        "Which keyword is used to create class?",
        "struct", "class", "object", "define", 2));

    int choice;

    do {
        cout << "\n===== ONLINE EXAM SYSTEM =====\n";
        cout << "1. Student Exam\n";
        cout << "2. Admin Panel\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {

            string name;
            cout << "Enter student name: ";
            cin >> name;

            Student s(name);
            exam.startExam(s);
        }

        else if (choice == 2) {
            adminMenu(exam);
        }

    } while (choice != 0);

    cout << "System Closed.\n";

    return 0;
}1