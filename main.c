/*
 * EWU Research Matchmaker (CSE207 Data Structures)
 *
 * Singly Linked List : stores all faculty (saved in faculty.txt)
 * Binary Search Tree : finds a faculty by code
 * Interest Queue     : student's interests, in the order typed
 * Stack              : faculty matching one interest
 * Request Queue      : pending supervisor requests (saved in requests.txt)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD "ewu2026"


/* ==================== STRUCTURES ==================== */

struct Node {                   // linked list node (one faculty)
    char code[8];
    char name[50];
    char interests[5][20];
    int interestCount;
    struct Node* next;
};

struct TreeNode {               // BST node
    struct Node* data;          // points to the list node
    struct TreeNode* left;
    struct TreeNode* right;
};

struct QueueNode {              // interest queue node
    char data[20];
    struct QueueNode* next;
};

struct StackNode {              // stack node
    struct Node* data;
    struct StackNode* next;
};

struct Request {                // request queue node
    char name[50];
    char id[20];
    char email[60];
    char code[8];
    struct Request* next;
};

struct Node *head = NULL, *tail = NULL;
struct TreeNode* root = NULL;
struct Request *reqFront = NULL, *reqRear = NULL;


/* ==================== HELPER FUNCTIONS ==================== */

// Function to allocate memory
void* getMemory(size_t size) {
    void* p = malloc(size);
    if (p == NULL) {
        printf("Overflow\n");
        exit(1);
    }
    return p;
}

// Function to remove spaces from both ends
void trim(char* str) {
    int start = 0;
    int end = strlen(str);
    while (end > 0 && isspace((unsigned char)str[end - 1])) end--;
    str[end] = '\0';
    while (isspace((unsigned char)str[start])) start++;
    memmove(str, str + start, end - start + 1);
}

// Function to convert to lowercase
void toLowerString(char* str) {
    for (int i = 0; str[i] != '\0'; i++)
        str[i] = tolower((unsigned char)str[i]);
}

// Function to convert to uppercase
void toUpperString(char* str) {
    for (int i = 0; str[i] != '\0'; i++)
        str[i] = toupper((unsigned char)str[i]);
}

// Function to check a field: not empty, fits in the array, no '|'
int isValid(const char* str, size_t size) {
    return strlen(str) > 0 && strlen(str) < size && strchr(str, '|') == NULL;
}

// Function to read a line from the keyboard (returns 0 at end of input)
int readLine(const char* message, char* str, int size) {
    printf("%s", message);
    if (fgets(str, size, stdin) == NULL) {
        str[0] = '\0';
        return 0;
    }
    if (strchr(str, '\n') == NULL) {            // input was too long
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    str[strcspn(str, "\r\n")] = '\0';
    trim(str);
    return 1;
}


/* ==================== SINGLY LINKED LIST ==================== */

// Function to create a new faculty node
struct Node* createNode(const char* code, const char* name) {
    struct Node* newNode = (struct Node*)getMemory(sizeof(struct Node));
    strcpy(newNode->code, code);
    strcpy(newNode->name, name);
    newNode->interestCount = 0;
    newNode->next = NULL;
    return newNode;
}

// Function to fill the interests from "ai,iot,nlp" (returns 0 if invalid)
int addInterests(struct Node* node, char* text) {
    char* token = strtok(text, ",");
    while (token != NULL) {
        trim(token);
        toLowerString(token);
        if (node->interestCount == 5 || !isValid(token, 20)) return 0;
        strcpy(node->interests[node->interestCount++], token);
        token = strtok(NULL, ",");
    }
    return node->interestCount > 0;
}

// Function to insert at the end of the list
void insertAtEnd(struct Node* newNode) {
    if (head == NULL)
        head = newNode;
    else
        tail->next = newNode;
    tail = newNode;
}

// Function to delete a node from the list
void deleteNode(struct Node* target) {
    struct Node* curr = head;
    struct Node* prev = NULL;
    while (curr != NULL && curr != target) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) return;

    if (prev == NULL)
        head = curr->next;
    else
        prev->next = curr->next;
    if (curr == tail)
        tail = prev;
    free(curr);
}

// Function to print one faculty
void printNode(struct Node* node) {
    printf("  [%s] %s - Interests: ", node->code, node->name);
    for (int i = 0; i < node->interestCount; i++)
        printf("%s%s", i > 0 ? ", " : "", node->interests[i]);
    printf("\n");
}

// Function to print all faculty
void printList() {
    for (struct Node* curr = head; curr != NULL; curr = curr->next)
        printNode(curr);
}

// Function to free the list
void freeList() {
    while (head != NULL) {
        struct Node* temp = head;
        head = head->next;
        free(temp);
    }
}


/* ==================== BINARY SEARCH TREE ==================== */

// Function to search by faculty code
struct Node* search(struct TreeNode* node, const char* code) {
    if (node == NULL) return NULL;
    int cmp = strcmp(code, node->data->code);
    if (cmp == 0) return node->data;
    if (cmp < 0) return search(node->left, code);
    return search(node->right, code);
}

// Function to insert into the BST (a duplicate code is not inserted)
struct TreeNode* insert(struct TreeNode* node, struct Node* data) {
    if (node == NULL) {
        node = (struct TreeNode*)getMemory(sizeof(struct TreeNode));
        node->data = data;
        node->left = NULL;
        node->right = NULL;
    } else if (strcmp(data->code, node->data->code) < 0) {
        node->left = insert(node->left, data);
    } else if (strcmp(data->code, node->data->code) > 0) {
        node->right = insert(node->right, data);
    }
    return node;
}

// Function to find the minimum node
struct Node* findmin(struct TreeNode* node) {
    while (node->left != NULL)
        node = node->left;
    return node->data;
}

// Function to delete from the BST
struct TreeNode* Delete(struct TreeNode* node, const char* code) {
    if (node == NULL) return NULL;
    int cmp = strcmp(code, node->data->code);
    if (cmp < 0) {
        node->left = Delete(node->left, code);
    } else if (cmp > 0) {
        node->right = Delete(node->right, code);
    } else if (node->left != NULL && node->right != NULL) {     // two children
        node->data = findmin(node->right);
        node->right = Delete(node->right, node->data->code);
    } else {                                                    // 0 or 1 child
        struct TreeNode* temp = node;
        node = (node->left != NULL) ? node->left : node->right;
        free(temp);
    }
    return node;
}

// Function to build the BST from the list
void buildBST() {
    struct Node* curr = head;
    while (curr != NULL) {
        struct Node* nextNode = curr->next;
        if (search(root, curr->code) != NULL) {
            printf("Warning: Duplicate code %s removed.\n", curr->code);
            deleteNode(curr);
        } else {
            root = insert(root, curr);
        }
        curr = nextNode;
    }
}

// Function to free the tree
void freeTree(struct TreeNode* node) {
    if (node == NULL) return;
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}


/* ==================== INTEREST QUEUE ==================== */

// Function to add at the rear
void enqueue(struct QueueNode** front, struct QueueNode** rear, const char* data) {
    struct QueueNode* newNode = (struct QueueNode*)getMemory(sizeof(struct QueueNode));
    strcpy(newNode->data, data);
    newNode->next = NULL;
    if (*front == NULL)
        *front = newNode;
    else
        (*rear)->next = newNode;
    *rear = newNode;
}

// Function to remove from the front
void dequeue(struct QueueNode** front, char* data) {
    struct QueueNode* temp = *front;
    strcpy(data, temp->data);
    *front = temp->next;
    free(temp);
}

// Function to check for a duplicate interest
int inQueue(struct QueueNode* front, const char* data) {
    for (; front != NULL; front = front->next)
        if (strcmp(front->data, data) == 0) return 1;
    return 0;
}


/* ==================== STACK ==================== */

// Function to push
void push(struct StackNode** top, struct Node* data) {
    struct StackNode* newNode = (struct StackNode*)getMemory(sizeof(struct StackNode));
    newNode->data = data;
    newNode->next = *top;
    *top = newNode;
}

// Function to pop
struct Node* pop(struct StackNode** top) {
    struct StackNode* temp = *top;
    struct Node* popped = temp->data;
    *top = temp->next;
    free(temp);
    return popped;
}


/* ==================== REQUEST QUEUE ==================== */

/* Nothing dequeues this queue. It shows how requests would be handed to a
 * server in a real client/server version. */

// Function to add a request at the rear
void enqueueRequest(struct Request data) {
    struct Request* newNode = (struct Request*)getMemory(sizeof(struct Request));
    *newNode = data;
    newNode->next = NULL;
    if (reqFront == NULL)
        reqFront = newNode;
    else
        reqRear->next = newNode;
    reqRear = newNode;
}

// Function to print all pending requests
void printRequests() {
    if (reqFront == NULL) {
        printf("\nNo pending requests.\n");
        return;
    }
    int count = 0;
    printf("\n========== PENDING REQUESTS ==========\n");
    for (struct Request* r = reqFront; r != NULL; r = r->next) {
        struct Node* faculty = search(root, r->code);
        printf("\nRequest %d\n", ++count);
        printf("  Student Name : %s\n", r->name);
        printf("  Student ID   : %s\n", r->id);
        printf("  Email        : %s\n", r->email);
        printf("  Faculty      : %s\n",
               faculty != NULL ? faculty->name : "(deleted)");
        printf("  Faculty Code : %s\n", r->code);
        printf("--------------------------------------\n");
    }
    printf("Total pending requests: %d\n", count);
}

// Function to free the request queue
void freeRequests() {
    while (reqFront != NULL) {
        struct Request* temp = reqFront;
        reqFront = reqFront->next;
        free(temp);
    }
}


/* ==================== FILE FUNCTIONS ==================== */

// Function to load faculty.txt into the linked list
void loadFile() {
    FILE* fp = fopen("faculty.txt", "rb");
    if (fp == NULL) {
        printf("faculty.txt not found. Starting with an empty list.\n");
        return;
    }
    char line[512];
    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';     // remove '\r' and '\n'
        trim(line);
        if (line[0] == '\0' || line[0] == '#') continue;

        char* code = strtok(line, "|");
        char* name = strtok(NULL, "|");
        char* interests = strtok(NULL, "|");
        if (code == NULL || name == NULL || interests == NULL ||
            !isValid(code, 8) || !isValid(name, 50)) {
            printf("Warning: Bad line skipped.\n");
            continue;
        }
        toUpperString(code);

        struct Node* newNode = createNode(code, name);
        if (addInterests(newNode, interests)) {
            insertAtEnd(newNode);
        } else {
            printf("Warning: Bad interests for %s, skipped.\n", code);
            free(newNode);
        }
    }
    fclose(fp);
}

// Function to write the list to faculty.txt
void saveFile() {
    FILE* fp = fopen("faculty.txt", "wb");
    if (fp == NULL) {
        printf("Could not save faculty.txt\n");
        return;
    }
    for (struct Node* curr = head; curr != NULL; curr = curr->next) {
        fprintf(fp, "%s|%s|", curr->code, curr->name);
        for (int i = 0; i < curr->interestCount; i++)
            fprintf(fp, "%s%s", i > 0 ? "," : "", curr->interests[i]);
        fprintf(fp, "\r\n");
    }
    fclose(fp);
    printf("Changes saved.\n");
}

// Function to load requests.txt into the request queue
void loadRequests() {
    FILE* fp = fopen("requests.txt", "rb");
    if (fp == NULL) return;                     // no requests yet
    char line[512];
    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        char* name = strtok(line, "|");
        char* id = strtok(NULL, "|");
        char* email = strtok(NULL, "|");
        char* code = strtok(NULL, "|");
        if (name == NULL || id == NULL || email == NULL || code == NULL ||
            !isValid(name, 50) || !isValid(id, 20) ||
            !isValid(email, 60) || !isValid(code, 8)) continue;

        struct Request r;
        strcpy(r.name, name);
        strcpy(r.id, id);
        strcpy(r.email, email);
        strcpy(r.code, code);
        enqueueRequest(r);
    }
    fclose(fp);
}

// Function to write the request queue to requests.txt
void saveRequests() {
    FILE* fp = fopen("requests.txt", "wb");
    if (fp == NULL) {
        printf("Could not save requests.txt\n");
        return;
    }
    for (struct Request* r = reqFront; r != NULL; r = r->next)
        fprintf(fp, "%s|%s|%s|%s\r\n", r->name, r->id, r->email, r->code);
    fclose(fp);
}


/* ==================== USER MODE ==================== */

// Function to show faculty matching one interest (returns 1 if any matched)
int showMatches(const char* interest) {
    struct StackNode* top = NULL;
    for (struct Node* curr = head; curr != NULL; curr = curr->next)
        for (int i = 0; i < curr->interestCount; i++)
            if (strcmp(curr->interests[i], interest) == 0) {
                push(&top, curr);
                break;
            }

    char header[20];
    strcpy(header, interest);
    toUpperString(header);
    printf("\n=== %s ===\n", header);

    int found = (top != NULL);
    if (!found) printf("No faculty found for this interest.\n");
    while (top != NULL)
        printNode(pop(&top));
    return found;
}

// Function to read one student detail (returns 0 at end of input)
int readField(const char* message, char* field, size_t size) {
    char input[256];
    while (readLine(message, input, sizeof(input))) {
        if (isValid(input, size)) {
            strcpy(field, input);
            return 1;
        }
        printf("Invalid input.\n");
    }
    return 0;
}

// Function to take a supervisor request
void supervisorRequest() {


    struct Request r;
    printf("\n--- Supervisor Request ---\n");
    if (!readField("Your Full name: ", r.name, sizeof(r.name))) return;
    if (!readField("Student ID: ", r.id, sizeof(r.id))) return;
    do {
        if (!readField("Email: ", r.email, sizeof(r.email))) return;
    } while (strchr(r.email, '@') == NULL);

    char code[256];
    while (readLine("Faculty code to research with (q to skip): ", code, sizeof(code))) {
        if (strcmp(code, "q") == 0 || strcmp(code, "Q") == 0) break;
        toUpperString(code);
        struct Node* faculty = search(root, code);
        if (faculty != NULL) {
            strcpy(r.code, faculty->code);
            enqueueRequest(r);
            saveRequests();

            printf("Request for %s queued for %s.\n", faculty->name, r.name);
            return;
        }
        printf("No faculty found with that code.\n");
    }
    printf("Request skipped.\n");
}

// Function to read the student's interests into the queue
void readInterests(struct QueueNode** front, struct QueueNode** rear) {
    char input[256];
    while (readLine("Enter a research interest (q to finish): ", input, sizeof(input))) {
        toLowerString(input);
        if (strcmp(input, "q") == 0) break;
        if (isValid(input, 20) && !inQueue(*front, input))
            enqueue(front, rear, input);
        else if (input[0] != '\0')
            printf("Duplicate or invalid interest ignored.\n");
    }
}

// Function to run user mode
void userMode() {
    int matched = 0;

    while (!matched) {
        struct QueueNode *front = NULL, *rear = NULL;
        readInterests(&front, &rear);
        if (front == NULL) {
            printf("No research interests entered.\n");
            return;                 // back to the main menu
        }

        while (front != NULL) {
            char interest[20];
            dequeue(&front, interest);
            if (showMatches(interest)) matched = 1;
        }
        if (!matched)
            printf("\nNo matching faculty. Try other interests (q to go back).\n");
    }
    supervisorRequest();
}


/* ==================== ADMIN MODE ==================== */

// Function to read a faculty code in uppercase
void readCode(char* code, int size) {
    readLine("Faculty code: ", code, size);
    toUpperString(code);
}

// Function to add a faculty (returns 1 if added)
int addFaculty() {
    char code[256], name[256], interests[256];

    readCode(code, sizeof(code));
    if (!isValid(code, 8) || search(root, code) != NULL) {
        printf("Invalid or duplicate code.\n");
        return 0;
    }
    readLine("Name: ", name, sizeof(name));
    if (!isValid(name, 50)) {
        printf("Invalid name.\n");
        return 0;
    }
    readLine("Interests (up to 5, comma-separated): ", interests, sizeof(interests));

    struct Node* newNode = createNode(code, name);
    if (strchr(interests, '|') != NULL || !addInterests(newNode, interests)) {
        printf("Invalid interests (1 to 5, each under 20 characters).\n");
        free(newNode);
        return 0;
    }
    insertAtEnd(newNode);               // add to the list
    root = insert(root, newNode);       // add to the BST
    printf("Faculty added.\n");
    return 1;
}

// Function to delete a faculty (returns 1 if deleted)
int deleteFaculty() {
    char code[256];
    readCode(code, sizeof(code));
    struct Node* target = search(root, code);
    if (target == NULL) {
        printf("Faculty not found.\n");
        return 0;
    }
    root = Delete(root, code);          // remove from the BST first
    deleteNode(target);                 // then from the list
    printf("Faculty deleted.\n");
    return 1;
}

// Function to search a faculty by code
void searchFaculty() {
    char code[256];
    readCode(code, sizeof(code));
    struct Node* faculty = search(root, code);
    if (faculty != NULL)
        printNode(faculty);
    else
        printf("Faculty not found.\n");
}

// Function to check the password (3 attempts)
int login() {
    char input[256];
    for (int i = 0; i < 3; i++) {
        if (!readLine("Admin password: ", input, sizeof(input))) return 0;
        if (strcmp(input, PASSWORD) == 0) return 1;
        printf("Wrong password.\n");
    }
    return 0;
}

// Function to run admin mode
void adminMode() {
    if (!login()) return;

    int changed = 0;
    char choice[256];
    while (1) {
        printf("\n--- Admin Menu ---\n1) Add faculty\n2) Delete faculty\n"
               "3) Display all\n4) Search faculty by code (BST)\n"
               "5) View pending requests\n0) Logout\n");
        if (!readLine("Select option: ", choice, sizeof(choice))) break;

        if (strcmp(choice, "1") == 0)      changed += addFaculty();
        else if (strcmp(choice, "2") == 0) changed += deleteFaculty();
        else if (strcmp(choice, "3") == 0) printList();
        else if (strcmp(choice, "4") == 0) searchFaculty();
        else if (strcmp(choice, "5") == 0) printRequests();
        else if (strcmp(choice, "0") == 0) break;
        else printf("Invalid option.\n");
    }
    if (changed > 0) saveFile();
}


/* ==================== MAIN ==================== */

int main() {
    loadFile();         // 1. build the linked list
    buildBST();         // 2. build the BST from the list
    loadRequests();     // 3. build the request queue

    char choice[256];
    while (1) {
        printf("\n=== EWU Research Matchmaker ===\n1) User\n2) Admin\n0) Exit\n");
        if (!readLine("Select option: ", choice, sizeof(choice))) break;

        if (strcmp(choice, "1") == 0)      userMode();
        else if (strcmp(choice, "2") == 0) adminMode();
        else if (strcmp(choice, "0") == 0) break;
        else printf("Invalid option.\n");
    }

    freeRequests();
    freeTree(root);
    freeList();
    return 0;
}
