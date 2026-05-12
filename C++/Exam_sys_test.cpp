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

    int getId() { return id; }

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
    Student(string n) : name(n), score(0) {}

    void addScore() { score++; }
    int getScore() { return score; }
    string getName() { return name; }
    void reset() { score = 0; }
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
        for (size_t i = 0; i < questions.size(); i++) {
            questions[i].display();
        }
    }

    void startExam(Student &s) {
        int answer;
        cout << "\n=========================\n";
        cout << " EXAM STARTED FOR " << s.getName() << endl;
        cout << "=========================\n";

        s.reset();
        for (size_t i = 0; i < questions.size(); i++) {
            questions[i].display();
            cout << "Your answer (1-4): ";
            
            if (!(cin >> answer)) { // Handle non-integer input
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Skipping.\n";
                continue;
            }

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

    int totalQuestions() { return questions.size(); }
};

// =======================================================
// TESTING FUNCTIONS 
// =======================================================

// Unit Tests
void testCorrectAnswerUT() {
    Question q(1, "What is C++?", "Language", "DB", "OS", "Browser", 1);
    if (q.check(1)) cout << "testCorrectAnswerUT passed\n";
    else cout << "testCorrectAnswerUT failed\n";
}

void testWrongAnswerUT() {
    Question q(1, "What is C++?", "Language", "DB", "OS", "Browser", 1);
    if (!q.check(2)) cout << "testWrongAnswerUT passed\n";
    else cout << "testWrongAnswerUT failed\n";
}

void testStudentScore() {
    Student s("Imma");
    s.addScore();
    if (s.getScore() == 1) cout << "testStudentScore passed\n";
    else cout << "testStudentScore failed\n";
}

void testTotalQuestions() {
    ExamSystem exam;
    exam.addQuestion(Question(1, "Q1", "A", "B", "C", "D", 1));
    if (exam.totalQuestions() == 1) cout << "testTotalQuestions passed\n";
    else cout << "testTotalQuestions failed\n";
}

// Integration Tests
void testStudentExamIntegration() {
    Student s("Mika");
    s.addScore();
    if (s.getScore() == 1) cout << "testStudentExamIntegration passed\n";
    else cout << "testStudentExamIntegration failed\n";
}

// Black-Box Tests
void testValidInput() {
    Question q(1, "Q", "A", "B", "C", "D", 1);
    if (q.check(1)) cout << "testValidInput passed\n";
}

// White-Box Tests (Renamed to avoid redefinition)
void testCorrectAnswerWT() {
    Question q(1, "Q", "A", "B", "C", "D", 1);
    if (q.check(1)) cout << "testCorrectAnswerWT passed\n";
}

// Regression Test
void testRegression() {
    Question q(1, "Q", "A", "B", "C", "D", 1);
    Question q2(2, "Q", "A", "B", "C", "D", 2);
    if (q.check(1)) cout << "testRegression passed\n";
}

// =======================================================
// ADMIN MENU
// =======================================================
void adminMenu(ExamSystem &exam) {
    int choice;
    do {
        cout << "\n===== ADMIN MENU =====\n1. Add Question\n2. View Questions\n0. Back\nChoice: ";
        cin >> choice;
        if (choice == 1) {
            int id, ans;
            string q, a, b, c, d;
            cout << "Enter Question ID: "; cin >> id;
            cin.ignore();
            cout << "Enter Question: "; getline(cin, q);
            cout << "Option 1: "; getline(cin, a);
            cout << "Option 2: "; getline(cin, b);
            cout << "Option 3: "; getline(cin, c);
            cout << "Option 4: "; getline(cin, d);
            cout << "Correct option (1-4): "; cin >> ans;
            exam.addQuestion(Question(id, q, a, b, c, d, ans));
            cout << "Question added!\n";
        } else if (choice == 2) {
            exam.showQuestions();
        }
    } while (choice != 0);
}

// =======================================================
// MAIN FUNCTION
// =======================================================
int main() {
    // Run Tests
    cout << "===== RUNNING TESTS =====\n";
    testCorrectAnswerUT();
    testWrongAnswerUT();
    testStudentScore();
    testTotalQuestions();
    testStudentExamIntegration();
    testValidInput();
    testCorrectAnswerWT();
    testRegression();
    cout << "===== TESTING COMPLETE =====\n\n";

    ExamSystem exam;
    exam.addQuestion(Question(1, "What is C++?", "Language", "Database", "OS", "Browser", 1));
    exam.addQuestion(Question(2, "Which symbol is for output?", ">>", "<<", "//", "##", 2));

    int choice;
    do {
        cout << "\n===== ONLINE EXAM SYSTEM =====\n1. Student Exam\n2. Admin Panel\n0. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            string name;
            cout << "Enter student name: ";
            cin.ignore(); // Clear buffer from choice input
            getline(cin, name);
            Student s(name);
            exam.startExam(s);
        } else if (choice == 2) {
            adminMenu(exam);
        }
    } while (choice != 0);

    return 0;
}