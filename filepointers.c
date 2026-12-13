
#include <stdio.h>
#include <string.h>

#define MAX 20

void addQuestions()
{
    FILE *fp;
    char question[200], a[100], b[100], c[100], d[100];
    char answer;

    fp = fopen("questions.txt", "a");

    if (fp == NULL)
    {
        printf("File cannot be opened!\n");
        return;
    }

    int n;
    printf("Enter number of questions: ");
    scanf("%d", &n);
    getchar();

    for (int i = 0; i < n; i++)
    {
        printf("\nEnter question: ");
        fgets(question, sizeof(question), stdin);
        question[strcspn(question, "\n")] = '\0';

        printf("Option A: ");
        fgets(a, sizeof(a), stdin);
        a[strcspn(a, "\n")] = '\0';

        printf("Option B: ");
        fgets(b, sizeof(b), stdin);
        b[strcspn(b, "\n")] = '\0';

        printf("Option C: ");
        fgets(c, sizeof(c), stdin);
        c[strcspn(c, "\n")] = '\0';

        printf("Option D: ");
        fgets(d, sizeof(d), stdin);
        d[strcspn(d, "\n")] = '\0';

        printf("Correct answer (A/B/C/D): ");
        scanf(" %c", &answer);
        getchar();

        fprintf(fp, "%s|%s|%s|%s|%s|%c\n",
                question, a, b, c, d, answer);
    }

    fclose(fp);
    printf("\nQuestions saved successfully!\n");
}

void attendExam()
{
    FILE *fp, *response, *result;
    char line[600], name[100];
    char *q, *a, *b, *c, *d, *correct;
    char choice;
    int score = 0, total = 0;

    fp = fopen("questions.txt", "r");

    if (fp == NULL)
    {
        printf("No questions available!\n");
        return;
    }

    getchar();
    printf("Enter student name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    response = fopen("responses.txt", "a");
    result = fopen("results.txt", "a");

    if (response == NULL || result == NULL)
    {
        printf("Unable to open response/result files!\n");
        fclose(fp);
        if (response != NULL) fclose(response);
        if (result != NULL) fclose(result);
        return;
    }

    fprintf(response, "\nStudent: %s\n", name);

    while (fgets(line, sizeof(line), fp))
    {
        q = strtok(line, "|");
        a = strtok(NULL, "|");
        b = strtok(NULL, "|");
        c = strtok(NULL, "|");
        d = strtok(NULL, "|");
        correct = strtok(NULL, "|\r\n");

        if (!q || !a || !b || !c || !d || !correct)
            continue;

        printf("\n%s\n", q);
        printf("A. %s\n", a);
        printf("B. %s\n", b);
        printf("C. %s\n", c);
        printf("D. %s\n", d);

        printf("Your answer: ");
        scanf(" %c", &choice);

        if (choice >= 'a' && choice <= 'z')
            choice -= 32;

        if (choice < 'A' || choice > 'D')
        {
            printf("Invalid option. Marked incorrect.\n");
            choice = '-';
        }

        fprintf(response, "Answer: %c\n", choice);

        if (choice == correct[0])
        {
            score++;
            printf("Correct!\n");
        }
        else
        {
            printf("Incorrect! Correct answer: %c\n", correct[0]);
        }

        total++;
    }

    fprintf(result, "Student: %s | Score: %d/%d\n",
            name, score, total);

    printf("\n===== EXAMINATION RESULT =====\n");
    printf("Student: %s\n", name);
    printf("Score: %d/%d\n", score, total);

    fclose(fp);
    fclose(response);
    fclose(result);
}

int main()
{
    int choice;

    do
    {
        printf("\n===== ONLINE EXAMINATION SYSTEM =====\n");
        printf("1. Administrator - Add Questions\n");
        printf("2. Student - Attend Examination\n");
        printf("3. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addQuestions();
                break;

            case 2:
                attendExam();
                break;

            case 3:
                printf("Thank you!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 3);

    return 0;
}
