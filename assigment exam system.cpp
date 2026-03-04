#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

class Exam 
{
protected:
    string examID;
    string subject;
    int duration;

public:
    Exam(string id, string sub, int dur) 
	{
        examID = id;
        subject = sub;
        duration = dur;
    }

    virtual double gradeExam() = 0;

    void displayInfo() 
	{
        cout << "Exam ID: " << examID << endl;
        cout << "Subject: " << subject << endl;
        cout << "Duration: " << duration << " minutes" << endl;
    }

    virtual ~Exam() {}
};

class MultipleChoiceExam : public Exam 
{
private:
    vector<string> questions;
    int correctAnswers;

public:
    MultipleChoiceExam(string id, string sub, int dur, int correct)
        : Exam(id, sub, dur) 
		{
        correctAnswers = correct;
    }

    void addQuestion(string q) 
	{
        questions.push_back(q);
    }

    double gradeExam() 
	{
        if (questions.size() == 0)
            throw runtime_error("No questions added!");
        if (correctAnswers > questions.size())
            throw runtime_error("Correct answers exceed total questions!");
        return (double(correctAnswers) / questions.size()) * 100;
    }

    ~MultipleChoiceExam() 
	{
        questions.clear();
    }
};

class EssayExam : public Exam 
{
private:
    string topic;
    double score;

public:
    EssayExam(string id, string sub, int dur, string tp, double sc)
        : Exam(id, sub, dur) 
		{
        topic = tp;
        score = sc;
    }

    double gradeExam() 
	{
        if (score < 0 || score > 100)
            throw invalid_argument("Invalid essay score!");
        return score;
    }

    ~EssayExam() {}
};

int main() 
{
    try {
        MultipleChoiceExam mc("EX101", "Programming", 90, 3);
        mc.addQuestion("Q1");
        mc.addQuestion("Q2");
        mc.addQuestion("Q3");

        cout << "---- MULTIPLE CHOICE EXAM ----" << endl;
        mc.displayInfo();
        cout << "Grade: " << mc.gradeExam() << "%" << endl;

        cout << endl;

        EssayExam essay("EX102", "Software Engineering", 120, "OOP Principles", 85);
        cout << "---- ESSAY EXAM ----" << endl;
        essay.displayInfo();
        cout << "Grade: " << essay.gradeExam() << "%" << endl;
    }

    catch (exception &e) 
	{
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}