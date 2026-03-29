#include <iostream>
#include <stdio.h>
#include <cstring>

const char QUESTIONS[4][50] = {
    "Answer what is a 86x architectory?", 
    "What exactly is a 32 bit OS from a 64 bit OS?",
    "Answer what is a GPU?",
    "Which is faster, RAM or L3 cache"
};

const char ANSWERS[4][30] = {
    "a. A\nb. B\nc. C\n",
    "a. A\nb. B\nc. C\n",
    "a. A\nb. B\nc. C\n",
    "a. A\nb. B\nc. C\n",
};

const char RIGHT_ANSWERS[4][3] = {
    "a", "b", "c", "b"
};

class Trial {
    protected:

        int numOfQuestions;
        char theme[50];

    public: 

        Trial(): Trial("Programming", 4){}

        Trial(const char* theme, int numOfQuestions): numOfQuestions(numOfQuestions)
        {
            strcpy(this->theme, theme);
            printf("Trial constructor called!\n");
        }

        ~Trial()
        {
            printf("Trial destructor called!\n"); 
        }

        void Print() const
        {
            printf("Theme: %s.\nNumber of questions: %d.\n", theme, numOfQuestions);
        }
};


class Exam: public Trial {

    int userScore;

    char examType[20];

    char answers[4][30];
    char rAnswers[4][3];
    char userAnswer[4][10];

    char questions[4][50];

    public: 
        Exam(const char* theme, int numOfQuestions, const char* examType): Trial(theme, numOfQuestions) 
        {
            strcpy(this->examType, examType);
            printf("Exam constructor called!\n");
        }

        ~Exam() {
            printf("Exam destructor called!\n");
        }

        void Print() const 
        {
            Trial::Print();
            for (int i = 0; i < numOfQuestions; i++)
            {
                int num = i + 1;
                printf("Questions:\n%d. %s\n%s\n",num, questions[i],answers[i]);
            }
            printf("Exam type: %s.\n", examType);
        }

        void SetQuestions(const char questions[4][50]) 
        {
            for (int i = 0; i < numOfQuestions; i++)
            {
                strcpy(this->questions[i], questions[i]);
            }
        }

        void SetAnswers(const char answers[4][30], const char rAnswers[4][3]) 
        {
            for (int i = 0; i < numOfQuestions; i++)
            {
                strcpy(this->answers[i], answers[i]);
                strcpy(this->rAnswers[i], rAnswers[i]);
            }
        }

        void StartExam() 
        {
            printf("\n========= EXAM TYPE %s =========\nTheme: %s.\n\n", examType, theme);

            for (int i = 0; i < 4; i++)
            {
                printf("%s\n%s", questions[i], answers[i]);
                scanf("%s", userAnswer[i]);

                if(strcmp(userAnswer[i], rAnswers[i]) == 0) userScore++;
            }

            printf("========= EXAM COMPLETE =========\nUser Answers: \n");

            for (int i = 0; i < 4; i++)
            {
                printf("%s\n", userAnswer[i]);
            }

            printf("Score: %d/%d\n", userScore, numOfQuestions);
        }
};

int main()
{
    Trial trial;
    Exam test("Computer science", 4, "TEST");

    test.SetQuestions(QUESTIONS);
    test.SetAnswers(ANSWERS, RIGHT_ANSWERS);

    printf("\n========== TRIAL PRINT ==========\n");
    trial.Print();
    test.StartExam();

    printf("========= DESTRUCTORS =========\n");
    return 0;
}