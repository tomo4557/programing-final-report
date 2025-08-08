#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <iomanip>

using namespace std;

class Student {
public:
    Student(int id, const string& name) : studentId(id), name(name) {}

    void addGrade(const string& subject, int score) {
        grades[subject] = score;
    }

    double Average() const {
        if (grades.empty()) {
            return 0.0;
        }
        int total = 0;
        for (const auto& pair : grades) {
            total += pair.second;
        }
        return static_cast<double>(total) / grades.size();
    }

    void print() const {
        cout << "ID: " << studentId << "\tName: " << name;
        cout << "\tScores: [";
        for (auto it = grades.begin(); it != grades.end(); ++it) {
            cout << it->first << ": " << it->second;
            if (next(it) != grades.end()) {
                cout << ", ";
            }
        }
        cout << "]";
        cout << "\tAverage: " << fixed << setprecision(2) << Average() << endl;
    }

    string getName() const {
        return name;
    }

    const map<string, int>& getGrades() const {
        return grades;
    }

private:
    int studentId;
    string name;
    map<string, int> grades;
};

class System {
public:
    void loadFile(const string& filename) {
        students.clear();
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "ファイルが見つからない" << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string segment;
            vector<string> segments;

            while (getline(ss, segment, ',')) {
                segments.push_back(segment);
            }

            if (segments.size() < 2) continue;

            int id = stoi(segments[0]);
            string name = segments[1];

            Student newStudent(id, name);

            for (size_t i = 2; i + 1 < segments.size(); i += 2) {
                string subject = segments[i];
                int score = stoi(segments[i + 1]);
                newStudent.addGrade(subject, score);
            }
            students.push_back(newStudent);
        }
    }

    void printAll() const {
        cout << "--- 成績データ一覧 ---" << endl;
        for (const auto& student : students) {
            student.print();
        }
    }

    void printTop() const {
        map<string, pair<string, int>> topScores;

        for (const auto& student : students) {
            for (const auto& gradePair : student.getGrades()) {
                const string& subject = gradePair.first;
                int score = gradePair.second;
                const string& studentName = student.getName();

                if (topScores.find(subject) == topScores.end() || score > topScores[subject].second) {
                    topScores[subject] = { studentName, score };
                }
            }
        }

        cout << "\n--- 教科別 最高得点者 ---" << endl;
        for (const auto& topPair : topScores) {
            cout << topPair.first << endl;
            cout << "  -> Name: " << topPair.second.first;
            cout << ", Score: " << topPair.second.second << endl;
        }
    }

private:
    vector<Student> students;
};

int main() {
    System manager;
    manager.loadFile("grades.csv");

    manager.printAll();

    manager.printTop();

    return 0;
}