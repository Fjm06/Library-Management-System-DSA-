#include <iostream>
#include <fstream>
#include <cstring>
#include <ctime>
#include <cstdlib>
#include <limits>
#include <cstdio>
#include <sstream>
#include <iomanip>

using namespace std;

// -----------------------------
// Helper: convert string to lowercase (C++98 safe)
// -----------------------------
string toLower(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.length(); ++i) {
        char c = r[i];
        if (c >= 'A' && c <= 'Z') r[i] = c + ('a' - 'A');
    }
    return r;
}

// trim leading/trailing whitespace (spaces, tabs, CR, LF)
string trim(const string& s) {
    size_t i = 0;
    while (i < s.size() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n')) ++i;
    if (i == s.size()) return string("");
    size_t j = s.size() - 1;
    while (j > i && (s[j] == ' ' || s[j] == '\t' || s[j] == '\r' || s[j] == '\n')) --j;
    return s.substr(i, j - i + 1);
}

// -----------------------------
// Book Node
// -----------------------------
struct Book {
    string title, author, isbn;
    int totalCopies;
    int availableCopies;
    Book* next;
    Book(const string& t="", const string& a="", const string& i="", int copies=1) {
        title = t; author = a; isbn = i;
        totalCopies = (copies > 0 ? copies : 1);
        availableCopies = totalCopies;
        next = NULL;
    }
};

// -----------------------------
// User Node
// -----------------------------
struct User {
    string id, name, contact;
    User* next;
    User(const string& uid="", const string& uname="", const string& ucontact="") {
        id = uid; name = uname; contact = ucontact; next = NULL;
    }
};

// -----------------------------
// Transaction Node
// -----------------------------
struct Tx {
    string id, isbn, username, action, timestamp;
    Tx* next;
    Tx() { next = NULL; }
};

// -----------------------------
// Library Class
// -----------------------------
class Library {
    private:
        Book* head;      // pointer to linked list of books
        User* userHead;  // pointer to linked list of users
        Tx* txHead;      // pointer to linked list of transactions

        // indexing array for sorting/search view
        Book* indexArray[500];
        int indexCount;  // number of entries in indexArray
        int sortMode;    // 0 = title, 1 = author

    public:
        Library() {
            head = NULL; userHead = NULL; txHead = NULL;
            indexCount = 0; sortMode = 0;
            srand((unsigned)time(NULL));
        }

        ~Library() {
            // Delete all books
            Book* b = head;
            while (b) {
                Book* temp = b;
                b = b->next;
                delete temp;
            }

            // Delete all users
            User* u = userHead;
            while (u) {
                User* temp = u;
                u = u->next;
                delete temp;
            }

            // Delete all transactions
            Tx* t = txHead;
            while (t) {
                Tx* temp = t;
                t = t->next;
                delete temp;
            }
        }
        string fitField(const string &s, int width) {
            if ((int)s.size() <= width) {
                // pad on the right to exactly width
                string r = s;
                while ((int)r.size() < width) r += ' ';
             return r;
        }
            if (width <= 3) return s.substr(0, width); // can't append "..."
            return s.substr(0, width - 3) + "...";
        }

        string getTimestamp() {
            time_t now = time(NULL);
            char* dt = ctime(&now);
            if (dt != NULL) {
                size_t len = strlen(dt);
                if (len > 0 && dt[len-1] == '\n') dt[len-1] = '\0';
                return string(dt);
            }
            return string("");
        }

        // -----------------------------
        // Users
        // -----------------------------
        User* findUserById(const string& id) {
            User* u = userHead;
            while (u) { if (u->id == id) return u; u = u->next; }
            return NULL;
        }

        void addUser(const string& id, const string& name, const string& contact) {
            if (trim(id).empty() || trim(name).empty() || trim(contact).empty()) { cout << "Invalid input!\n"; return; }
            if (findUserById(id)) { cout << "User ID already exists!\n"; return; }
            User* u = new User(id, name, contact);
            u->next = userHead; userHead = u;
            cout << "User added successfully.\n";
        }

        void listUsers() {
            if (!userHead) {
                cout << "No users registered.\n";
                return;
            }
            const int W_UNAME = 16;
            const int W_FULLNAME = 26;
            const int W_PHONE = 14;
            const int W_EMAIL = 30;
            const int W_BOOKS = 13;

            cout << "\n=== USER LIST ===\n";

            // Header
            cout << left << setw(W_UNAME)   << "User ID" << "  "
            << left << setw(W_FULLNAME)<< "Full Name" << "  "
            << right << setw(W_PHONE)   << "Contact"<< "\n";

            // Separator line
            int totalW = W_UNAME + W_FULLNAME + W_PHONE + W_EMAIL + W_BOOKS + 8;
            for (int i = 0; i < totalW; i++) cout << "-";
            cout << "\n";

            // Print each user
            User* u = userHead;
            while (u) {
            cout << left << fitField(u->id,  W_UNAME)    << "  "
             << left << fitField(u->name,  W_FULLNAME) << "  "
             << right << fitField(u->contact,     W_PHONE)    << "  \n";

            u = u->next;
            }
        }


        void searchUser(const string& key_orig) {
            if (!userHead) { cout << "No users registered.\n"; return; }
            string key = key_orig;
            while (!key.empty() && (key[key.size()-1] == '\r' || key[key.size()-1] == '\n')) key.erase(key.size()-1);
            string lk = toLower(trim(key));

            bool found = false;
            User* u = userHead;
            while (u) {
                string uid = toLower(u->id);
                string uname = toLower(u->name);
                if (uid.find(lk) != string::npos || uname.find(lk) != string::npos) {
                    if (!found) cout << "\n=== User Search Results ===\n";
                    found = true;
                    cout << "ID: " << u->id << ", Name: " << u->name << ", Contact: " << u->contact << "\n";
                }
                u = u->next;
            }
            if (!found) cout << "No users found matching \"" << key << "\".\n";
        }

        bool hasUsers() { return userHead != NULL; }

        // -----------------------------
        // Books
        // -----------------------------
        Book* findBookByISBN(const string& isbn) {
            Book* b = head;
            while (b) { if (b->isbn == isbn) return b; b = b->next; }
            return NULL;
        }

        void addBook(const string& t, const string& a, const string& i, int copies=1) {
            if (trim(t).empty() || trim(a).empty() || trim(i).empty() || copies <= 0) { cout << "Invalid input!\n"; return; }
            if (findBookByISBN(i)) { cout << "Book with this ISBN already exists!\n"; return; }
            Book* b = new Book(t, a, i, copies);
            b->next = head; head = b;
            cout << "Book added successfully.\n";
        }

        bool hasBooks() { return head != NULL; }

        // Populate indexArray from linked list
        void populateIndex() {
            indexCount = 0;
            Book* cur = head;
            while (cur && indexCount < 500) { indexArray[indexCount++] = cur; cur = cur->next; }
        }

        // -----------------------------
        // Merge sort for indexArray (title or author based on sortMode)
        // -----------------------------
        void merge(Book* arr[], int l, int m, int r) {
            int n1 = m - l + 1;
            int n2 = r - m;
            // local arrays (bounded)
            Book* L[500]; Book* R[500];
            int i;
            for (i = 0; i < n1; ++i) L[i] = arr[l + i];
            for (i = 0; i < n2; ++i) R[i] = arr[m + 1 + i];

            int p = 0, q = 0, k = l;
            while (p < n1 && q < n2) {
                bool takeLeft = false;
                if (sortMode == 0) { // title
                    if (toLower(L[p]->title) <= toLower(R[q]->title)) takeLeft = true;
                } else { // author
                    if (toLower(L[p]->author) <= toLower(R[q]->author)) takeLeft = true;
                }

                if (takeLeft) arr[k++] = L[p++]; else arr[k++] = R[q++];
            }
            while (p < n1) arr[k++] = L[p++];
            while (q < n2) arr[k++] = R[q++];
        }

        void mergeSort(Book* arr[], int l, int r) {
            if (l < r) {
                int m = l + (r - l) / 2;
                mergeSort(arr, l, m);
                mergeSort(arr, m + 1, r);
                merge(arr, l, m, r);
            }
        }

        void sortIndex() { if (indexCount > 1) mergeSort(indexArray, 0, indexCount - 1); }

        void listBooks() {
            if (!head) { cout << "No books in library.\n"; return; }
            populateIndex();
            sortIndex();

            // column widths
            const int W_TITLE = 36;
            const int W_AUTHOR = 20;
            const int W_ISBN = 12;
            const int W_AVAIL = 10;

            // header
            cout << "\n=== BOOK LIST ===\n";
            // print column headings aligned
            cout << left << setw(W_TITLE) << "Title"
                 << "  " << left << setw(W_AUTHOR) << "Author"
                 << "  " << left << setw(W_ISBN) << "ISBN"
                 << "  " << right << setw(W_AVAIL) << "Available" << "\n";

            // separator line (optional)
            int totalWidth = W_TITLE + 2 + W_AUTHOR + 2 + W_ISBN + 2 + W_AVAIL;
            for (int i = 0; i < totalWidth; ++i) cout << "-";
            cout << "\n";

            for (int i = 0; i < indexCount; ++i) {
                Book* b = indexArray[i];
                string title = fitField(b->title, W_TITLE);
                string author = fitField(b->author, W_AUTHOR);
                string isbn = fitField(b->isbn, W_ISBN);

                // Build availability string like "2/4" and right-align it
                char availBuf[32];
                sprintf(availBuf, "%d/%d", b->availableCopies, b->totalCopies);
                string availStr = availBuf;

                cout << left << title << "  "
                     << left << author << "  "
                     << left << isbn << "  "
                     << right << setw(W_AVAIL) << availStr << "\n";
            }
        }

        // -----------------------------
        // Search (books by title/author/isbn)
        // -----------------------------
        void searchBook(const string& key_orig) {
            if (!head) { cout << "No books in library.\n"; return; }

            string key = key_orig;
            while (!key.empty() && (key[key.size()-1] == '\r' || key[key.size()-1] == '\n')) key.erase(key.size()-1);
            string lk = toLower(trim(key));

            populateIndex();
            // default search sorted by title
            sortMode = 0; sortIndex();

            bool found = false;
            for (int i = 0; i < indexCount; ++i) {
                Book* b = indexArray[i];
                string t = toLower(b->title);
                string a = toLower(b->author);
                string is = toLower(b->isbn);
                if (t.find(lk) != string::npos || a.find(lk) != string::npos || is.find(lk) != string::npos) {
                    if (!found) cout << "\n=== Search Results ===\n";
                    found = true;
                    cout << "Title: " << b->title << ", Author: " << b->author << ", ISBN: " << b->isbn
                         << ", Available: " << b->availableCopies << "/" << b->totalCopies << "\n";
                }
            }
            if (!found) cout << "No books found matching \"" << key << "\".\n";
        }

        // -----------------------------
        // Transactions
        // -----------------------------
        void addTransaction(const string& isbn, const string& userId, const string& action) {
            Tx* t = new Tx();
            t->isbn = isbn;
            t->username = userId;
            t->action = action;
            t->timestamp = getTimestamp();

            // create a simple ID using rand + time to reduce collision risk
            char buf[128];
            sprintf(buf, "TX-%d-%u", rand() % 100000, (unsigned)time(NULL));
            t->id = string(buf);

            t->next = txHead; txHead = t;
        }

        bool borrowedByUser(const string& isbn, const string& userId) {
            Tx* t = txHead;
            // net BORROW > RETURN for this isbn and user
            int borrowCount = 0;
            int returnCount = 0;
            while (t) {
                if (t->isbn == isbn && t->username == userId) {
                    if (t->action == "BORROW") borrowCount++;
                    else if (t->action == "RETURN") returnCount++;
                }
                t = t->next;
            }
            return (borrowCount > returnCount);
        }

        void borrowBook(const string& isbn, const string& userId) {
            User* u = findUserById(userId);
            if (!u) { cout << "User not registered!\n"; return; } 
            
            Book* b = findBookByISBN(isbn);
            if (!b) { cout << "Book not found!\n"; return; }
            if (b->availableCopies <= 0) { cout << "No available copies right now.\n"; return; }

            b->availableCopies--;
            addTransaction(isbn, userId, "BORROW");
            cout << "Book borrowed successfully.\n";
        }

        void returnBook(const string& isbn, const string& userId) {
            User* u = findUserById(userId);
            if (!u) { cout << "User not registered!\n"; return; }
            Book* b = findBookByISBN(isbn);
            if (!b) { cout << "Book not found!\n"; return; }
            if (!borrowedByUser(isbn, userId)) { cout << "This user did not borrow this book or already returned.\n"; return; }

            b->availableCopies++;
            if (b->availableCopies > b->totalCopies) b->availableCopies = b->totalCopies; // safety
            addTransaction(isbn, userId, "RETURN");
            cout << "Book returned successfully.\n";
        }

        void showTransactions() {
            if (!txHead) { 
                cout << "No transactions.\n"; 
                return; 
            }

            // Column widths
            const int W_ID = 18;
            const int W_ISBN = 12;
            const int W_USER = 8;
            const int W_ACTION = 8;
            const int W_TIME = 20;

            cout << "\n=== Transaction History (most recent first) ===\n";

            // Header
            cout << left << setw(W_ID) << "TX ID" << "  "
                 << left << setw(W_ISBN) << "ISBN" << "  "
                 << left << setw(W_USER) << "User" << "  "
                 << left << setw(W_ACTION) << "Action" << "  "
                 << left << setw(W_TIME) << "Timestamp" << "\n";

            // Separator line
            int totalWidth = W_ID + W_ISBN + W_USER + W_ACTION + W_TIME + 8;
            for (int i = 0; i < totalWidth; ++i) cout << "-";
            cout << "\n";

            // Print each transaction
            Tx* t = txHead;
            while (t) {
                cout << left << setw(W_ID) << t->id << "  "
                << left << setw(W_ISBN) << t->isbn << "  "
                << left << setw(W_USER) << t->username << "  "
                << left << setw(W_ACTION) << t->action << "  "
                << left << setw(W_TIME) << t->timestamp << "\n";
                t = t->next;
            }
        }


        // -----------------------------
        // Sort helpers
        // -----------------------------
        void sortByTitleAndList() {
            sortMode = 0;
            populateIndex();
            sortIndex();
            cout << "Books sorted by title.\n";
            listBooks();
        }

        void sortByAuthorAndList() {
            sortMode = 1;
            populateIndex();
            sortIndex();
            cout << "Books sorted by author.\n";
            listBooks();
        }

        // Menu helper: interactive add user and add book
        void interactiveAddUser() {
            string id, name, contact;
            cout << "Enter User ID: "; getline(cin, id);
            cout << "Enter Name: "; getline(cin, name);
            cout << "Enter Contact: "; getline(cin, contact);
            addUser(id, name, contact);
        }

        void interactiveAddBook() {
            string t, a, i, copiesStr;
            int copies = 1;
            cout << "Enter Title: "; getline(cin, t);
            cout << "Enter Author: "; getline(cin, a);
            cout << "Enter ISBN: "; getline(cin, i);
            cout << "Enter number of copies: "; getline(cin, copiesStr);
            copiesStr = trim(copiesStr);
            if (copiesStr.empty()) copies = 1;
            else {
                copies = atoi(copiesStr.c_str());
                if (copies <= 0) copies = 1;
            }
            addBook(t, a, i, copies);
        }

        // -----------------------------
        // Persistence (CSV simple quoted fields)
        // -----------------------------
        // parse a CSV line with quoted fields into parts[] array, return count
        int parseQuotedCSV(const string& line, string parts[], int maxParts) {
            int count = 0;
            size_t pos = 0;
            while (pos < line.size() && count < maxParts) {
                if (line[pos] == '"') {
                    // quoted field
                    size_t end = pos + 1;
                    while (true) {
                        end = line.find('"', end);
                        if (end == string::npos) break;
                        // If next char is another quote, that's an escaped quote -> skip it.
                        if (end + 1 < line.size() && line[end+1] == '"') {
                            // remove double quote escape: we'll handle by copying between quotes later
                            end += 2;
                            continue;
                        }
                        break;
                    }
                    if (end == string::npos) {
                        // malformed - take rest
                        parts[count++] = line.substr(pos+1);
                        break;
                    } else {
                        parts[count++] = line.substr(pos+1, end - (pos+1));
                        pos = end + 1;
                        if (pos < line.size() && line[pos] == ',') ++pos;
                    }
                } else {
                    // unquoted field: read until comma
                    size_t comma = line.find(',', pos);
                    if (comma == string::npos) {
                        parts[count++] = line.substr(pos);
                        break;
                    } else {
                        parts[count++] = line.substr(pos, comma - pos);
                        pos = comma + 1;
                    }
                }
            }
            for (int i = 0; i < count; ++i) parts[i] = trim(parts[i]);
            return count;
        }

        void saveBooks(const string& fname = "books.csv") {
            ofstream out(fname.c_str());
            if (!out) return;
            Book* b = head;
            while (b) {
                // quote text fields to protect commas
                out << "\"" << b->title << "\","
                    << "\"" << b->author << "\","
                    << "\"" << b->isbn << "\","
                    << b->totalCopies << "," << b->availableCopies << "\n";
                b = b->next;
            }
            out.close();
        }

    
    
      // It skips the first line if it looks like a header containing "title" or "isbn".
    void loadBooks(const string& fname = "books.csv") {
        ifstream in(fname.c_str());
        if (!in) return;
        string line;
        bool first = true;
        while (getline(in, line)) {
            if (line.empty()) continue;
            if (first) {
                string low = toLower(line);
                // if the first line contains header tokens, skip it
                if (low.find("title") != string::npos || low.find("isbn") != string::npos ||
                    low.find("author") != string::npos) { first = false; continue; }
            }    
            first = false;
            string parts[6];
            int c = parseQuotedCSV(line, parts, 6); // reuse parseQuotedCSV helper
            if (c >= 5) {
                int total = atoi(parts[3].c_str());
                int avail = atoi(parts[4].c_str());
                if (total <= 0) total = 1;
                Book* nb = new Book(parts[0], parts[1], parts[2], total);
                if (avail >= 0 && avail <= total) nb->availableCopies = avail;
                else nb->availableCopies = total;
                nb->next = head; head = nb;
            }
        }
        in.close();
    }


        void saveUsers(const string& fname = "users.csv") {
            ofstream out(fname.c_str());
            if (!out) return;
            User* u = userHead;
            while (u) {
                out << "\"" << u->id << "\",\"" << u->name << "\",\"" << u->contact << "\"\n";
                u = u->next;
            }
            out.close();
        }

        void loadUsers(const string& fname = "users.csv") {
            ifstream in(fname.c_str());
            if (!in) return;
            string line;
            bool first = true;
            while (getline(in, line)) {
                if (line.empty()) continue;
                if (first) {
                    string low = toLower(line);
                    // if header-like, skip
                    if (low.find("id") != string::npos || low.find("name") != string::npos ||
                        low.find("contact") != string::npos) { first = false; continue; }
                }
                first = false;
                string parts[4];
                int c = parseQuotedCSV(line, parts, 4); // uses parseQuotedCSV helper already in class
                User* nu = new User(parts[0], parts[1], parts[2]);
                    if (!userHead) {
                    userHead = nu;  // first node
                } else {
                        User* temp = userHead;
                     while (temp->next) temp = temp->next;
                     temp->next = nu;  // append at the end
                }
            }
            in.close();
        }

        void saveTx(const string& fname = "transactions.csv") {
            ofstream out(fname.c_str());
            if (!out) return;
            Tx* t = txHead;
            while (t) {
                out << "\"" << t->id << "\",\"" << t->isbn << "\",\"" << t->username << "\",\"" << t->action << "\",\"" << t->timestamp << "\"\n";
                t = t->next;
            }
            out.close();
        }

        void loadTx(const string& fname = "transactions.csv") {
            ifstream in(fname.c_str());
            if (!in) return;
            string line;
            bool first = true;
            while (getline(in, line)) {
                if (line.empty()) continue;
                if (first) {
                string low = toLower(line);
                // if header-like, skip
                if (low.find("id") != string::npos || low.find("isbn") != string::npos ||
                    low.find("action") != string::npos) { first = false; continue; }
                }
                first = false;
                string parts[6];
                int c = parseQuotedCSV(line, parts, 6); // uses parseQuotedCSV helper already in your class
                if (c >= 5) {
                    Tx* nt = new Tx();
                    nt->id = parts[0]; nt->isbn = parts[1]; nt->username = parts[2];
                    nt->action = parts[3]; nt->timestamp = parts[4];
                    nt->next = txHead; txHead = nt;
                }
            }
            Tx* prev = NULL;
            Tx* cur = txHead;
            while (cur) {
                Tx* next = cur->next;
                cur->next = prev;
                prev = cur;
                cur = next;
            }
            txHead = prev;
            in.close();
        }


        // helper to save all
        void saveAll() {
            saveBooks();
            saveUsers();
            saveTx();
        }

        // helper to load all
        void loadAll() {
            loadBooks();
            loadUsers();
            loadTx();
        }
};

// -----------------------------
// MAIN
// -----------------------------
int main() {
    Library lib;

    // Load data from CSV files if present
    lib.loadAll();

    // If no data present, preload some sample books and users
    if (!lib.hasBooks()) {
        lib.addBook("Ender's Game", "Orson Scott Card", "ISBN-1000", 2);
        lib.addBook("Android Dreams", "Jane Doe", "ISBN-1001", 1);
        lib.addBook("C++ Primer", "Jane Doe", "ISBN-1002", 3);
    }
    if (!lib.hasUsers()) {
        lib.addUser("U001", "Ali Ahmed", "0300-1234567");
        lib.addUser("U002", "Sara Khan", "0301-7654321");
    }

    int choice;
    string line;

    while (true) {
        cout << "\n---- Library Menu ----\n";
        cout << "1. Display Books\n2. Display Users\n3. Borrow Book\n4. Return Book\n5. Search Book\n6. Search User\n7. Add User\n8. Add Book\n9. Sort Books by Title\n10. Sort Books by Author\n11. View Transactions\n0. Save & Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            // invalid input; clear and continue
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush remainder of line

        if (choice == 1) lib.listBooks();
        else if (choice == 2) lib.listUsers();
        else if (choice == 3) {
            string isbn, userId;
            cout << "Enter ISBN: "; getline(cin, isbn);
            cout << "Enter User ID: "; getline(cin, userId);
            lib.borrowBook(trim(isbn), trim(userId));
        }
        else if (choice == 4) {
            string isbn, userId;
            cout << "Enter ISBN: "; getline(cin, isbn);
            cout << "Enter User ID: "; getline(cin, userId);
            lib.returnBook(trim(isbn), trim(userId));
        }
        else if (choice == 5) {
            string key; cout << "Enter Title/Author/ISBN: "; getline(cin, key);
            lib.searchBook(key);
        }
        else if (choice == 6) {
            string key; cout << "Enter User ID or Name: "; getline(cin, key);
            lib.searchUser(key);
        }
        else if (choice == 7) {
            lib.interactiveAddUser();
        }
        else if (choice == 8) {
            lib.interactiveAddBook();
        }
        else if (choice == 9) {
            lib.sortByTitleAndList();
        }
        else if (choice == 10) {
            lib.sortByAuthorAndList();
        }
        else if (choice == 11) {
            lib.showTransactions();
        }
        else if (choice == 0) {
            cout << "Saving data... ";
            lib.saveAll();
            cout << "done. Exiting program. Goodbye.\n";
            break;
        }
        else cout << "Invalid choice.\n";
    }

    return 0;
}
