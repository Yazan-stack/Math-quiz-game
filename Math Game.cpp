#include <iostream>
using namespace std;
#include <cstdlib>
#include <ctime>
#include <string>
enum enQuizzLevels {
    Easy = 1,
    Medium = 2,
    Hard = 3,
    mix = 4
};
enum enOperations {
    Addition = 1,
    Subtraction = 2,
    Multiplication = 3,
    Division = 4,
    Mix = 5
};

struct stQuizzInfo {
    int NumberOfQuestions;
    int Score;
    int WrongAnswers;
    enQuizzLevels Level;
    enOperations Operation;
};

int ReadNumber(string MSG) {
    int Number;
    cout << MSG;
    cin >> Number;
    return Number;
}

int RandomNumber(int From, int To)
{
    int randNum = rand() % (To - From + 1) + From;
    return randNum;
}

void PrintLevelHeader() {
    cout << "Select Level:\n1. Easy\n2. Medium\n3. Hard\n4. Mix\n";
}

void PrintOperationHeader() {
    cout << "Select Operation:\n1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Mix\n";
}

void QuestionNumber(int RoundNum, int TotalRounds) {
    cout << "Question  [" << RoundNum << "/" << TotalRounds << "]" << endl << endl;
}

void GenerateNumbers(int& Num1, int& Num2, enQuizzLevels Level) {
    switch (Level) {
    case Easy:
        Num1 = RandomNumber(1, 10);
        Num2 = RandomNumber(1, 10);
        break;
    case Medium:
        Num1 = RandomNumber(10, 50);
        Num2 = RandomNumber(10, 50);
        break;
    case Hard:
        Num1 = RandomNumber(50, 100);
        Num2 = RandomNumber(50, 100);
        break;
    case mix:
        Num1 = RandomNumber(1, 100);
        Num2 = RandomNumber(1, 100);
        break;
    }
}

char GenerateOperation(enOperations Operation) {
    char Op;
    switch (Operation) {
    case Addition:
        Op = '+';
        break;
    case Subtraction:
        Op = '-';
        break;
    case Multiplication:
        Op = '*';
        break;
    case Division:
        Op = '/';
        break;
    case Mix:
        int RandOp = RandomNumber(1, 4);
        switch (RandOp) {
        case Addition:
            Op = '+';
            break;
        case Subtraction:
            Op = '-';
            break;
        case Multiplication:
            Op = '*';
            break;
        case Division:
            Op = '/';
            break;
        }
        break;
    }
    return Op;
}

int CalculateAnswer(int Num1, int Num2, char Op) {
    int Answer;
    switch (Op) {
    case '+':
        Answer = Num1 + Num2;
        break;
    case '-':
        Answer = Num1 - Num2;
        break;
    case '*':
        Answer = Num1 * Num2;
        break;
    case '/':
        Answer = Num1 / Num2;
        break;
    }
    return Answer;
}

bool CheckAnswer(int UserAnswer, int CorrectAnswer) {
    if (UserAnswer == CorrectAnswer) return true;
    else return false;
}

string printAnswerStatus(bool AnswerStatus) {
    if (AnswerStatus) return "Correct";
    else return "Wrong";
}

void SystemColorBasedOnAnswerStatus(bool AnswerStatus) {
    if (AnswerStatus) system("Color 2F");
    else {
        system("Color 4F");
        cout << "\a";
    }
}

void ShowFinalResults(stQuizzInfo Quizz) {
    cout << "Your Score is: " << Quizz.Score << endl;
    cout << "Your Wrong Answers: " << Quizz.WrongAnswers << endl;
    if (Quizz.Score == Quizz.NumberOfQuestions) {
        cout << "Excellent, You are a Genius!" << endl;
    }
    else if (Quizz.Score >= Quizz.NumberOfQuestions / 2) {
        cout << "Good, You can do better!" << endl;
    }
    else {
        cout << "You need more practice!" << endl;
    }
}

void PrintQuestion(int Num1, int Num2, char Op) {
    cout << Num1 << "\n " << Num2 << " " << Op;
    cout << "\n_____\n";
}

bool PlayAgain() {
    char UserInput;
    cout << "Do you want to play again? (y/n): ";
    cin >> UserInput;
    if (UserInput == 'y' || UserInput == 'Y') return true;
    else return false;
}


stQuizzInfo ReadQuizzInfo() {
    stQuizzInfo Quizz;
    Quizz.NumberOfQuestions = ReadNumber("Enter Number of Questions: ");
    PrintLevelHeader();
    Quizz.Level = (enQuizzLevels)ReadNumber("Enter Level (1-4): ");
    PrintOperationHeader();
    Quizz.Operation = (enOperations)ReadNumber("Enter Operation (1-5): ");
    Quizz.Score = 0;
    Quizz.WrongAnswers = 0;
    return Quizz;
}

void Grader(bool AnswerStatus, stQuizzInfo& Quizz) {
    if (AnswerStatus) Quizz.Score++;
    else Quizz.WrongAnswers++;

}


void StartQuizz() {
    do {
        stQuizzInfo Quizz;
        Quizz = ReadQuizzInfo();
        for (int i = 1; i <= Quizz.NumberOfQuestions; i++) {
            int Num1, Num2;
            GenerateNumbers(Num1, Num2, Quizz.Level);
            char Op = GenerateOperation(Quizz.Operation);
            int CorrectAnswer = CalculateAnswer(Num1, Num2, Op);
            QuestionNumber(i, Quizz.NumberOfQuestions);
            PrintQuestion(Num1, Num2, Op);
            int UserAnswer = ReadNumber("Your Answer: ");
            bool AnswerStatus = CheckAnswer(UserAnswer, CorrectAnswer);
            SystemColorBasedOnAnswerStatus(AnswerStatus);
            cout << printAnswerStatus(AnswerStatus) << endl;
            Grader(AnswerStatus, Quizz);
            cout << "The Correct Answer is: " << CorrectAnswer << endl;
            cout << "----------------------------------\n";
        }
        ShowFinalResults(Quizz);
    } while (PlayAgain());
}

int main() {

    srand((unsigned)time(NULL));

    StartQuizz();

    return 0;
}