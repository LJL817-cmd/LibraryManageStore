#include "Library.h"
#include "Utils.h"
#include <iostream>
using namespace std;

Library::Library() {}

void Library::addBook(const Book& b)
{
    m_bookList.push_back(b);
}

bool Library::delBook(string bookId)
{
    for (auto it = m_bookList.begin(); it != m_bookList.end(); ++it)
    {
        if (it->getId() == bookId)
        {
            m_bookList.erase(it);
            return true;
        }
    }
    return false;
}

Book* Library::findBook(string bookId)
{
    for (auto& b : m_bookList)
    {
        if (b.getId() == bookId)
        {
            return &b;
        }
    }
    return nullptr;
}

vector<Book>& Library::getAllBooks()
{
    return m_bookList;
}

bool Library::modifyBook(string bookId, string newTitle, string newAuthor, int newStock)
{
    Book* p = findBook(bookId);
    if (p == nullptr)
    {
        return false;
    }
    p->setName(newTitle);
    p->setAuthor(newAuthor);
    p->setStock(newStock);
    return true;
}

void Library::addReader(const Reader& r)
{
    m_readerList.push_back(r);
}

Reader* Library::findReader(string account)
{
    for (auto& r : m_readerList)
    {
        if (r.getAccount() == account)
        {
            return &r;
        }
    }
    return nullptr;
}

vector<Reader>& Library::getAllReaders()
{
    return m_readerList;
}

void Library::setAdmin(const Admin& a)
{
    m_admin = a;
}

Admin* Library::getAdmin()
{
    return &m_admin;
}

void Library::addBorrowRecord(const BorrowRecord& rec)
{
    m_recordList.push_back(rec);
}

vector<BorrowRecord>& Library::getAllRecords()
{
    return m_recordList;
}

//借书
bool Library::borrowBook(string readerAcc, string bookId)
{
    Book* pBook = findBook(bookId);
    Reader* pReader = findReader(readerAcc);
    if (pBook == nullptr || pReader == nullptr)
        return false;
    if (pBook->getStock() <= 0)
        return false;

    //检查：这本书是否已经借了还没还
    auto& records = getAllRecords();
    for (auto& rec : records)
    {
        if (rec.getReaderAccount() == readerAcc
            && rec.getBookId() == bookId
            && rec.getReturnDate() == "") //returnDate为空=未归还
        {
            return false;
        }
    }
    //库存-1
    pBook->setStock(pBook->getStock() - 1);
    //新建借阅记录，归还日期初始为空字符串
    BorrowRecord newRec(readerAcc, bookId, Utils::getCurrentDate(), "");
    addBorrowRecord(newRec);
    return true;
}

//还书
bool Library::returnBook(string readerAcc, string bookId)
{
    Book* pBook = findBook(bookId);
    if (pBook == nullptr)
        return false;

    auto& records = getAllRecords();
    for (auto& rec : records)
    {
        if (rec.getReaderAccount() == readerAcc
            && rec.getBookId() == bookId
            && rec.getReturnDate() == "")
        {
            //找到这条未归还记录，设置归还日期
            rec.setReturnDate(Utils::getCurrentDate());
            pBook->setStock(pBook->getStock() + 1);
            return true;
        }
    }
    return false;
}

//查看借阅记录
void Library::showReaderRecords(string readerAcc)
{
    auto& records = getAllRecords();
    bool haveRecord = false;
    cout << "\n==== Your Borrow Records ====\n";
    for (auto& rec : records)
    {
        if (rec.getReaderAccount() == readerAcc)
        {
            haveRecord = true;
            Book* b = findBook(rec.getBookId());
            string status;
            if (rec.getReturnDate() == "")
            {
                status = "Borrowed";
            }
            else
            {
                status = "Returned";
            }
            cout << "BookID: " << rec.getBookId()
                << " | Name: " << b->getName()
                << " | BorrowDate: " << rec.getBorrowDate()
                << " | ReturnDate: " << rec.getReturnDate()
                << " | Status: " << status << endl;
        }
    }
    if (!haveRecord)
    {
        cout << "No borrow records.\n";
    }
}

void Library::queryAllReader()
{
    cout << "===== ALL Readers =====" << endl;
    if (m_readerList.empty())
    {
        cout << "No reader data available!" << endl;
        return;
    }
    for (auto& r : m_readerList)
    {
        cout << "Account: " << r.getAccount()
            << " Name: " << r.getName()
            << " Max Borrow: " << r.getMaxBorrow() << endl;
    }
}

// 保存数据
void Library::saveData()
{
    // 保存图书 book.txt
    ofstream fbook("book.txt");
    if (fbook.is_open())
    {
        for (auto& b : m_bookList)
        {
            fbook << b.getId() << " "
                << b.getName() << " "
                << b.getAuthor() << " "
                << b.getStock() << endl;
        }
        fbook.close();
    }

    // 保存读者 reader.txt
    ofstream freader("reader.txt");
    if (freader.is_open())
    {
        for (auto& r : m_readerList)
        {
            freader << r.getAccount() << " "
                << r.getPassword() << " "
                << r.getName() << " "
                << r.getMaxBorrow() << endl;
            freader.close();
        }
    }

    // 保存借阅记录 record.txt
    ofstream frecord("record.txt");
    if (frecord.is_open())
    {
        for (auto& rec : m_recordList)
        {
            frecord << rec.getReaderAccount() << " "
                << rec.getBookId() << " "
                << rec.getBorrowDate() << " "
                << rec.getReturnDate() << endl;
        }
        frecord.close();
    }
}

// 加载数据
void Library::loadData()
{
    // 先清空原有内存数据
    m_bookList.clear();
    m_readerList.clear();
    m_recordList.clear();

    // 读取图书
    ifstream fbook("book.txt");
    string id, name, author;
    int stock;
    if (fbook.is_open())
    {
        while (fbook >> id >> name >> author >> stock)
        {
            Book b(id, name, author, stock);
            m_bookList.push_back(b);
        }
        fbook.close();
    }

    // 读取读者
    ifstream freader("reader.txt");
    string acc, pwd, rname;
    int maxBor;
    if (freader.is_open())
    {
        while (freader >> acc >> pwd >> rname >> maxBor)
        {
            Reader r(acc, pwd, rname, maxBor);
            m_readerList.push_back(r);
        }
        freader.close();
    }

    // 读取借阅记录
    ifstream frecord("record.txt");
    string racc, bid, bdate, rdate;
    if (frecord.is_open())
    {
        while (frecord >> racc >> bid >> bdate >> rdate)
        {
            BorrowRecord rec(racc, bid, bdate, rdate);
            m_recordList.push_back(rec);
        }
        frecord.close();
    }
}
