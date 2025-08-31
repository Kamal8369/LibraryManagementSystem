#include <iostream>
#include <string>
#include <unordered_map>
#include <queue>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

// Book class to store book information
class Book
{
public:
    string isbn;
    string title;
    string author;
    string genre;
    int quantity;
    int issued;
    int totalIssues;

    Book(string i, string t, string a, string g, int q)
        : isbn(i), title(t), author(a), genre(g), quantity(q), issued(0), totalIssues(0) {}

    bool isAvailable() const
    {
        return quantity > issued;
    }

    void issueBook()
    {
        if (isAvailable())
        {
            issued++;
            totalIssues++;
        }
    }

    void returnBook()
    {
        if (issued > 0)
        {
            issued--;
        }
    }
};

// Binary Search Tree Node for organizing books by title
struct BSTNode
{
    Book *book;
    BSTNode *left;
    BSTNode *right;

    BSTNode(Book *b) : book(b), left(nullptr), right(nullptr) {}
};

// Binary Search Tree class
class BookBST
{
private:
    BSTNode *root;

    BSTNode *insertRecursive(BSTNode *node, Book *book)
    {
        if (node == nullptr)
        {
            return new BSTNode(book);
        }

        if (book->title < node->book->title)
        {
            node->left = insertRecursive(node->left, book);
        }
        else if (book->title > node->book->title)
        {
            node->right = insertRecursive(node->right, book);
        }

        return node;
    }

    BSTNode *searchRecursive(BSTNode *node, const string &title)
    {
        if (node == nullptr || node->book->title == title)
        {
            return node;
        }

        if (title < node->book->title)
        {
            return searchRecursive(node->left, title);
        }
        return searchRecursive(node->right, title);
    }

    void inorderTraversal(BSTNode *node, vector<Book *> &books)
    {
        if (node != nullptr)
        {
            inorderTraversal(node->left, books);
            books.push_back(node->book);
            inorderTraversal(node->right, books);
        }
    }

public:
    BookBST() : root(nullptr) {}

    void insert(Book *book)
    {
        root = insertRecursive(root, book);
    }

    Book *search(const string &title)
    {
        BSTNode *node = searchRecursive(root, title);
        return node ? node->book : nullptr;
    }

    vector<Book *> getAllBooks()
    {
        vector<Book *> books;
        inorderTraversal(root, books);
        return books;
    }
};

// Max Heap for most issued books (Priority Queue)
class MostIssuedHeap
{
private:
    vector<Book *> heap;

    void heapifyUp(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;
            if (heap[parent]->totalIssues < heap[index]->totalIssues)
            {
                swap(heap[parent], heap[index]);
                index = parent;
            }
            else
            {
                break;
            }
        }
    }

    void heapifyDown(int index)
    {
        int size = heap.size();
        while (true)
        {
            int largest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < size && heap[left]->totalIssues > heap[largest]->totalIssues)
            {
                largest = left;
            }
            if (right < size && heap[right]->totalIssues > heap[largest]->totalIssues)
            {
                largest = right;
            }

            if (largest != index)
            {
                swap(heap[index], heap[largest]);
                index = largest;
            }
            else
            {
                break;
            }
        }
    }

public:
    void insert(Book *book)
    {
        heap.push_back(book);
        heapifyUp(heap.size() - 1);
    }

    Book *getTop()
    {
        if (heap.empty())
            return nullptr;
        return heap[0];
    }

    void removeTop()
    {
        if (heap.empty())
            return;

        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty())
        {
            heapifyDown(0);
        }
    }

    vector<Book *> getTopBooks(int count)
    {
        vector<Book *> result;
        vector<Book *> tempHeap = heap;

        for (int i = 0; i < count && !tempHeap.empty(); i++)
        {
            result.push_back(tempHeap[0]);
            tempHeap[0] = tempHeap.back();
            tempHeap.pop_back();

            if (!tempHeap.empty())
            {
                // Simple heapify down for temp heap
                int index = 0;
                while (true)
                {
                    int largest = index;
                    int left = 2 * index + 1;
                    int right = 2 * index + 2;

                    if (left < tempHeap.size() && tempHeap[left]->totalIssues > tempHeap[largest]->totalIssues)
                    {
                        largest = left;
                    }
                    if (right < tempHeap.size() && tempHeap[right]->totalIssues > tempHeap[largest]->totalIssues)
                    {
                        largest = right;
                    }

                    if (largest != index)
                    {
                        swap(tempHeap[index], tempHeap[largest]);
                        index = largest;
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }

        return result;
    }

    void rebuildHeap(const vector<Book *> &books)
    {
        heap.clear();
        for (Book *book : books)
        {
            insert(book);
        }
    }
};

// Library Management System class
class LibrarySystem
{
private:
    unordered_map<string, Book *> booksByISBN; // Hash Map for ISBN lookup
    BookBST bookTree;                          // Binary Search Tree for title search
    MostIssuedHeap mostIssuedHeap;             // Max Heap for most issued books

    // Initialize with exactly 25 books
    void initializeBooks()
    {
        vector<Book *> books = {
            new Book("978-0-7475-3269-9", "Harry Potter and the Philosopher's Stone", "J.K. Rowling", "Fantasy", 5),
            new Book("978-0-7475-3270-5", "Harry Potter and the Chamber of Secrets", "J.K. Rowling", "Fantasy", 4),
            new Book("978-0-7475-3271-2", "Harry Potter and the Prisoner of Azkaban", "J.K. Rowling", "Fantasy", 3),
            new Book("978-0-7475-3272-9", "Harry Potter and the Goblet of Fire", "J.K. Rowling", "Fantasy", 4),
            new Book("978-0-7475-3273-6", "Harry Potter and the Order of the Phoenix", "J.K. Rowling", "Fantasy", 3),
            new Book("978-0-7475-3274-3", "Harry Potter and the Half-Blood Prince", "J.K. Rowling", "Fantasy", 3),
            new Book("978-0-7475-3275-0", "Harry Potter and the Deathly Hallows", "J.K. Rowling", "Fantasy", 4),
            new Book("978-0-06-112008-4", "To Kill a Mockingbird", "Harper Lee", "Classic", 6),
            new Book("978-0-14-028333-4", "1984", "George Orwell", "Dystopian", 5),
            new Book("978-0-06-231500-7", "The Alchemist", "Paulo Coelho", "Fiction", 7),
            new Book("978-0-7432-7356-5", "The Great Gatsby", "F. Scott Fitzgerald", "Classic", 4),
            new Book("978-0-06-112241-5", "Animal Farm", "George Orwell", "Allegory", 5),
            new Book("978-0-14-243720-9", "Pride and Prejudice", "Jane Austen", "Romance", 6),
            new Book("978-0-06-085052-4", "Brave New World", "Aldous Huxley", "Dystopian", 4),
            new Book("978-0-06-207348-8", "The Catcher in the Rye", "J.D. Salinger", "Coming-of-age", 5),
            new Book("978-0-06-112008-4", "Lord of the Flies", "William Golding", "Allegory", 4),
            new Book("978-0-06-112008-4", "The Hobbit", "J.R.R. Tolkien", "Fantasy", 6),
            new Book("978-0-618-34625-6", "The Lord of the Rings", "J.R.R. Tolkien", "Fantasy", 5),
            new Book("978-0-06-112008-4", "The Chronicles of Narnia", "C.S. Lewis", "Fantasy", 4),
            new Book("978-0-06-112008-4", "The Da Vinci Code", "Dan Brown", "Thriller", 7),
            new Book("978-0-06-112008-4", "Gone Girl", "Gillian Flynn", "Thriller", 5),
            new Book("978-0-06-112008-4", "The Girl with the Dragon Tattoo", "Stieg Larsson", "Crime", 4),
            new Book("978-0-06-112008-4", "The Hunger Games", "Suzanne Collins", "Dystopian", 6),
            new Book("978-0-06-112008-4", "The Fault in Our Stars", "John Green", "Romance", 5),
            new Book("978-0-06-112008-4", "Divergent", "Veronica Roth", "Dystopian", 4)};

        // Add books to all data structures
        for (Book *book : books)
        {
            booksByISBN[book->isbn] = book;
            bookTree.insert(book);
            mostIssuedHeap.insert(book);
        }
    }

public:
    LibrarySystem()
    {
        initializeBooks();
    }

    // Add a new book
    void addBook(const string &isbn, const string &title, const string &author, const string &genre, int quantity)
    {
        if (booksByISBN.find(isbn) != booksByISBN.end())
        {
            cout << "Book with ISBN " << isbn << " already exists!" << endl;
            return;
        }

        Book *newBook = new Book(isbn, title, author, genre, quantity);
        booksByISBN[isbn] = newBook;
        bookTree.insert(newBook);
        mostIssuedHeap.insert(newBook);
        cout << "Book '" << title << "' added successfully!" << endl;
    }

    // Search book by ISBN (Hash Map)
    Book *searchByISBN(const string &isbn)
    {
        auto it = booksByISBN.find(isbn);
        return (it != booksByISBN.end()) ? it->second : nullptr;
    }

    // Search book by title (Binary Search Tree)
    Book *searchByTitle(const string &title)
    {
        return bookTree.search(title);
    }

    // Issue a book
    void issueBook(const string &isbn)
    {
        Book *book = searchByISBN(isbn);
        if (!book)
        {
            cout << "Book not found!" << endl;
            return;
        }

        if (book->isAvailable())
        {
            book->issueBook();
            cout << "Book '" << book->title << "' issued successfully!" << endl;
            // Rebuild heap to maintain order
            mostIssuedHeap.rebuildHeap(bookTree.getAllBooks());
        }
        else
        {
            cout << "Book '" << book->title << "' is not available!" << endl;
        }
    }

    // Return a book
    void returnBook(const string &isbn)
    {
        Book *book = searchByISBN(isbn);
        if (!book)
        {
            cout << "Book not found!" << endl;
            return;
        }

        book->returnBook();
        cout << "Book '" << book->title << "' returned successfully!" << endl;
    }

    // Delete a book
    void deleteBook(const string &isbn)
    {
        auto it = booksByISBN.find(isbn);
        if (it == booksByISBN.end())
        {
            cout << "Book not found!" << endl;
            return;
        }

        Book *book = it->second;
        string title = book->title;

        booksByISBN.erase(it);
        // Note: In a real system, you'd need to remove from BST and heap as well
        delete book;

        cout << "Book '" << title << "' deleted successfully!" << endl;
    }

    // Get most issued books using Max Heap
    void showMostIssuedBooks(int count = 5)
    {
        cout << "\n=== TOP " << count << " MOST ISSUED BOOKS ===" << endl;
        cout << setw(40) << left << "Title" << setw(20) << "Author" << setw(15) << "Total Issues" << endl;
        cout << string(75, '-') << endl;

        vector<Book *> topBooks = mostIssuedHeap.getTopBooks(count);
        for (Book *book : topBooks)
        {
            cout << setw(40) << left << book->title.substr(0, 39)
                 << setw(20) << book->author.substr(0, 19)
                 << setw(15) << book->totalIssues << endl;
        }
    }

    // Display all books
    void displayAllBooks()
    {
        cout << "\n=== ALL BOOKS IN LIBRARY ===" << endl;
        cout << setw(15) << left << "ISBN" << setw(40) << "Title" << setw(20) << "Author"
             << setw(15) << "Genre" << setw(10) << "Available" << setw(10) << "Issued" << endl;
        cout << string(110, '-') << endl;

        vector<Book *> books = bookTree.getAllBooks();
        for (Book *book : books)
        {
            cout << setw(15) << left << book->isbn
                 << setw(40) << book->title.substr(0, 39)
                 << setw(20) << book->author.substr(0, 19)
                 << setw(15) << book->genre.substr(0, 14)
                 << setw(10) << (book->quantity - book->issued)
                 << setw(10) << book->issued << endl;
        }
    }

    // Display book details
    void displayBookDetails(const string &isbn)
    {
        Book *book = searchByISBN(isbn);
        if (!book)
        {
            cout << "Book not found!" << endl;
            return;
        }

        cout << "\n=== BOOK DETAILS ===" << endl;
        cout << "ISBN: " << book->isbn << endl;
        cout << "Title: " << book->title << endl;
        cout << "Author: " << book->author << endl;
        cout << "Genre: " << book->genre << endl;
        cout << "Total Quantity: " << book->quantity << endl;
        cout << "Available: " << (book->quantity - book->issued) << endl;
        cout << "Currently Issued: " << book->issued << endl;
        cout << "Total Times Issued: " << book->totalIssues << endl;
    }

    // Get library statistics
    void showStatistics()
    {
        vector<Book *> books = bookTree.getAllBooks();
        int totalBooks = 0;
        int totalIssued = 0;
        int totalIssues = 0;

        for (Book *book : books)
        {
            totalBooks += book->quantity;
            totalIssued += book->issued;
            totalIssues += book->totalIssues;
        }

        cout << "\n=== LIBRARY STATISTICS ===" << endl;
        cout << "Total Books: " << totalBooks << endl;
        cout << "Currently Issued: " << totalIssued << endl;
        cout << "Available: " << (totalBooks - totalIssued) << endl;
        cout << "Total Issues: " << totalIssues << endl;
        cout << "Unique Book Titles: " << books.size() << endl;
    }
};

// Main function with interactive menu
int main()
{
    LibrarySystem library;
    int choice;
    string isbn, title, author, genre;
    int quantity;

    cout << "=== LIBRARY MANAGEMENT SYSTEM ===" << endl;
    cout << "Using DSA Concepts: Hash Maps, Binary Search Tree, and Max Heap" << endl;

    do
    {
        cout << "\n=== MENU ===" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Search Book by ISBN" << endl;
        cout << "3. Search Book by Title" << endl;
        cout << "4. Issue Book" << endl;
        cout << "5. Return Book" << endl;
        cout << "6. Delete Book" << endl;
        cout << "7. Display All Books" << endl;
        cout << "8. Show Most Issued Books" << endl;
        cout << "9. Show Library Statistics" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter ISBN: ";
            cin.ignore();
            getline(cin, isbn);
            cout << "Enter Title: ";
            getline(cin, title);
            cout << "Enter Author: ";
            getline(cin, author);
            cout << "Enter Genre: ";
            getline(cin, genre);
            cout << "Enter Quantity: ";
            cin >> quantity;
            library.addBook(isbn, title, author, genre, quantity);
            break;

        case 2:
            cout << "Enter ISBN: ";
            cin.ignore();
            getline(cin, isbn);
            library.displayBookDetails(isbn);
            break;

        case 3:
            cout << "Enter Title: ";
            cin.ignore();
            getline(cin, title);
            {
                Book *book = library.searchByTitle(title);
                if (book)
                {
                    library.displayBookDetails(book->isbn);
                }
                else
                {
                    cout << "Book not found!" << endl;
                }
            }
            break;

        case 4:
            cout << "Enter ISBN: ";
            cin.ignore();
            getline(cin, isbn);
            library.issueBook(isbn);
            break;

        case 5:
            cout << "Enter ISBN: ";
            cin.ignore();
            getline(cin, isbn);
            library.returnBook(isbn);
            break;

        case 6:
            cout << "Enter ISBN: ";
            cin.ignore();
            getline(cin, isbn);
            library.deleteBook(isbn);
            break;

        case 7:
            library.displayAllBooks();
            break;

        case 8:
            cout << "Enter number of top books to show: ";
            cin >> quantity;
            library.showMostIssuedBooks(quantity);
            break;

        case 9:
            library.showStatistics();
            break;

        case 0:
            cout << "Thank you for using the Library Management System!" << endl;
            break;

        default:
            cout << "Invalid choice! Please try again." << endl;
        }

    } while (choice != 0);

    return 0;
}
