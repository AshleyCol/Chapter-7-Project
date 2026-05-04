#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;

void getAnswers(string filename, char answers[20]);
void gradeExam(char key[20], char student[20]);
void writeReport();

char studentAnswers[20];
char answerKey[20];
vector<int> incorrectArray;


int main()
{
    string studentFile = "StudentAnswers.txt";
    string answerFile = "CorrectAnswers.txt";
    

    getAnswers(studentFile, studentAnswers);
    getAnswers(answerFile, answerKey);

    gradeExam(answerKey, studentAnswers);
    
    writeReport();

}

void getAnswers(string filename, char answers[20]) {
    ifstream inFile(filename);
    char answer;
    int counter = 0;

    if (!inFile) {
        cout << "Error opening file for reading!" << endl;

        return;
    }

    while (inFile >> answer) {
        
        answers[counter] = answer;
        ++counter;
    }

    return;
}


void gradeExam(char key[20], char student[20]) {
    for (int i = 0; i < 20; i++) {
        if (student[i] != key[i]) {
            incorrectArray.push_back(i);
        }
    }

    return;
}

void writeReport() {
    double finalScore;
    double incorrect;

    incorrect = incorrectArray.size();
    finalScore = ((20-incorrect) / 20) * 100;

    cout << "Exam Report Details" << endl;
    cout << "Number of questions missed: " << incorrect << endl;
    cout << "Missed questions and correct answers:" << endl;
    cout  << setw(4) << "Question" << setw(20) << "Correct Answer" << setw(20) << "Your Answer" << endl;

    for (int i = 0; i < incorrect; i++) {
        cout << setw(4) << incorrectArray[i] << setw(20) << answerKey[incorrectArray[i]] << setw(20) << studentAnswers[incorrectArray[i]] << endl;
    }
    
    cout << "Final Score: " << setprecision(4) << showpoint << finalScore << "%" << endl;
    if (finalScore >= 70) {
        cout << "You passed the exam.";
    }
    else {
        cout << "You failed the exam.";
    }
}