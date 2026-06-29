#include <iostream>
#include <cstring>
#include <ctime>
#include <cctype>
#include <climits>
#include <limits>
#include <iomanip>
#include <string>
using namespace std;

//COMMON DATA STRUCTURES
class Book;
class Member;
class Transaction;

template <typename T>
struct ListNode {
    T data;
    ListNode<T>* next;
    
    ListNode(const T& val) : data(val), next(nullptr) {}
};

template <typename T>
class LinkedList {
protected:
    ListNode<T>* head;
    int size;
    
public:
    LinkedList() : head(nullptr), size(0) {}
    
    virtual ~LinkedList() { clear(); }
    
    void addLast(const T& val) {
        ListNode<T>* newNode = new ListNode<T>(val);
        if (!head) head = newNode;
        else {
            ListNode<T>* current = head;
            while (current->next) current = current->next;
            current->next = newNode;
        }
        size++;
    }
    
    void addFirst(const T& val) {
        ListNode<T>* newNode = new ListNode<T>(val);
        newNode->next = head;
        head = newNode;
        size++;
    }
    
    bool removeFirst(T& val) {
        if (!head) return false;
        ListNode<T>* temp = head;
        val = head->data;
        head = head->next;
        delete temp;
        size--;
        return true;
    }
    
    bool removeLast(T& val) {
        if (!head) return false;
        if (!head->next) {
            val = head->data;
            delete head;
            head = nullptr;
        } else {
            ListNode<T>* current = head;
            while (current->next && current->next->next) current = current->next;
            val = current->next->data;
            delete current->next;
            current->next = nullptr;
        }
        size--;
        return true;
    }
    
    bool getFirst(T& val) const { return head ? (val = head->data, true) : false; }
    
    bool getLast(T& val) const {
        if (!head) return false;
        ListNode<T>* current = head;
        while (current->next) current = current->next;
        val = current->data;
        return true;
    }
    
    bool isEmpty() const { return size == 0; }
    int getSize() const { return size; }
    ListNode<T>* getHead() const { return head; }
    ListNode<T>*& getHeadRef() { return head; }
    
    void clear() {
        while (head) {
            ListNode<T>* temp = head;
            head = head->next;
            delete temp;
        }
        size = 0;
    }
};

template <typename T>
class Queue {
private:
    ListNode<T>* front;
    ListNode<T>* rear;
    int size;
    
public:
    Queue() : front(nullptr), rear(nullptr), size(0) {}
    
    ~Queue() {
        while (front) {
            ListNode<T>* temp = front;
            front = front->next;
            delete temp;
        }
    }
    
    void enqueue(const T& val) {
        ListNode<T>* newNode = new ListNode<T>(val);
        if (!rear) front = rear = newNode;
        else rear = rear->next = newNode;
        size++;
    }
    
    bool dequeue(T& val) {
        if (!front) return false;
        ListNode<T>* temp = front;
        val = front->data;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        size--;
        return true;
    }
    
    bool peek(T& val) const { return front ? (val = front->data, true) : false; }
    bool isEmpty() const { return size == 0; }
    int getSize() const { return size; }
};

template <typename T>
class Stack : public LinkedList<T> {
public:
    void push(const T& val) { this->addFirst(val); }
    bool pop(T& val) { return this->removeFirst(val); }
    bool peek(T& val) const { return this->getFirst(val); }
};

template <typename T>
struct TreeNode {
    T data;
    TreeNode<T>* left;
    TreeNode<T>* right;
    
    TreeNode(const T& val) : data(val), left(nullptr), right(nullptr) {}
};

template <typename T>
class BST {
private:
    TreeNode<T>* root;
    int size;
    
    TreeNode<T>* insertRec(TreeNode<T>* node, const T& val, int (*compare)(const T&, const T&)) {
        if (!node) {
            size++;
            return new TreeNode<T>(val);
        }
        if (compare(val, node->data) < 0) node->left = insertRec(node->left, val, compare);
        else node->right = insertRec(node->right, val, compare);
        return node;
    }
    
    void inorderRec(TreeNode<T>* node, void (*visit)(const T&)) const {
        if (!node) return;
        inorderRec(node->left, visit);
        visit(node->data);
        inorderRec(node->right, visit);
    }
    
    TreeNode<T>* searchRec(TreeNode<T>* node, const T& val, int (*compare)(const T&, const T&)) const {
        if (!node) return nullptr;
        int cmp = compare(val, node->data);
        if (cmp == 0) return node;
        return (cmp < 0) ? searchRec(node->left, val, compare) : searchRec(node->right, val, compare);
    }
    
    void clearRec(TreeNode<T>* node) {
        if (!node) return;
        clearRec(node->left);
        clearRec(node->right);
        delete node;
    }
    
public:
    BST() : root(nullptr), size(0) {}
    
    ~BST() { clear(); }
    
    void insert(const T& val, int (*compare)(const T&, const T&)) {
        root = insertRec(root, val, compare);
    }
    
    void inorder(void (*visit)(const T&)) const { inorderRec(root, visit); }
    
    TreeNode<T>* search(const T& val, int (*compare)(const T&, const T&)) const {
        return searchRec(root, val, compare);
    }
    
    bool isEmpty() const { return size == 0; }
    int getSize() const { return size; }
    
    void clear() {
        clearRec(root);
        root = nullptr;
        size = 0;
    }
};

class Book {
private:
    static int nextId;
    
public:
    int id;
    int isbn;
    char title[100];
    char author[50];
    char genre[50];
    int totalCopies;
    int availableCopies;
    int timesBorrowed;
    
    Book() : id(0), isbn(0), totalCopies(0), availableCopies(0), timesBorrowed(0) {
        title[0] = author[0] = genre[0] = '\0';
    }
    
    Book(int i, const char* t, const char* a, const char* g, int copies)
        : isbn(i), totalCopies(copies), availableCopies(copies), timesBorrowed(0) {
        id = nextId++;
        strncpy(title, t, 99); title[99] = '\0';
        strncpy(author, a, 49); author[49] = '\0';
        strncpy(genre, g, 49); genre[49] = '\0';
    }
    
    void display() const {
        cout << "\nID: " << id << " | ISBN: " << isbn
             << "\nTitle: " << title << "\nAuthor: " << author
             << "\nGenre: " << genre << "\nCopies: " << availableCopies 
             << "/" << totalCopies << "\nTimes Borrowed: " << timesBorrowed << endl;
    }
    
    static void resetIdCounter() { nextId = 1000; }
};

class Member {
private:
    static int nextId;
    
public:
    int id;
    char name[50];
    char phone[15];
    int borrowedCount;
    
    Member() : id(0), borrowedCount(0) { name[0] = phone[0] = '\0'; }
    
    Member(const char* n, const char* p) : borrowedCount(0) {
        id = nextId++;
        strncpy(name, n, 49); name[49] = '\0';
        strncpy(phone, p, 14); phone[14] = '\0';
    }
    
    void display() const {
        cout << "\nID: " << id << "\nName: " << name 
             << "\nPhone: " << phone << "\nBooks Borrowed: " << borrowedCount << endl;
    }
    
    static void resetIdCounter() { nextId = 1000; }
};

class Transaction {
private:
    static int nextId;
    
public:
    int id;
    int memberId;
    int bookId;
    time_t checkoutDate;
    time_t dueDate;
    time_t returnDate;
    float fine;
    bool isReturned;
    
    Transaction() : id(0), memberId(0), bookId(0), fine(0), isReturned(false) {
        checkoutDate = dueDate = returnDate = 0;
    }
    
    Transaction(int mId, int bId, int days = 14) : memberId(mId), bookId(bId), fine(0), isReturned(false) {
        id = nextId++;
        checkoutDate = time(nullptr);
        dueDate = checkoutDate + (days * 24 * 3600);
        returnDate = 0;
    }
    
    void display() const {
        cout << "\nTransaction ID: " << id << "\nMember ID: " << memberId << "\nBook ID: " << bookId;
        char buffer[80];
        if (checkoutDate) {
            struct tm* timeinfo = localtime(&checkoutDate);
            strftime(buffer, sizeof(buffer), "%Y-%m-%d", timeinfo);
            cout << "\nCheckout: " << buffer;
        }
        if (dueDate) {
            struct tm* timeinfo = localtime(&dueDate);
            strftime(buffer, sizeof(buffer), "%Y-%m-%d", timeinfo);
            cout << "\nDue: " << buffer;
        }
        if (isReturned) {
            struct tm* timeinfo = localtime(&returnDate);
            strftime(buffer, sizeof(buffer), "%Y-%m-%d", timeinfo);
            cout << "\nReturned: " << buffer << "\nFine: $" << fixed << setprecision(2) << fine;
        }
        cout << endl;
    }
    
    bool isOverdue() const { return !isReturned && time(nullptr) > dueDate; }
    
    int daysOverdue() const {
        return isOverdue() ? (time(nullptr) - dueDate) / (24 * 3600) : 0;
    }
    
    static void resetIdCounter() { nextId = 10000; }
};

int Book::nextId = 1000;
int Member::nextId = 1000;
int Transaction::nextId = 10000;

LinkedList<Book> globalBookList;
LinkedList<Member> globalMemberList;

inline void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

inline void getValidString(const string& prompt, char* buffer, int size) {
    while (true) {
        cout << prompt;
        cin.getline(buffer, size);
        if (strlen(buffer) > 0) return;
        cout << "Error: This field cannot be empty.\n";
    }
}

inline int getValidInt(const string& prompt, int min, int max) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= min && value <= max) {
            clearInputBuffer();
            return value;
        }
        cout << "Error: " << (!cin ? "Please enter a valid number.\n" : 
                               "Value must be between " + to_string(min) + " and " + to_string(max) + ".\n");
        clearInputBuffer();
    }
}

inline bool isValidPhone(const char* phone) {
    for (int i = 0; phone[i] != '\0'; i++) {
        if (!isdigit(phone[i]) && phone[i] != '-' && phone[i] != '+' && 
            phone[i] != ' ' && phone[i] != '(' && phone[i] != ')') return false;
    }
    return strlen(phone) >= 7;
}

//Book structures
struct RelatedBookNode {
    int bookId;
    LinkedList<int> relatedBookIds;
    
    RelatedBookNode(int id) : bookId(id) {}
};

class BookGraph {
private:
    LinkedList<RelatedBookNode*> nodes;
    
    RelatedBookNode* findNode(int bookId) {
        ListNode<RelatedBookNode*>* current = nodes.getHead();
        while (current) {
            if (current->data->bookId == bookId) return current->data;
            current = current->next;
        }
        return nullptr;
    }
    
public:
    BookGraph() {}
    
    ~BookGraph() {
        ListNode<RelatedBookNode*>* current = nodes.getHead();
        while (current) {
            ListNode<RelatedBookNode*>* temp = current;
            current = current->next;
            delete temp->data;
            delete temp;
        }
    }
    
    void addBook(int bookId, const char* author, const char* genre) {
        RelatedBookNode* newNode = new RelatedBookNode(bookId);
        ListNode<RelatedBookNode*>* existingNode = nodes.getHead();
        
        while (existingNode) {
            ListNode<Book>* bookNode = globalBookList.getHead();
            Book* existingBook = nullptr;
            while (bookNode) {
                if (bookNode->data.id == existingNode->data->bookId) {
                    existingBook = &(bookNode->data);
                    break;
                }
                bookNode = bookNode->next;
            }
            
            if (existingBook) {
                bool isRelated = false;
                if (strcmp(author, existingBook->author) == 0) isRelated = true;
                
                char newGenreMain[50], existingGenreMain[50];
                strcpy(newGenreMain, genre);
                strcpy(existingGenreMain, existingBook->genre);
                char* colonPos = strchr(newGenreMain, ':');
                if (colonPos) *colonPos = '\0';
                colonPos = strchr(existingGenreMain, ':');
                if (colonPos) *colonPos = '\0';
                
                if (strcmp(newGenreMain, existingGenreMain) == 0) isRelated = true;
                
                if (isRelated) {
                    newNode->relatedBookIds.addLast(existingNode->data->bookId);
                    existingNode->data->relatedBookIds.addLast(bookId);
                }
            }
            existingNode = existingNode->next;
        }
        nodes.addLast(newNode);
    }
    
    void removeBook(int bookId) {
        RelatedBookNode* nodeToRemove = findNode(bookId);
        if (!nodeToRemove) return;
        
        ListNode<RelatedBookNode*>* current = nodes.getHead();
        while (current) {
            if (current->data->bookId != bookId) {
                ListNode<int>* prev = nullptr;
                ListNode<int>* curr = current->data->relatedBookIds.getHead();
                while (curr) {
                    if (curr->data == bookId) {
                        if (!prev) {
                            ListNode<int>* temp = curr;
                            current->data->relatedBookIds.getHeadRef() = temp->next;
                            delete temp;
                        } else {
                            prev->next = curr->next;
                            delete curr;
                        }
                        break;
                    }
                    prev = curr;
                    curr = curr->next;
                }
            }
            current = current->next;
        }
        
        if (nodes.getHead() && nodes.getHead()->data->bookId == bookId) {
            RelatedBookNode* tempData;
            nodes.removeFirst(tempData);
            delete tempData;
        } else {
            ListNode<RelatedBookNode*>* prev = nodes.getHead();
            ListNode<RelatedBookNode*>* curr = prev ? prev->next : nullptr;
            while (curr) {
                if (curr->data->bookId == bookId) {
                    prev->next = curr->next;
                    delete curr->data;
                    delete curr;
                    return;
                }
                prev = curr;
                curr = curr->next;
            }
        }
    }
    
    void findRelatedBooks(int bookId, LinkedList<int>& result) {
        RelatedBookNode* start = findNode(bookId);
        if (!start) return;
        
        Queue<int> q;
        LinkedList<int> visited;
        q.enqueue(bookId);
        visited.addLast(bookId);
        
        while (!q.isEmpty()) {
            int currentId;
            q.dequeue(currentId);
            RelatedBookNode* current = findNode(currentId);
            if (!current) continue;
            
            if (currentId != bookId) result.addLast(currentId);
            
            ListNode<int>* neighbor = current->relatedBookIds.getHead();
            int count = 0;
            while (neighbor && count < 5) {
                bool found = false;
                ListNode<int>* v = visited.getHead();
                while (v) {
                    if (v->data == neighbor->data) {
                        found = true;
                        break;
                    }
                    v = v->next;
                }
                if (!found) {
                    visited.addLast(neighbor->data);
                    q.enqueue(neighbor->data);
                    count++;
                }
                neighbor = neighbor->next;
            }
        }
    }
};

BookGraph globalBookGraph;

// Book catalog
class BookCatalog {
private:
    int nextBookId;
    
    bool isValidAuthor(const char* author) {
        for (int i = 0; author[i] != '\0'; i++)
            if (!isalpha(author[i]) && author[i] != ' ' && author[i] != '.') return false;
        return strlen(author) > 0;
    }
    
    void getValidAuthor(char* buffer, int size) {
        while (true) {
            cout << "Enter Author Name (letters, spaces, and periods only): ";
            cin.getline(buffer, size);
            if (strlen(buffer) == 0) cout << "Error: Author name cannot be empty.\n";
            else if (isValidAuthor(buffer)) return;
            else cout << "Error: Author name can only contain letters, spaces, and periods.\n";
        }
    }
    
    void selectGenre(char* genreBuffer, int size) {
        cout << "\n=== SELECT GENRE ===\n1. Fiction\n2. Non-Fiction\n3. Children & Young Adult\n"
             << "4. Comics & Graphic Novels\n5. Academic & Educational\n6. Reference & Practical\n"
             << "7. Arts & Media\n8. Poetry\n9. Other\n";
        
        int choice = getValidInt("Select genre (1-9): ", 1, 9);
        const char* genres[] = {"Fiction", "Non-Fiction", "Children & Young Adult", "Comics & Graphic Novels",
                               "Academic & Educational", "Reference & Practical", "Arts & Media", "Poetry", "Other"};
        
        if (choice == 9) {
            while (true) {
                cout << "Enter custom genre: ";
                cin.getline(genreBuffer, size);
                if (strlen(genreBuffer) > 0) return;
                cout << "Error: Genre cannot be empty.\n";
            }
        } else {
            strncpy(genreBuffer, genres[choice - 1], size - 1);
            genreBuffer[size - 1] = '\0';
            
            if (choice == 1) {
                cout << "\n=== FICTION SUBGENRES ===\n1. Fantasy\n2. Science Fiction\n3. Romance\n"
                     << "4. Mystery & Crime\n5. Historical Fiction\n6. Literary Fiction\n7. Skip subgenre\n";
                int subChoice = getValidInt("Select subgenre (1-7): ", 1, 7);
                const char* fictionSubgenres[] = {"Fantasy", "Science Fiction", "Romance", "Mystery & Crime",
                                                 "Historical Fiction", "Literary Fiction"};
                if (subChoice >= 1 && subChoice <= 6) {
                    char combined[100];
                    snprintf(combined, sizeof(combined), "%s: %s", genreBuffer, fictionSubgenres[subChoice - 1]);
                    strncpy(genreBuffer, combined, size - 1);
                    genreBuffer[size - 1] = '\0';
                }
            }
            else if (choice == 2) {
                cout << "\n=== NON-FICTION SUBGENRES ===\n1. Biography & Memoir\n2. History\n3. Self-Help\n"
                     << "4. Science & Technology\n5. Business & Economics\n6. Skip subgenre\n";
                int subChoice = getValidInt("Select subgenre (1-6): ", 1, 6);
                const char* nonfictionSubgenres[] = {"Biography & Memoir", "History", "Self-Help",
                                                    "Science & Technology", "Business & Economics"};
                if (subChoice >= 1 && subChoice <= 5) {
                    char combined[100];
                    snprintf(combined, sizeof(combined), "%s: %s", genreBuffer, nonfictionSubgenres[subChoice - 1]);
                    strncpy(genreBuffer, combined, size - 1);
                    genreBuffer[size - 1] = '\0';
                }
            }
            else if (choice == 5) {
                cout << "\n=== ACADEMIC SUBGENRES ===\n1. Computer Science\n2. Mathematics\n3. Physics\n"
                     << "4. Biology\n5. Engineering\n6. Skip subgenre\n";
                int subChoice = getValidInt("Select subgenre (1-6): ", 1, 6);
                const char* academicSubgenres[] = {"Computer Science", "Mathematics", "Physics",
                                                  "Biology", "Engineering"};
                if (subChoice >= 1 && subChoice <= 5) {
                    char combined[100];
                    snprintf(combined, sizeof(combined), "%s: %s", genreBuffer, academicSubgenres[subChoice - 1]);
                    strncpy(genreBuffer, combined, size - 1);
                    genreBuffer[size - 1] = '\0';
                }
            }
        }
        cout << "Selected genre: " << genreBuffer << endl;
    }
    
    void searchByGenre() {
        cout << "\n=== SEARCH BY GENRE ===\n";
        if (globalBookList.isEmpty()) {
            cout << "No books in catalog.\n";
            return;
        }
        
        char genre[50];
        selectGenre(genre, 50);
        cout << "\nBooks in genre: " << genre << "\n----------------------------------------\n";
        
        ListNode<Book>* current = globalBookList.getHead();
        bool found = false;
        int count = 0;
        
        while (current) {
            if (strstr(current->data.genre, genre) != NULL) {
                if (!found) {
                    cout << "No.\tTitle\t\t\tAuthor\t\tCopies\n------------------------------------------------\n";
                    found = true;
                }
                cout << ++count << ".\t"
                     << (strlen(current->data.title) > 15 ? string(current->data.title).substr(0, 15) + "..." : current->data.title) << "\t"
                     << (strlen(current->data.author) > 10 ? string(current->data.author).substr(0, 10) + "..." : current->data.author) << "\t"
                     << current->data.availableCopies << "/" << current->data.totalCopies << endl;
            }
            current = current->next;
        }
        
        if (!found) cout << "No books found in this genre.\n";
        else cout << "\nTotal books found: " << count << endl;
    }
    
    void displayGenreStatistics() {
        cout << "\n=== GENRE STATISTICS ===\n";
        if (globalBookList.isEmpty()) {
            cout << "No books in catalog.\n";
            return;
        }
        
        int genreCounts[9] = {0};
        const char* mainGenres[] = {"Fiction", "Non-Fiction", "Children & Young Adult",
                                   "Comics & Graphic Novels", "Academic & Educational",
                                   "Reference & Practical", "Arts & Media", "Poetry", "Other"};
        
        ListNode<Book>* current = globalBookList.getHead();
        int totalBooks = 0;
        
        while (current) {
            totalBooks++;
            bool categorized = false;
            for (int i = 0; i < 8; i++) {
                if (strstr(current->data.genre, mainGenres[i]) != NULL) {
                    genreCounts[i]++;
                    categorized = true;
                    break;
                }
            }
            if (!categorized) genreCounts[8]++;
            current = current->next;
        }
        
        cout << "Total books in catalog: " << totalBooks << "\n\nGenre Distribution:\n-------------------\n";
        for (int i = 0; i < 9; i++) {
            if (genreCounts[i] > 0) {
                float percentage = (float)genreCounts[i] / totalBooks * 100;
                cout << mainGenres[i] << ": " << genreCounts[i] << " books (" << fixed << setprecision(1) << percentage << "%)\n";
            }
        }
        
        int maxCount = 0, maxIndex = 0;
        for (int i = 0; i < 9; i++) {
            if (genreCounts[i] > maxCount) {
                maxCount = genreCounts[i];
                maxIndex = i;
            }
        }
        if (maxCount > 0) cout << "\nMost popular genre: " << mainGenres[maxIndex] << " (" << maxCount << " books)\n";
    }
    
    void findRelatedBooks() {
        cout << "\n=== FIND RELATED BOOKS (Graph Recommendation) ===\n";
        if (globalBookList.isEmpty()) {
            cout << "No books in catalog.\n";
            return;
        }
        
        cout << "Recent books in catalog:\nID\tTitle\t\t\tAuthor\n----------------------------------------\n";
        ListNode<Book>* current = globalBookList.getHead();
        int count = 0;
        while (current && count < 10) {
            cout << current->data.id << "\t"
                 << (strlen(current->data.title) > 20 ? string(current->data.title).substr(0, 20) + "..." : current->data.title) << "\t"
                 << current->data.author << endl;
            current = current->next;
            count++;
        }
        
        int bookId = getValidInt("\nEnter Book ID to find related books: ", 1000, 9999);
        Book* targetBook = nullptr;
        current = globalBookList.getHead();
        while (current) {
            if (current->data.id == bookId) {
                targetBook = &(current->data);
                break;
            }
            current = current->next;
        }
        
        if (!targetBook) {
            cout << "Error: Book not found.\n";
            return;
        }
        
        cout << "\nFinding books related to:\nTitle: " << targetBook->title << "\nAuthor: " << targetBook->author
             << "\nGenre: " << targetBook->genre << "\n\n=========================================\n";
        
        LinkedList<int> relatedBookIds;
        globalBookGraph.findRelatedBooks(bookId, relatedBookIds);
        
        if (relatedBookIds.isEmpty()) {
            cout << "No related books found.\nTry adding more books to the catalog.\n";
            return;
        }
        
        cout << "Related books you might like:\n===============================\n";
        ListNode<int>* relatedId = relatedBookIds.getHead();
        int recommendationCount = 1;
        
        while (relatedId) {
            ListNode<Book>* bookNode = globalBookList.getHead();
            while (bookNode) {
                if (bookNode->data.id == relatedId->data) {
                    cout << recommendationCount << ". " << bookNode->data.title << " by " << bookNode->data.author
                         << " [" << bookNode->data.genre << "] (ID: " << bookNode->data.id << ") - "
                         << bookNode->data.availableCopies << " available" << endl;
                    
                    if (strcmp(bookNode->data.author, targetBook->author) == 0) {
                        cout << "   ↳ Same author: " << bookNode->data.author << endl;
                    } else {
                        char targetGenreMain[50], relatedGenreMain[50];
                        strcpy(targetGenreMain, targetBook->genre);
                        strcpy(relatedGenreMain, bookNode->data.genre);
                        char* colon1 = strchr(targetGenreMain, ':');
                        char* colon2 = strchr(relatedGenreMain, ':');
                        if (colon1) *colon1 = '\0';
                        if (colon2) *colon2 = '\0';
                        if (strcmp(targetGenreMain, relatedGenreMain) == 0) {
                            cout << "   ↳ Same genre category: " << targetGenreMain << endl;
                        }
                    }
                    cout << endl;
                    break;
                }
                bookNode = bookNode->next;
            }
            relatedId = relatedId->next;
            recommendationCount++;
        }
        cout << "Total recommendations: " << (recommendationCount - 1) << endl;
    }

public:
    BookCatalog() : nextBookId(1000) {}
    
    void addBook() {
        cout << "\n=== ADD BOOK ===\n";
        int isbn = getValidInt("Enter ISBN: ", 1, 999999999);
        
        ListNode<Book>* current = globalBookList.getHead();
        while (current) {
            if (current->data.isbn == isbn) {
                cout << "Book already exists!\n";
                current->data.display();
                int moreCopies = getValidInt("Add how many more copies? ", 0, 1000);
                current->data.totalCopies += moreCopies;
                current->data.availableCopies += moreCopies;
                cout << "Updated total copies: " << current->data.totalCopies << endl;
                return;
            }
            current = current->next;
        }
        
        char title[100], author[50], genre[50];
        getValidString("Enter title: ", title, 100);
        getValidAuthor(author, 50);
        selectGenre(genre, 50);
        int copies = getValidInt("Enter number of copies: ", 1, 1000);
        
        Book newBook(isbn, title, author, genre, copies);
        newBook.id = nextBookId++;
        globalBookList.addLast(newBook);
        globalBookGraph.addBook(newBook.id, author, genre);
        
        cout << "\n Book added successfully!\nBook ID: " << newBook.id << "\nTitle: " << newBook.title
             << "\nAuthor: " << newBook.author << "\nGenre: " << newBook.genre << "\nCopies: " << newBook.totalCopies << endl;
    }
    
    void displayAll() {
        cout << "\n=== ALL BOOKS ===\n";
        if (globalBookList.isEmpty()) {
            cout << "No books in catalog.\n";
            return;
        }
        
        ListNode<Book>* current = globalBookList.getHead();
        int count = 1;
        cout << "No.\tID\tISBN\tTitle\t\t\tAuthor\t\tGenre\t\tAvailable\n"
             << "----------------------------------------------------------------------------\n";
        
        while (current) {
            cout << count++ << ".\t" << current->data.id << "\t" << current->data.isbn << "\t"
                 << (strlen(current->data.title) > 10 ? string(current->data.title).substr(0, 10) + "..." : current->data.title) << "\t"
                 << (strlen(current->data.author) > 8 ? string(current->data.author).substr(0, 8) + "..." : current->data.author) << "\t"
                 << (strlen(current->data.genre) > 10 ? string(current->data.genre).substr(0, 10) + "..." : current->data.genre) << "\t"
                 << current->data.availableCopies << "/" << current->data.totalCopies << endl;
            current = current->next;
        }
        cout << "\nTotal books: " << globalBookList.getSize() << endl;
    }
    
    void searchBook() {
        cout << "\n=== SEARCH BOOK ===\n";
        if (globalBookList.isEmpty()) {
            cout << "No books in catalog.\n";
            return;
        }
        
        cout << "Search by:\n1. ISBN\n2. Title\n3. Author\n4. Genre\nChoice: ";
        int choice = getValidInt("", 1, 4);
        
        if (choice == 1) {
            int isbn = getValidInt("Enter ISBN: ", 1, 999999999);
            ListNode<Book>* current = globalBookList.getHead();
            while (current) {
                if (current->data.isbn == isbn) {
                    current->data.display();
                    return;
                }
                current = current->next;
            }
            cout << "Book not found.\n";
        }
        else if (choice == 2) {
            char title[100];
            getValidString("Enter title (or part of title): ", title, 100);
            cout << "\nSearch results for: " << title << "\n----------------------------------------\n";
            
            ListNode<Book>* current = globalBookList.getHead();
            bool found = false;
            int count = 0;
            
            while (current) {
                if (strstr(current->data.title, title)) {
                    if (!found) {
                        cout << "No.\tTitle\t\t\tAuthor\t\tGenre\n------------------------------------------------\n";
                        found = true;
                    }
                    cout << ++count << ".\t"
                         << (strlen(current->data.title) > 15 ? string(current->data.title).substr(0, 15) + "..." : current->data.title) << "\t"
                         << current->data.author << "\t" << current->data.genre << endl;
                }
                current = current->next;
            }
            if (!found) cout << "No books found.\n";
            else cout << "\nTotal books found: " << count << endl;
        }
        else if (choice == 3) {
            char author[50];
            cout << "Enter author name (or part of name): ";
            cin.getline(author, 50);
            cout << "\nBooks by author: " << author << "\n----------------------------------------\n";
            
            ListNode<Book>* current = globalBookList.getHead();
            bool found = false;
            int count = 0;
            
            while (current) {
                if (strstr(current->data.author, author)) {
                    if (!found) {
                        cout << "No.\tTitle\t\t\tGenre\t\tCopies\n------------------------------------------------\n";
                        found = true;
                    }
                    cout << ++count << ".\t"
                         << (strlen(current->data.title) > 15 ? string(current->data.title).substr(0, 15) + "..." : current->data.title) << "\t"
                         << current->data.genre << "\t" << current->data.availableCopies << "/" << current->data.totalCopies << endl;
                }
                current = current->next;
            }
            if (!found) cout << "No books found.\n";
            else cout << "\nTotal books found: " << count << endl;
        }
        else if (choice == 4) searchByGenre();
    }
    
    void deleteBook() {
        cout << "\n=== DELETE BOOK ===\n";
        if (globalBookList.isEmpty()) {
            cout << "No books in catalog.\n";
            return;
        }
        
        int id = getValidInt("Enter book ID: ", 1000, 9999);
        if (globalBookList.isEmpty()) return;
        
        if (globalBookList.getHead()->data.id == id) {
            cout << "\nFound book to delete:\n";
            globalBookList.getHead()->data.display();
            cout << "\nAre you sure you want to delete this book? (y/n): ";
            char confirm;
            cin >> confirm;
            clearInputBuffer();
            
            if (confirm == 'y' || confirm == 'Y') {
                globalBookGraph.removeBook(id);
                Book b;
                globalBookList.removeFirst(b);
                cout << "✓ Book deleted successfully.\n";
            } else cout << "Deletion cancelled.\n";
            return;
        }
        
        ListNode<Book>* prev = globalBookList.getHead();
        ListNode<Book>* current = prev->next;
        while (current) {
            if (current->data.id == id) {
                cout << "\nFound book to delete:\n";
                current->data.display();
                cout << "\nAre you sure you want to delete this book? (y/n): ";
                char confirm;
                cin >> confirm;
                clearInputBuffer();
                
                if (confirm == 'y' || confirm == 'Y') {
                    globalBookGraph.removeBook(id);
                    prev->next = current->next;
                    delete current;
                    cout << "✓ Book deleted successfully.\n";
                } else cout << "Deletion cancelled.\n";
                return;
            }
            prev = current;
            current = current->next;
        }
        cout << "Book not found.\n";
    }
    
    void sortBooks() {
        cout << "\n=== SORT BOOKS ===\n";
        if (globalBookList.isEmpty() || !globalBookList.getHead()->next) {
            cout << "Not enough books to sort.\n";
            return;
        }
        
        cout << "Sort by:\n1. Title (A-Z)\n2. Author (A-Z)\n3. Genre (A-Z)\n4. ISBN (Ascending)\nChoice: ";
        int choice = getValidInt("", 1, 4);
        bool swapped;
        
        do {
            swapped = false;
            ListNode<Book>* current = globalBookList.getHead();
            while (current && current->next) {
                bool shouldSwap = false;
                switch (choice) {
                    case 1: shouldSwap = strcmp(current->data.title, current->next->data.title) > 0; break;
                    case 2: shouldSwap = strcmp(current->data.author, current->next->data.author) > 0; break;
                    case 3: shouldSwap = strcmp(current->data.genre, current->next->data.genre) > 0; break;
                    case 4: shouldSwap = current->data.isbn > current->next->data.isbn; break;
                }
                
                if (shouldSwap) {
                    Book temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;
                    swapped = true;
                }
                current = current->next;
            }
        } while (swapped);
        
        string sortBy[] = {"Title", "Author", "Genre", "ISBN"};
        cout << "\n✓ Books sorted by " << sortBy[choice - 1] << " successfully!\n";
    }
    
    void run() {
        int choice;
        do {
            cout << "\n===== BOOK CATALOG =====\n1. Add Book\n2. Display All Books\n3. Search Book\n"
                 << "4. Find Related Books\n5. Delete Book\n6. Sort Books\n7. Genre Statistics\n"
                 << "8. Return to Main Menu\n========================\nEnter choice: ";
            
            if (!(cin >> choice)) {
                cout << "Error: Invalid input.\n";
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();
            
            switch (choice) {
                case 1: addBook(); break;
                case 2: displayAll(); break;
                case 3: searchBook(); break;
                case 4: findRelatedBooks(); break;
                case 5: deleteBook(); break;
                case 6: sortBooks(); break;
                case 7: displayGenreStatistics(); break;
                case 8: cout << "Returning to main menu...\n"; break;
                default: cout << "Invalid choice.\n";
            }
        } while (choice != 8);
    }
};

void runBookCatalog() {
    BookCatalog catalog;
    catalog.run();
}

//Library analytics
int compareByPopularity(const Book& a, const Book& b) {
    if (a.timesBorrowed < b.timesBorrowed) return 1;
    if (a.timesBorrowed > b.timesBorrowed) return -1;
    return strcmp(a.title, b.title);
}

class LibraryAnalytics {
private:
    BST<Book> popularTree;
    
    void buildPopularityTree() {
        popularTree.clear();
        ListNode<Book>* current = globalBookList.getHead();
        while (current) {
            popularTree.insert(current->data, compareByPopularity);
            current = current->next;
        }
    }
    
    static void displayBookStats(const Book& b) {
        cout << "  " << b.title << " - Borrowed: " << b.timesBorrowed 
             << " times, Available: " << b.availableCopies << "/" << b.totalCopies << endl;
    }

public:
    void showMostPopular() {
        cout << "\n=== MOST POPULAR BOOKS ===\n";
        buildPopularityTree();
        if (popularTree.isEmpty()) cout << "No books in system.\n";
        else {
            cout << "Books sorted by popularity:\n";
            popularTree.inorder(displayBookStats);
        }
    }
    
    void showStatistics() {
        cout << "\n=== LIBRARY STATISTICS ===\n";
        if (globalBookList.isEmpty()) {
            cout << "No books in system.\n";
            return;
        }
        
        int totalBooks = 0, totalCopies = 0, availableCopies = 0, totalBorrows = 0;
        ListNode<Book>* current = globalBookList.getHead();
        while (current) {
            totalBooks++;
            totalCopies += current->data.totalCopies;
            availableCopies += current->data.availableCopies;
            totalBorrows += current->data.timesBorrowed;
            current = current->next;
        }
        
        cout << "Total unique books: " << totalBooks << "\nTotal copies: " << totalCopies
             << "\nAvailable copies: " << availableCopies << " (" 
             << (totalCopies > 0 ? (availableCopies * 100 / totalCopies) : 0) << "%)"
             << "\nBorrowed copies: " << (totalCopies - availableCopies)
             << "\nTotal borrows: " << totalBorrows << "\nAverage borrows per book: "
             << (totalBooks > 0 ? (float)totalBorrows / totalBooks : 0) << endl;
    }
    
    void showGenreDistribution() {
        cout << "\n=== GENRE DISTRIBUTION ===\n";
        if (globalBookList.isEmpty()) {
            cout << "No books in system.\n";
            return;
        }
        
        struct GenreCount { char genre[50]; int count; };
        LinkedList<GenreCount> genreCounts;
        ListNode<Book>* current = globalBookList.getHead();
        
        while (current) {
            bool found = false;
            ListNode<GenreCount>* genreNode = genreCounts.getHead();
            while (genreNode) {
                if (strcmp(genreNode->data.genre, current->data.genre) == 0) {
                    genreNode->data.count++;
                    found = true;
                    break;
                }
                genreNode = genreNode->next;
            }
            if (!found) {
                GenreCount newGenre;
                strcpy(newGenre.genre, current->data.genre);
                newGenre.count = 1;
                genreCounts.addLast(newGenre);
            }
            current = current->next;
        }
        
        ListNode<GenreCount>* genreNode = genreCounts.getHead();
        while (genreNode) {
            cout << "  " << genreNode->data.genre << ": " << genreNode->data.count << " books\n";
            genreNode = genreNode->next;
        }
    }
    
    void showMemberStatistics() {
        cout << "\n=== MEMBER STATISTICS ===\n";
        if (globalMemberList.isEmpty()) {
            cout << "No members in system.\n";
            return;
        }
        
        int totalMembers = 0, activeBorrowers = 0, totalBorrowed = 0;
        ListNode<Member>* current = globalMemberList.getHead();
        while (current) {
            totalMembers++;
            if (current->data.borrowedCount > 0) {
                activeBorrowers++;
                totalBorrowed += current->data.borrowedCount;
            }
            current = current->next;
        }
        
        cout << "Total members: " << totalMembers << "\nActive borrowers: " << activeBorrowers << " ("
             << (totalMembers > 0 ? (activeBorrowers * 100 / totalMembers) : 0) << "%)"
             << "\nAverage books per borrower: "
             << (activeBorrowers > 0 ? (float)totalBorrowed / activeBorrowers : 0) << endl;
    }
    
    void run() {
        int choice;
        do {
            cout << "\n===== LIBRARY ANALYTICS =====\n"
                 << "1. Show Most Popular Books\n2. Show Library Statistics\n"
                 << "3. Show Genre Distribution\n4. Show Member Statistics\n5. Return to Main Menu\n"
                 << "==============================\nEnter choice: ";
            
            if (!(cin >> choice)) {
                cout << "Error: Invalid input.\n";
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();
            
            switch (choice) {
                case 1: showMostPopular(); break;
                case 2: showStatistics(); break;
                case 3: showGenreDistribution(); break;
                case 4: showMemberStatistics(); break;
                case 5: cout << "Returning...\n"; break;
                default: cout << "Invalid choice.\n";
            }
        } while (choice != 5);
    }
};

void runLibraryAnalytics() {
    LibraryAnalytics analytics;
    analytics.run();
}

//Library transactions
class LibrarySystem {
private:
    LinkedList<Transaction> transactions;
    
    Book* findBook(int bookId) {
        ListNode<Book>* current = globalBookList.getHead();
        while (current) {
            if (current->data.id == bookId) return &(current->data);
            current = current->next;
        }
        return nullptr;
    }
    
    Member* findMember(int memberId) {
        ListNode<Member>* current = globalMemberList.getHead();
        while (current) {
            if (current->data.id == memberId) return &(current->data);
            current = current->next;
        }
        return nullptr;
    }
    
    bool canBorrow(int memberId) {
        int count = 0;
        ListNode<Transaction>* current = transactions.getHead();
        while (current) {
            if (current->data.memberId == memberId && !current->data.isReturned && ++count >= 3) return false;
            current = current->next;
        }
        return true;
    }

public:
    void checkoutBook() {
        cout << "\n=== CHECKOUT BOOK ===\n";
        int memberId = getValidInt("Member ID: ", 1000, 9999);
        Member* member = findMember(memberId);
        if (!member) { cout << "Member not found.\n"; return; }
        if (!canBorrow(memberId)) { cout << "Member has 3 books already.\n"; return; }
        
        int bookId = getValidInt("Book ID: ", 1000, 9999);
        Book* book = findBook(bookId);
        if (!book) { cout << "Book not found.\n"; return; }
        if (book->availableCopies <= 0) { cout << "No copies available.\n"; return; }
        
        int days = getValidInt("Days to borrow (1-30): ", 1, 30);
        Transaction trans(memberId, bookId, days);
        transactions.addLast(trans);
        
        book->availableCopies--;
        book->timesBorrowed++;
        member->borrowedCount++;
        
        cout << "\nCheckout successful!\nTransaction ID: " << trans.id << "\nDue date: ";
        char buffer[80];
        struct tm* timeinfo = localtime(&trans.dueDate);
        strftime(buffer, sizeof(buffer), "%Y-%m-%d", timeinfo);
        cout << buffer << endl;
    }
    
    void returnBook() {
        cout << "\n=== RETURN BOOK ===\n";
        int transId = getValidInt("Transaction ID: ", 10000, 99999);
        ListNode<Transaction>* current = transactions.getHead();
        
        while (current) {
            if (current->data.id == transId && !current->data.isReturned) {
                current->data.isReturned = true;
                current->data.returnDate = time(nullptr);
                
                if (current->data.isOverdue()) {
                    int days = current->data.daysOverdue();
                    current->data.fine = days * 2.0;
                    cout << "Overdue " << days << " days. Fine: $" << current->data.fine << endl;
                }
                
                Book* book = findBook(current->data.bookId);
                if (book) book->availableCopies++;
                Member* member = findMember(current->data.memberId);
                if (member) member->borrowedCount--;
                
                cout << "Book returned.\n";
                return;
            }
            current = current->next;
        }
        cout << "Transaction not found.\n";
    }
    
    void viewOverdue() {
        cout << "\n=== OVERDUE BOOKS ===\n";
        bool found = false;
        ListNode<Transaction>* current = transactions.getHead();
        
        while (current) {
            if (!current->data.isReturned && current->data.isOverdue()) {
                if (!found) {
                    cout << "TransID\tBookID\tDays\tFine\n----------------------------\n";
                    found = true;
                }
                int days = current->data.daysOverdue();
                cout << current->data.id << "\t" << current->data.bookId << "\t"
                     << days << "\t$" << (days * 2.0) << endl;
            }
            current = current->next;
        }
        if (!found) cout << "No overdue books.\n";
    }
    
    void viewTransactions() {
        cout << "\n=== TRANSACTIONS ===\n";
        if (transactions.isEmpty()) { cout << "No transactions.\n"; return; }
        
        ListNode<Transaction>* current = transactions.getHead();
        int count = 1;
        cout << "No.\tTransID\tBookID\tStatus\n----------------------------\n";
        
        while (current) {
            cout << count++ << ".\t" << current->data.id << "\t" << current->data.bookId << "\t"
                 << (current->data.isReturned ? "Returned" : "Borrowed") << endl;
            current = current->next;
        }
    }
    
    void run() {
        int choice;
        do {
            cout << "\n===== LIBRARY SYSTEM =====\n1. Checkout Book\n2. Return Book\n"
                 << "3. View Overdue Books\n4. View Transactions\n5. Return to Main Menu\n"
                 << "===========================\nEnter choice: ";
            
            if (!(cin >> choice)) {
                cout << "Error: Invalid input.\n";
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();
            
            switch (choice) {
                case 1: checkoutBook(); break;
                case 2: returnBook(); break;
                case 3: viewOverdue(); break;
                case 4: viewTransactions(); break;
                case 5: cout << "Returning...\n"; break;
                default: cout << "Invalid choice.\n";
            }
        } while (choice != 5);
    }
};

void runLibrarySystem() {
    LibrarySystem system;
    system.run();
}

//Member management
class MemberManagement {
private:
    static const int MAX_RECENT = 5;
    
    struct RecentMember {
        int id;
        char name[50];
        char phone[15];
        time_t joinTime;
    };
    
    RecentMember recentMembers[MAX_RECENT];
    int recentCount;
    
    bool isValidName(const char* name) {
        for (int i = 0; name[i] != '\0'; i++)
            if (!isalpha(name[i]) && name[i] != ' ') return false;
        return strlen(name) > 0;
    }
    
    void addToRecent(const Member& member) {
        if (recentCount < MAX_RECENT) {
            recentMembers[recentCount].id = member.id;
            strcpy(recentMembers[recentCount].name, member.name);
            strcpy(recentMembers[recentCount].phone, member.phone);
            recentMembers[recentCount].joinTime = time(nullptr);
            recentCount++;
        } else {
            for (int i = 0; i < MAX_RECENT - 1; i++) recentMembers[i] = recentMembers[i + 1];
            recentMembers[MAX_RECENT - 1].id = member.id;
            strcpy(recentMembers[MAX_RECENT - 1].name, member.name);
            strcpy(recentMembers[MAX_RECENT - 1].phone, member.phone);
            recentMembers[MAX_RECENT - 1].joinTime = time(nullptr);
        }
    }

public:
    MemberManagement() : recentCount(0) {
        for (int i = 0; i < MAX_RECENT; i++) {
            recentMembers[i].id = 0;
            recentMembers[i].name[0] = recentMembers[i].phone[0] = '\0';
            recentMembers[i].joinTime = 0;
        }
    }
    
    void addMember() {
        cout << "\n=== REGISTER NEW MEMBER ===\n";
        char name[50], phone[15];
        
        while (true) {
            cout << "Enter full name (letters and spaces only): ";
            cin.getline(name, 50);
            if (strlen(name) == 0) cout << "Error: Name cannot be empty.\n";
            else if (isValidName(name)) break;
            else cout << "Error: Name can only contain letters and spaces.\n";
        }
        
        while (true) {
            cout << "Enter phone number: ";
            cin.getline(phone, 15);
            if (strlen(phone) == 0) cout << "Error: Phone number cannot be empty.\n";
            else if (isValidPhone(phone)) break;
            else cout << "Error: Invalid phone number format.\nValid formats: 1234567890, 123-456-7890, (123) 456-7890\n";
        }
        
        ListNode<Member>* current = globalMemberList.getHead();
        while (current) {
            if (strcmp(current->data.name, name) == 0) {
                cout << "\nMember already exists with this name:\n";
                current->data.display();
                cout << "\nCannot register duplicate member.\n";
                return;
            }
            current = current->next;
        }
        
        Member newMember(name, phone);
        globalMemberList.addLast(newMember);
        addToRecent(newMember);
        
        cout << "\n=== MEMBER REGISTERED SUCCESSFULLY ===\nMember ID: " << newMember.id 
             << "\nName: " << newMember.name << "\nPhone: " << newMember.phone << "\nRegistration Date: ";
        
        char buffer[80];
        time_t now = time(nullptr);
        struct tm* timeinfo = localtime(&now);
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", timeinfo);
        cout << buffer << endl;
    }
    
    void viewRecentMembers() {
        cout << "\n=== RECENTLY REGISTERED MEMBERS ===\n";
        if (recentCount == 0) {
            cout << "No recent members.\n";
            return;
        }
        
        cout << "No.\tID\tName\t\t\tPhone\t\t\tJoin Date\n"
             << "---------------------------------------------------------------\n";
        
        for (int i = 0; i < recentCount; i++) {
            char timeBuf[20];
            struct tm* timeinfo = localtime(&recentMembers[i].joinTime);
            strftime(timeBuf, sizeof(timeBuf), "%Y-%m-%d", timeinfo);
            
            cout << i + 1 << ".\t" << recentMembers[i].id << "\t"
                 << (strlen(recentMembers[i].name) > 15 ? string(recentMembers[i].name).substr(0, 15) + "..." : recentMembers[i].name) << "\t"
                 << recentMembers[i].phone << "\t\t" << timeBuf << endl;
        }
        cout << "\nTotal recent members: " << recentCount << endl;
    }
    
    void displayAllMembers() {
        cout << "\n=== ALL REGISTERED MEMBERS ===\n";
        if (globalMemberList.isEmpty()) {
            cout << "No members registered yet.\n";
            return;
        }
        
        ListNode<Member>* current = globalMemberList.getHead();
        int count = 1, totalMembers = 0, activeBorrowers = 0;
        
        cout << "No.\tID\tName\t\t\tPhone\t\t\tBorrowed\n"
             << "---------------------------------------------------------------\n";
        
        while (current) {
            totalMembers++;
            if (current->data.borrowedCount > 0) activeBorrowers++;
            
            cout << count++ << ".\t" << current->data.id << "\t"
                 << (strlen(current->data.name) > 15 ? string(current->data.name).substr(0, 15) + "..." : current->data.name) << "\t"
                 << current->data.phone << "\t\t" << current->data.borrowedCount << "/3" << endl;
            current = current->next;
        }
        
        cout << "\n=== MEMBER STATISTICS ===\nTotal members: " << totalMembers 
             << "\nActive borrowers: " << activeBorrowers << " (" 
             << (totalMembers > 0 ? (activeBorrowers * 100 / totalMembers) : 0) << "%)\nMembers at borrowing limit: ";
        
        int atLimit = 0;
        current = globalMemberList.getHead();
        while (current) {
            if (current->data.borrowedCount >= 3) atLimit++;
            current = current->next;
        }
        cout << atLimit << endl;
    }
    
    void searchMember() {
        cout << "\n=== SEARCH MEMBER ===\n";
        if (globalMemberList.isEmpty()) {
            cout << "No members registered yet.\n";
            return;
        }
        
        cout << "Search by:\n1. Member ID\n2. Name\n3. Phone Number\nChoice: ";
        int choice = getValidInt("", 1, 3);
        
        if (choice == 1) {
            int id = getValidInt("Enter member ID: ", 1000, 9999);
            ListNode<Member>* current = globalMemberList.getHead();
            while (current) {
                if (current->data.id == id) {
                    cout << "\n=== MEMBER FOUND ===\n";
                    current->data.display();
                    return;
                }
                current = current->next;
            }
            cout << "Member not found.\n";
        }
        else if (choice == 2) {
            char name[50];
            cout << "Enter name (or part of name): ";
            cin.getline(name, 50);
            cout << "\nSearch results for: " << name << "\n----------------------------------------\n";
            
            ListNode<Member>* current = globalMemberList.getHead();
            bool found = false;
            int count = 0;
            
            while (current) {
                if (strstr(current->data.name, name)) {
                    if (!found) {
                        cout << "No.\tID\tName\t\t\tPhone\t\tBorrowed\n------------------------------------------------\n";
                        found = true;
                    }
                    count++;
                    cout << count << ".\t" << current->data.id << "\t"
                         << (strlen(current->data.name) > 15 ? string(current->data.name).substr(0, 15) + "..." : current->data.name) << "\t"
                         << current->data.phone << "\t" << current->data.borrowedCount << "/3" << endl;
                }
                current = current->next;
            }
            if (!found) cout << "No members found.\n";
        }
        else if (choice == 3) {
            char phone[15];
            cout << "Enter phone number (or part): ";
            cin.getline(phone, 15);
            cout << "\nSearch results for: " << phone << "\n----------------------------------------\n";
            
            ListNode<Member>* current = globalMemberList.getHead();
            bool found = false;
            int count = 0;
            
            while (current) {
                if (strstr(current->data.phone, phone)) {
                    if (!found) {
                        cout << "No.\tID\tName\t\t\tPhone\t\tBorrowed\n------------------------------------------------\n";
                        found = true;
                    }
                    count++;
                    cout << count << ".\t" << current->data.id << "\t" << current->data.name << "\t"
                         << current->data.phone << "\t" << current->data.borrowedCount << "/3" << endl;
                }
                current = current->next;
            }
            if (!found) cout << "No members found.\n";
        }
    }
    
    void updateMember() {
        cout << "\n=== UPDATE MEMBER INFORMATION ===\n";
        if (globalMemberList.isEmpty()) {
            cout << "No members registered yet.\n";
            return;
        }
        
        int id = getValidInt("Enter member ID: ", 1000, 9999);
        ListNode<Member>* current = globalMemberList.getHead();
        
        while (current) {
            if (current->data.id == id) {
                cout << "\nCurrent member information:\n";
                current->data.display();
                cout << "\nWhat would you like to update?\n1. Update Name\n2. Update Phone Number\n"
                     << "3. Update Both\n4. Cancel\nChoice: ";
                
                int choice = getValidInt("", 1, 4);
                if (choice == 4) {
                    cout << "Update cancelled.\n";
                    return;
                }
                
                if (choice == 1 || choice == 3) {
                    char newName[50];
                    while (true) {
                        cout << "Enter new name (letters and spaces only): ";
                        cin.getline(newName, 50);
                        if (strlen(newName) == 0) cout << "Error: Name cannot be empty.\n";
                        else if (isValidName(newName)) {
                            strcpy(current->data.name, newName);
                            cout << "Name updated successfully.\n";
                            break;
                        } else cout << "Error: Name can only contain letters and spaces.\n";
                    }
                }
                
                if (choice == 2 || choice == 3) {
                    char newPhone[15];
                    while (true) {
                        cout << "Enter new phone number: ";
                        cin.getline(newPhone, 15);
                        if (strlen(newPhone) == 0) cout << "Error: Phone number cannot be empty.\n";
                        else if (isValidPhone(newPhone)) {
                            strcpy(current->data.phone, newPhone);
                            cout << "Phone number updated successfully.\n";
                            break;
                        } else cout << "Error: Invalid phone number format.\n";
                    }
                }
                
                cout << "\nUpdated member information:\n";
                current->data.display();
                return;
            }
            current = current->next;
        }
        cout << "Member not found.\n";
    }
    
    void deleteMember() {
        cout << "\n=== DELETE MEMBER ===\n";
        if (globalMemberList.isEmpty()) {
            cout << "No members registered yet.\n";
            return;
        }
        
        int id = getValidInt("Enter member ID: ", 1000, 9999);
        Member* memberToDelete = nullptr;
        ListNode<Member>* current = globalMemberList.getHead();
        
        while (current) {
            if (current->data.id == id) {
                memberToDelete = &(current->data);
                break;
            }
            current = current->next;
        }
        
        if (!memberToDelete) {
            cout << "Member not found.\n";
            return;
        }
        
        if (memberToDelete->borrowedCount > 0) {
            cout << "\nCannot delete member. Member has " << memberToDelete->borrowedCount 
                 << " borrowed book(s).\nPlease return all books before deleting the member.\n";
            return;
        }
        
        cout << "\nMember to delete:\n";
        memberToDelete->display();
        cout << "\nAre you sure you want to delete this member? (y/n): ";
        char confirm;
        cin >> confirm;
        clearInputBuffer();
        
        if (confirm != 'y' && confirm != 'Y') {
            cout << "Deletion cancelled.\n";
            return;
        }
        
        if (globalMemberList.getHead()->data.id == id) {
            Member temp;
            globalMemberList.removeFirst(temp);
            cout << "Member deleted successfully.\n";
            return;
        }
        
        ListNode<Member>* prev = globalMemberList.getHead();
        ListNode<Member>* curr = prev->next;
        while (curr) {
            if (curr->data.id == id) {
                prev->next = curr->next;
                delete curr;
                cout << "Member deleted successfully.\n";
                
                for (int i = 0; i < recentCount; i++) {
                    if (recentMembers[i].id == id) {
                        for (int j = i; j < recentCount - 1; j++) recentMembers[j] = recentMembers[j + 1];
                        recentCount--;
                        recentMembers[recentCount].id = 0;
                        recentMembers[recentCount].name[0] = recentMembers[recentCount].phone[0] = '\0';
                        recentMembers[recentCount].joinTime = 0;
                        break;
                    }
                }
                return;
            }
            prev = curr;
            curr = curr->next;
        }
        cout << "Error: Member not found in list.\n";
    }
    
    void run() {
        int choice;
        do {
            cout << "\n===== MEMBER MANAGEMENT SYSTEM =====\n1. Register New Member\n2. View Recent Members\n"
                 << "3. Display All Members\n4. Search Member\n5. Update Member Information\n"
                 << "6. Delete Member\n7. Return to Main Menu\n=====================================\nEnter choice: ";
            
            if (!(cin >> choice)) {
                cout << "Error: Invalid input.\n";
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();
            
            switch (choice) {
                case 1: addMember(); break;
                case 2: viewRecentMembers(); break;
                case 3: displayAllMembers(); break;
                case 4: searchMember(); break;
                case 5: updateMember(); break;
                case 6: deleteMember(); break;
                case 7: cout << "Returning to main menu...\n"; break;
                default: cout << "Invalid choice.\n";
            }
        } while (choice != 7);
    }
};

void runMemberManagement() {
    MemberManagement manager;
    manager.run();
}

//Main function
int main() {
    int choice;
    cout << "===== LIBRARY MANAGEMENT SYSTEM =====\n\n";
    
    do {
        cout << "\n=== MAIN MENU ===\n1. Book Catalog Management\n2. Library Transactions \n"
             << "3. Member Management \n4. Library Analytics \n5. Exit\n"
             << "=================================\nEnter choice: ";
        
        if (!(cin >> choice)) {
            cout << "Error: Invalid input.\n";
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        
        switch (choice) {
            case 1: runBookCatalog(); break;
            case 2: runLibrarySystem(); break;
            case 3: runMemberManagement(); break;
            case 4: runLibraryAnalytics(); break;
            case 5: cout << "\n===== Thank You =====\n"; break;
            default: cout << "Error: Invalid choice.\n";
        }
    } while (choice != 5);
    
    return 0;
}