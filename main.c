#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOOK_FILE   "books.dat"
#define MEMBER_FILE "members.dat"
#define FREE_DAYS   15
#define FINE_RATE   5

typedef struct {
    int  id;
    char title[100];
    char author[100];
    int  quantity;
    int  available;
} Book;

typedef struct {
    int    id;
    char   name[100];
    int    issuedBookId;   /* 0 = no book currently issued */
    time_t issueDate;
} Member;

/* ---------- Utility ---------- */

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ---------- Book Module ---------- */

void addBook() {
    FILE *fp = fopen(BOOK_FILE, "ab");
    if (!fp) { printf("Error opening book file.\n"); return; }

    Book b;
    memset(&b, 0, sizeof(Book));

    printf("Enter Book ID: ");
    scanf("%d", &b.id);
    clearInputBuffer();

    printf("Enter Title: ");
    fgets(b.title, sizeof(b.title), stdin);
    b.title[strcspn(b.title, "\n")] = '\0';

    printf("Enter Author: ");
    fgets(b.author, sizeof(b.author), stdin);
    b.author[strcspn(b.author, "\n")] = '\0';

    printf("Enter Quantity: ");
    scanf("%d", &b.quantity);
    clearInputBuffer();

    b.available = b.quantity;

    fwrite(&b, sizeof(Book), 1, fp);
    fclose(fp);

    printf("Book '%s' (ID: %d) added successfully.\n", b.title, b.id);
}

/* Returns record position (0-indexed) or -1 if not found */
long findBookPosition(int bookId, Book *outBook) {
    FILE *fp = fopen(BOOK_FILE, "rb");
    if (!fp) return -1;

    Book b;
    long pos = 0;
    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        if (b.id == bookId) {
            if (outBook) *outBook = b;
            fclose(fp);
            return pos;
        }
        pos++;
    }
    fclose(fp);
    return -1;
}

void searchBook() {
    int id;
    printf("Enter Book ID to search: ");
    scanf("%d", &id);
    clearInputBuffer();

    Book b;
    if (findBookPosition(id, &b) == -1) {
        printf("Book with ID %d not found.\n", id);
        return;
    }

    printf("\n--- Book Found ---\n");
    printf("ID: %d\nTitle: %s\nAuthor: %s\nQuantity: %d\nAvailable: %d\n",
           b.id, b.title, b.author, b.quantity, b.available);
}

void displayBooks() {
    FILE *fp = fopen(BOOK_FILE, "rb");
    if (!fp) { printf("No books found.\n"); return; }

    Book b;
    printf("\n%-6s %-25s %-20s %-10s %-10s\n",
           "ID", "Title", "Author", "Qty", "Available");
    printf("---------------------------------------------------------------\n");
    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        printf("%-6d %-25s %-20s %-10d %-10d\n",
               b.id, b.title, b.author, b.quantity, b.available);
    }
    fclose(fp);
}

/* ---------- Member Module ---------- */

void registerMember() {
    FILE *fp = fopen(MEMBER_FILE, "ab");
    if (!fp) { printf("Error opening member file.\n"); return; }

    Member m;
    memset(&m, 0, sizeof(Member));

    printf("Enter Member ID: ");
    scanf("%d", &m.id);
    clearInputBuffer();

    printf("Enter Name: ");
    fgets(m.name, sizeof(m.name), stdin);
    m.name[strcspn(m.name, "\n")] = '\0';

    m.issuedBookId = 0;
    m.issueDate = 0;

    fwrite(&m, sizeof(Member), 1, fp);
    fclose(fp);

    printf("Member '%s' (ID: %d) registered successfully.\n", m.name, m.id);
}

long findMemberPosition(int memberId, Member *outMember) {
    FILE *fp = fopen(MEMBER_FILE, "rb");
    if (!fp) return -1;

    Member m;
    long pos = 0;
    while (fread(&m, sizeof(Member), 1, fp) == 1) {
        if (m.id == memberId) {
            if (outMember) *outMember = m;
            fclose(fp);
            return pos;
        }
        pos++;
    }
    fclose(fp);
    return -1;
}

void searchMember() {
    int id;
    printf("Enter Member ID to search: ");
    scanf("%d", &id);
    clearInputBuffer();

    Member m;
    if (findMemberPosition(id, &m) == -1) {
        printf("Member with ID %d not found.\n", id);
        return;
    }

    printf("\n--- Member Found ---\n");
    printf("ID: %d\nName: %s\nCurrently Issued Book ID: %d\n",
           m.id, m.name, m.issuedBookId);
}

/* ---------- Transaction Module ---------- */

void issueBook() {
    int bookId, memberId;
    printf("--- Issue Book ---\n");
    printf("Enter Book ID: ");
    scanf("%d", &bookId);
    clearInputBuffer();
    printf("Enter Member ID: ");
    scanf("%d", &memberId);
    clearInputBuffer();

    Book b;
    long bpos = findBookPosition(bookId, &b);
    if (bpos == -1) { printf("Error: Book ID not found.\n"); return; }
    if (b.available <= 0) { printf("Error: No copies of this book are currently available.\n"); return; }

    Member m;
    long mpos = findMemberPosition(memberId, &m);
    if (mpos == -1) { printf("Error: Member ID not found.\n"); return; }
    if (m.issuedBookId != 0) { printf("Error: Member already has a book issued. Return it first.\n"); return; }

    /* Update book stock */
    b.available -= 1;
    FILE *bfp = fopen(BOOK_FILE, "rb+");
    fseek(bfp, bpos * sizeof(Book), SEEK_SET);
    fwrite(&b, sizeof(Book), 1, bfp);
    fclose(bfp);

    /* Update member record */
    m.issuedBookId = bookId;
    m.issueDate = time(NULL);
    FILE *mfp = fopen(MEMBER_FILE, "rb+");
    fseek(mfp, mpos * sizeof(Member), SEEK_SET);
    fwrite(&m, sizeof(Member), 1, mfp);
    fclose(mfp);

    printf("Success: Book '%s' issued to %s.\n", b.title, m.name);
}

void returnBook() {
    int memberId;
    printf("--- Return Book ---\n");
    printf("Enter Member ID: ");
    scanf("%d", &memberId);
    clearInputBuffer();

    Member m;
    long mpos = findMemberPosition(memberId, &m);
    if (mpos == -1) { printf("Error: Member ID not found.\n"); return; }
    if (m.issuedBookId == 0) { printf("This member has no book currently issued.\n"); return; }

    Book b;
    long bpos = findBookPosition(m.issuedBookId, &b);

    /* Days kept = difference between now and issue date */
    double seconds = difftime(time(NULL), m.issueDate);
    int daysKept = (int)(seconds / (60 * 60 * 24));
    int fine = (daysKept > FREE_DAYS) ? (daysKept - FREE_DAYS) * FINE_RATE : 0;

    printf("Days kept: %d\n", daysKept);
    if (fine > 0) printf("Overdue Fine: Rs. %d\n", fine);

    if (bpos != -1) {
        b.available += 1;
        FILE *bfp = fopen(BOOK_FILE, "rb+");
        fseek(bfp, bpos * sizeof(Book), SEEK_SET);
        fwrite(&b, sizeof(Book), 1, bfp);
        fclose(bfp);
    }

    m.issuedBookId = 0;
    m.issueDate = 0;
    FILE *mfp = fopen(MEMBER_FILE, "rb+");
    fseek(mfp, mpos * sizeof(Member), SEEK_SET);
    fwrite(&m, sizeof(Member), 1, mfp);
    fclose(mfp);

    printf("Book returned successfully.\n");
}

/* ---------- Main ---------- */

int main() {
    int choice;

    do {
        printf("\n===== LIBRARY SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Register Member\n");
        printf("3. Search Book\n");
        printf("4. Search Member\n");
        printf("5. Issue Book\n");
        printf("6. Return Book\n");
        printf("7. Display Books\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1: addBook();        break;
            case 2: registerMember(); break;
            case 3: searchBook();     break;
            case 4: searchMember();   break;
            case 5: issueBook();      break;
            case 6: returnBook();     break;
            case 7: displayBooks();   break;
            case 8: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }
    } while (choice != 8);

    return 0;
}
