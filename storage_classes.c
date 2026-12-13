
#include <stdio.h>

// EXTERN: Shared examination setting
int exam_duration = 30;

void showAttempts()
{
    // STATIC: Retains value between function calls
    static int attempts = 0;

    attempts++;

    printf("Examination Attempts: %d\n", attempts);
}

void conductExam()
{
    // AUTO: Temporary local score
    auto int score = 0;

    int answer, correctAnswer = 2;

    printf("\n===== QUIZ =====\n");

    printf("1. Which language is used here?\n");
    printf("1. Java   2. C   3. Python\n");

    printf("Enter answer: ");
    scanf("%d", &answer);

    if (answer == correctAnswer)
        score++;

    printf("Your Score: %d\n", score);
}

void showQuestions()
{
    // REGISTER: Used for question iteration
    register int i;

    printf("\nQuestion Numbers:\n");

    for (i = 1; i <= 5; i++)
    {
        printf("Question %d\n", i);
    }
}

int main()
{
    // EXTERN: Accessing the global setting
    extern int exam_duration;

    printf("===== STORAGE CLASS DEMO =====\n");

    printf("Exam Duration: %d minutes\n", exam_duration);

    showAttempts();
    showAttempts();
    showAttempts();

    showQuestions();

    conductExam();

    return 0;
}
