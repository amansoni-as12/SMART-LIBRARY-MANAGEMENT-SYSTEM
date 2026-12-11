#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TITLE_LEN 80
#define AUTHOR_LEN 60
#define DATA_FILE "books.dat"
#define MAX_BOOKS 1000

typedef struct {
    int id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int total_copies;
    int available_copies;
} Book;

typedef struct Node {
    Book book;
    struct Node *next;
} Node;

typedef struct BSTNode {
    Book book;
    struct BSTNode *left, *right;
} BSTNode;

static Node *head = NULL;
static BSTNode *root = NULL;

static void trim_newline(char *s) {
    s[strcspn(s, "\n")] = '\0';
}

static void read_line(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    if (fgets(buf, (int)size, stdin)) trim_newline(buf);
}

static int read_int(const char *prompt) {
    char buf[64], *end;
    long value;
    for (;;) {
        read_line(prompt, buf, sizeof(buf));
        value = strtol(buf, &end, 10);
        if (end != buf && *end == '\0') return (int)value;
        puts("Please enter a valid number.");
    }
}

static Node *find_node(int id) {
    Node *cur = head;
    while (cur) {
        if (cur->book.id == id) return cur;
        cur = cur->next;
    }
    return NULL;
}

static void free_list(void) {
    Node *cur = head;
    while (cur) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    head = NULL;
}

static void free_bst(BSTNode *node) {
    if (!node) return;
    free_bst(node->left);
    free_bst(node->right);
    free(node);
}

static void rebuild_bst(void);

static int save_books(void) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (!fp) {
        perror("Could not save book file");
        return 0;
    }
    for (Node *cur = head; cur; cur = cur->next)
        fwrite(&cur->book, sizeof(Book), 1, fp);
    fclose(fp);
    return 1;
}

static void load_books(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    Book b;
    if (!fp) return;
    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        Node *n = (Node *)malloc(sizeof(Node));
        if (!n) break;
        n->book = b;
        n->next = NULL;
        if (!head) head = n;
        else {
            Node *tail = head;
            while (tail->next) tail = tail->next;
            tail->next = n;
        }
    }
    fclose(fp);
    rebuild_bst();
}

static void append_book(Book b) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) {
        puts("Memory allocation failed.");
        return;
    }
    n->book = b;
    n->next = NULL;
    if (!head) head = n;
    else {
        Node *tail = head;
        while (tail->next) tail = tail->next;
        tail->next = n;
    }
}

static BSTNode *bst_insert(BSTNode *node, Book b) {
    if (!node) {
        BSTNode *n = (BSTNode *)malloc(sizeof(BSTNode));
        if (!n) return NULL;
        n->book = b;
        n->left = n->right = NULL;
        return n;
    }
    if (b.id < node->book.id) node->left = bst_insert(node->left, b);
    else if (b.id > node->book.id) node->right = bst_insert(node->right, b);
    return node;
}

static BSTNode *bst_search(BSTNode *node, int id) {
    while (node) {
        if (id == node->book.id) return node;
        node = id < node->book.id ? node->left : node->right;
    }
    return NULL;
}

static void rebuild_bst(void) {
    free_bst(root);
    root = NULL;
    for (Node *cur = head; cur; cur = cur->next)
        root = bst_insert(root, cur->book);
}

static void bst_inorder(BSTNode *node) {
    if (!node) return;
    bst_inorder(node->left);
    printf("%-6d %-30s %-22s %d/%d\n", node->book.id,
           node->book.title, node->book.author,
           node->book.available_copies, node->book.total_copies);
    bst_inorder(node->right);
}

static void add_book(void) {
    Book b;
    b.id = read_int("Book ID: ");
    if (b.id <= 0 || find_node(b.id)) {
        puts("ID must be positive and unique.");
        return;
    }
    read_line("Title: ", b.title, sizeof(b.title));
    read_line("Author: ", b.author, sizeof(b.author));
    b.total_copies = read_int("Number of copies: ");
    if (b.total_copies <= 0) {
        puts("Copies must be greater than zero.");
        return;
    }
    b.available_copies = b.total_copies;
    append_book(b);
    rebuild_bst();
    save_books();
    puts("Book added successfully.");
}

static void display_books(void) {
    if (!head) {
        puts("No books in the library yet.");
        return;
    }
    puts("\nID     TITLE                          AUTHOR                 AVAILABLE/TOTAL");
    puts("----------------------------------------------------------------------------");
    for (Node *cur = head; cur; cur = cur->next)
        printf("%-6d %-30s %-22s %d/%d\n", cur->book.id,
               cur->book.title, cur->book.author,
               cur->book.available_copies, cur->book.total_copies);
}

static void delete_book(void) {
    int id = read_int("Book ID to delete: ");
    Node *cur = head, *prev = NULL;
    while (cur && cur->book.id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) {
        puts("Book not found.");
        return;
    }
    if (cur->book.available_copies != cur->book.total_copies) {
        puts("Cannot delete: some copies are currently issued.");
        return;
    }
    if (prev) prev->next = cur->next;
    else head = cur->next;
    free(cur);
    rebuild_bst();
    save_books();
    puts("Book deleted.");
}

static void linear_search(void) {
    int id = read_int("Book ID to search: ");
    Node *cur = head;
    while (cur) {
        if (cur->book.id == id) {
            printf("Found: %d | %s | %s | available %d\n", cur->book.id,
                   cur->book.title, cur->book.author, cur->book.available_copies);
            return;
        }
        cur = cur->next;
    }
    puts("Book not found.");
}

static int collect_books(Book a[], int max) {
    int n = 0;
    for (Node *cur = head; cur && n < max; cur = cur->next) a[n++] = cur->book;
    return n;
}

static void swap_book(Book *a, Book *b) {
    Book t = *a; *a = *b; *b = t;
}

static void bubble_sort(Book a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j].id > a[j + 1].id) swap_book(&a[j], &a[j + 1]);
}

static void selection_sort(Book a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (a[j].id < a[min].id) min = j;
        if (min != i) swap_book(&a[i], &a[min]);
    }
}

static void insertion_sort(Book a[], int n) {
    for (int i = 1; i < n; i++) {
        Book key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].id > key.id) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

static void merge(Book a[], Book temp[], int left, int mid, int right) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right)
        temp[k++] = a[i].id <= a[j].id ? a[i++] : a[j++];
    while (i <= mid) temp[k++] = a[i++];
    while (j <= right) temp[k++] = a[j++];
    for (i = left; i <= right; i++) a[i] = temp[i];
}

static void merge_sort_rec(Book a[], Book temp[], int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    merge_sort_rec(a, temp, left, mid);
    merge_sort_rec(a, temp, mid + 1, right);
    merge(a, temp, left, mid, right);
}

static void merge_sort(Book a[], int n) {
    Book *temp = (Book *)malloc((size_t)n * sizeof(Book));
    if (!temp) { puts("Not enough memory for merge sort."); return; }
    merge_sort_rec(a, temp, 0, n - 1);
    free(temp);
}

static void print_array(Book a[], int n) {
    puts("\nID     TITLE                          AUTHOR");
    puts("---------------------------------------------------------------");
    for (int i = 0; i < n; i++)
        printf("%-6d %-30s %-22s\n", a[i].id, a[i].title, a[i].author);
}

static void sorting_menu(void) {
    Book a[MAX_BOOKS];
    int n = collect_books(a, MAX_BOOKS);
    if (!n) { puts("No books to sort."); return; }
    puts("1. Bubble Sort\n2. Selection Sort\n3. Insertion Sort\n4. Merge Sort");
    int choice = read_int("Choose algorithm: ");
    switch (choice) {
        case 1: bubble_sort(a, n); break;
        case 2: selection_sort(a, n); break;
        case 3: insertion_sort(a, n); break;
        case 4: merge_sort(a, n); break;
        default: puts("Invalid choice."); return;
    }
    print_array(a, n);
}

static void binary_search(void) {
    Book a[MAX_BOOKS];
    int n = collect_books(a, MAX_BOOKS);
    if (!n) { puts("No books available."); return; }
    merge_sort(a, n);
    int id = read_int("Book ID to search: ");
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (a[mid].id == id) {
            printf("Found: %d | %s | %s\n", a[mid].id, a[mid].title, a[mid].author);
            return;
        }
        if (a[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    puts("Book not found.");
}

static void bst_search_menu(void) {
    int id = read_int("Book ID to search in BST: ");
    BSTNode *result = bst_search(root, id);
    if (result)
        printf("BST found: %d | %s | %s\n", result->book.id,
               result->book.title, result->book.author);
    else puts("Book not found in BST.");
}

static void issue_book(void) {
    int id = read_int("Book ID to issue: ");
    Node *n = find_node(id);
    if (!n) { puts("Book not found."); return; }
    if (n->book.available_copies <= 0) { puts("No copies available."); return; }
    n->book.available_copies--;
    save_books();
    puts("Book issued. (This demo tracks inventory only; student/transaction records are not included.)");
}

static void return_book(void) {
    int id = read_int("Book ID to return: ");
    Node *n = find_node(id);
    if (!n) { puts("Book not found."); return; }
    if (n->book.available_copies >= n->book.total_copies) {
        puts("All copies are already marked available.");
        return;
    }
    n->book.available_copies++;
    save_books();
    puts("Book returned. (This demo tracks inventory only; student/transaction records are not included.)");
}

int main(void) {
    int choice;
    load_books();
    puts("=== SMART LIBRARY MANAGEMENT SYSTEM (C + DSA) ===");
    for (;;) {
        puts("\n1. Add Book");
        puts("2. Display Books (Linked List)");
        puts("3. Delete Book");
        puts("4. Linear Search");
        puts("5. Binary Search (sorted copy)");
        puts("6. BST Search");
        puts("7. BST Inorder Traversal");
        puts("8. Sort Books");
        puts("9. Issue Book (inventory demo)");
        puts("10. Return Book (inventory demo)");
        puts("0. Save and Exit");
        choice = read_int("Enter choice: ");
        switch (choice) {
            case 1: add_book(); break;
            case 2: display_books(); break;
            case 3: delete_book(); break;
            case 4: linear_search(); break;
            case 5: binary_search(); break;
            case 6: bst_search_menu(); break;
            case 7:
                if (!root) puts("BST is empty.");
                else {
                    puts("\nBST inorder (Book ID ascending):");
                    puts("ID     TITLE                          AUTHOR                 AVAILABLE/TOTAL");
                    bst_inorder(root);
                }
                break;
            case 8: sorting_menu(); break;
            case 9: issue_book(); break;
            case 10: return_book(); break;
            case 0:
                save_books();
                free_list();
                free_bst(root);
                puts("Data saved. Goodbye.");
                return 0;
            default: puts("Invalid choice.");
        }
    }
}
