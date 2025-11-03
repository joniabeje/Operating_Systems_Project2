/***********************************************************************
 * Nathnael Bereketab and Jonathan Abeje
 ***********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <semaphore.h>
#include <errno.h>
#include <time.h>

// Shared Bank Account and semaphore
int *BankAccount;
sem_t *mutex;

// Function declarations
void DearOldDad();
void LovableMom();
void PoorStudent(int id);

int main(int argc, char *argv[]) {
    srand(time(NULL)); // seed RNG

    if (argc != 3) {
        printf("Usage: %s <#parents> <#students>\n", argv[0]);
        printf("Example:\n");
        printf("  ./psdd 1 1  → Dear Old Dad and one Poor Student\n");
        printf("  ./psdd 2 10 → Mom, Dad, and ten Poor Students\n");
        exit(1);
    }

    int numParents = atoi(argv[1]);
    int numStudents = atoi(argv[2]);

    /* ---------- Create shared memory for BankAccount ---------- */
    int fd = open("bank.txt", O_RDWR | O_CREAT, S_IRWXU);
    if (fd < 0) {
        perror("open");
        exit(1);
    }
    int zero = 0;
    write(fd, &zero, sizeof(int));
    BankAccount = mmap(NULL, sizeof(int),
                       PROT_READ | PROT_WRITE,
                       MAP_SHARED, fd, 0);
    close(fd);
    *BankAccount = 0; // initialize balance to $0

    /* ---------- Create semaphore ---------- */
    if ((mutex = sem_open("bank_sem", O_CREAT, 0644, 1)) == SEM_FAILED) {
        perror("semaphore initialization");
        exit(1);
    }

    /* ---------- Fork Parents ---------- */
    for (int i = 0; i < numParents; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            exit(1);
        } else if (pid == 0) {
            if (i == 0)
                DearOldDad();
            else
                LovableMom();
            exit(0);
        }
    }

    /* ---------- Fork Poor Students ---------- */
    for (int i = 0; i < numStudents; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            exit(1);
        } else if (pid == 0) {
            PoorStudent(i + 1);
            exit(0);
        }
    }

    /* ---------- Parent (main) just waits forever ---------- */
    while (1)
        sleep(10);

    return 0;
}

/***********************************************************************
 * Dear Old Dad
 ***********************************************************************/
void DearOldDad() {
    int localBalance, amount;
    while (1) {
        sleep(rand() % 6); // 0–5 sec
        printf("Dear Old Dad: Attempting to Check Balance\n");

        sem_wait(mutex);
        localBalance = *BankAccount;

        if (rand() % 2 == 0) { // even random
            if (localBalance < 100) {
                amount = rand() % 101; // 0–100
                if (rand() % 2 == 0) {
                    localBalance += amount;
                    printf("Dear Old Dad: Deposits $%d / Balance = $%d\n",
                           amount, localBalance);
                    *BankAccount = localBalance;
                } else {
                    printf("Dear Old Dad: Doesn't have any money to give\n");
                }
            } else {
                printf("Dear Old Dad: Thinks Student has enough Cash ($%d)\n",
                       localBalance);
            }
        } else { // odd random
            printf("Dear Old Dad: Last Checking Balance = $%d\n", localBalance);
        }

        sem_post(mutex);
    }
}

/***********************************************************************
 * Lovable Mom
 ***********************************************************************/
void LovableMom() {
    int localBalance, amount;
    while (1) {
        sleep(rand() % 11); // 0–10 sec
        printf("Lovable Mom: Attempting to Check Balance\n");

        sem_wait(mutex);
        localBalance = *BankAccount;

        if (localBalance <= 100) {
            amount = rand() % 126; // 0–125
            localBalance += amount;
            printf("Lovable Mom: Deposits $%d / Balance = $%d\n",
                   amount, localBalance);
            *BankAccount = localBalance;
        } else {
            printf("Lovable Mom: Thinks Student has enough Cash ($%d)\n",
                   localBalance);
        }

        sem_post(mutex);
    }
}

/***********************************************************************
 * Poor Student
 ***********************************************************************/
void PoorStudent(int id) {
    int localBalance, need;
    while (1) {
        sleep(rand() % 6); // 0–5 sec
        printf("Poor Student(%d): Attempting to Check Balance\n", id);

        sem_wait(mutex);
        localBalance = *BankAccount;

        if (rand() % 2 == 0) { // even random
            need = rand() % 51; // 0–50
            printf("Poor Student(%d) needs $%d\n", id, need);
            if (need <= localBalance) {
                localBalance -= need;
                printf("Poor Student(%d): Withdraws $%d / Balance = $%d\n",
                       id, need, localBalance);
                *BankAccount = localBalance;
            } else {
                printf("Poor Student(%d): Not Enough Cash ($%d)\n",
                       id, localBalance);
            }
        } else {
            printf("Poor Student(%d): Last Checking Balance = $%d\n",
                   id, localBalance);
        }

        sem_post(mutex);
    }
}
