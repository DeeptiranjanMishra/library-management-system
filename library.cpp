#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;


class LibraryItem {
protected:
    int id;
    string title, author;
    bool available = true;
    static double FINE_PER_DAY;

public:
    LibraryItem(int i, string t, string a) {
        id = i;
        title = t;
        author = a;
        available = true;
    }

    virtual void borrow(string duration) {
        if (!available)
            throw runtime_error("Already borrowed!");

        if (duration.empty() || duration.back() != 'd')
            throw invalid_argument("Use format like '7d'.");

        available = false;
    }

    void returnItem() {
        available = true; 
    }

    bool isAvailable() {
        return available; 
    }

    double calculateFine(int overdueDays) {
        return overdueDays * FINE_PER_DAY;
    }

    int getId() {
        return id; 
    }

    string getTitle() {
        return title; 
    }

    string getAuthor() {
        return author; 
    }

    virtual ~LibraryItem() {}
};


double LibraryItem::FINE_PER_DAY = 10.0;

class Book : public LibraryItem {
    int pages;
public:
    Book(int i, string t, string a, int p) : LibraryItem(i, t, a) {
        pages = p;
    }

    int getPageCount() {
        return pages; 
    }
};

class Audiobook : public LibraryItem {
    int duration; //in minutes
public:
    Audiobook(int i, string t, string a, int d) : LibraryItem(i, t, a) {
        duration = d;
    }

    void play() {
        cout << "Playing audiobook: " << title << " (" << duration << " mins)" << endl;
    }
};

class EMagazine : public LibraryItem {
    int issueNo;
public:
    EMagazine(int i, string t, string a, int n) : LibraryItem(i, t, a) {
        issueNo = n;
    }

    void archiveIssue() {
        cout << "Archiving issue " << issueNo << " of " << title << endl;
    }
};

// Library 
class Library {
    unordered_map<int, LibraryItem*> items; //stores <id,item>
public:
    void add(LibraryItem* item) {
        items[item->getId()] = item; 
    }

    LibraryItem* find(int id) {
        return items.count(id) ? items[id] : nullptr;
    }
};

int main() {
    Library lib;

    Book b(1, "Effective C++", "Scott Meyers", 320);
    Audiobook a(2, "Clean Code", "Robert Martin", 720);
    EMagazine m(3, "AI Today", "Tech Journal", 42);

    lib.add(&b);
    lib.add(&a);
    lib.add(&m);

    try {
        b.borrow("7d");
        cout << b.getTitle() << " borrowed!\n";
    } catch (exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    a.play();
    m.archiveIssue();

    return 0;
}
