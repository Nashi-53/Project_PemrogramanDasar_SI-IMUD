#include <iostream>  // Input/Output
#include <fstream>   // File handling
#include <vector>    // Dynamic array
#include <string>    // String manipulation
#include <sstream>   // String stream
#include <iomanip>   // Output formatting
#include <limits>    // Input buffer clearing
#include <algorithm> // Sorting algorithms
#include <cstdlib>   // System calls

using namespace std;

// Enum untuk kondisi fisik barang
enum Condition
{
    BAIK = 1,
    RUSAK_RINGAN = 2,
    RUSAK_BERAT = 3
};

// Membersihkan layar terminal
void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Menunggu user menekan Enter
void waitForEnter()
{
    cout << "\n>> Tekan [ENTER] untuk kembali ke menu utama...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// Menghapus karakter pipa '|' dari input
string sanitize(string input)
{
    string output = "";
    for (char c : input)
    {
        if (c == '|')
            output += "-";
        else
            output += c;
    }
    return output;
}

// Meminta input tanggal dengan format valid 10 karakter
string inputDate(string label)
{
    string date;
    while (true)
    {
        cout << label;
        getline(cin, date);
        if (date.length() == 10)
            return sanitize(date);
        cout << ">> [ERR] Format tanggal salah! Gunakan DD/MM/YYYY.\n";
    }
}

// Mengubah enum kondisi menjadi string
string conditionToString(Condition c)
{
    switch (c)
    {
    case BAIK:
        return "Baik";
    case RUSAK_RINGAN:
        return "Rusak Ringan";
    case RUSAK_BERAT:
        return "Rusak Berat";
    default:
        return "Unknown";
    }
}

// Menu pilihan kondisi barang
Condition selectCondition()
{
    int choice;
    while (true)
    {
        cout << "Pilih Kondisi:\n[1] Baik\n[2] Rusak Ringan\n[3] Rusak Berat\nPilih (1-3): ";
        if (cin >> choice)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (choice == 1)
                return BAIK;
            if (choice == 2)
                return RUSAK_RINGAN;
            if (choice == 3)
                return RUSAK_BERAT;
        }
        else
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << ">> Pilihan tidak valid!\n";
    }
}

// Struktur data peminjam
struct BorrowerData
{
    string name, contact, dateBorrowed, dateReturned, purpose, usageLocation;
    int qty;

    string toString()
    {
        return name + "|" + contact + "|" + to_string(qty) + "|" + dateBorrowed + "|" + dateReturned + "|" + purpose + "|" + usageLocation;
    }
};

// Class untuk objek barang
class Item
{
private:
    int id, qtyAvailable;
    string name, category, location;
    Condition condition;
    vector<BorrowerData> activeBorrowings;

public:
    Item(int _id, string _name, string _cat, string _loc, Condition _cond, int _qty)
        : id(_id), name(_name), category(_cat), location(_loc), condition(_cond), qtyAvailable(_qty) {}

    Item() : id(0), qtyAvailable(0), condition(BAIK) {}

    // Getter methods
    int getId() const { return id; }
    string getName() const { return name; }
    string getCategory() const { return category; }
    string getLocation() const { return location; }
    Condition getCondition() const { return condition; }
    int getAvailable() const { return qtyAvailable; }
    vector<BorrowerData> &getBorrowers() { return activeBorrowings; }

    // Update data barang non-stok
    void updateDetails(string _n, string _c, string _l)
    {
        if (!_n.empty())
            name = _n;
        if (!_c.empty())
            category = _c;
        if (!_l.empty())
            location = _l;
    }

    void updateCondition(Condition _cond) { condition = _cond; }
    void addStock(int amount) { qtyAvailable += amount; }

    // Mengurangi stok (return true jika berhasil)
    bool reduceStock(int amount)
    {
        if (qtyAvailable >= amount)
        {
            qtyAvailable -= amount;
            return true;
        }
        return false;
    }

    // Menambah data peminjaman
    void addBorrowing(string _n, string _c, int _q, string _dp, string _dr, string _p, string _ul)
    {
        if (qtyAvailable >= _q)
        {
            qtyAvailable -= _q;
            // Urutan inisialisasi disesuaikan dengan deklarasi struct BorrowerData
            activeBorrowings.push_back({_n, _c, _dp, _dr, _p, _ul, _q});
        }
    }

    // Menghapus/mengurangi data peminjaman
    void removeBorrowing(int index, int qtyReturned)
    {
        if (index >= 0 && index < activeBorrowings.size())
        {
            activeBorrowings[index].qty -= qtyReturned;
            if (activeBorrowings[index].qty <= 0)
                activeBorrowings.erase(activeBorrowings.begin() + index);
        }
    }

    // Serialisasi data ke string file
    string toFileString()
    {
        stringstream ss;
        ss << id << "|" << name << "|" << category << "|" << location << "|" << static_cast<int>(condition) << "|"
           << qtyAvailable << "|" << activeBorrowings.size();
        for (auto &b : activeBorrowings)
            ss << "|" << b.toString();
        return ss.str();
    }

    // Deserialisasi string file ke objek
    static Item fromFileString(string line)
    {
        Item item;
        stringstream ss(line);
        string segment;
        vector<string> data;
        while (getline(ss, segment, '|'))
            data.push_back(segment);

        if (data.size() >= 7)
        {
            try
            {
                item.id = stoi(data[0]);
            }
            catch (...)
            {
                item.id = 0;
            }
            item.name = data[1];
            item.category = data[2];
            item.location = data[3];
            try
            {
                int c = stoi(data[4]);
                item.condition = (c >= 1 && c <= 3) ? static_cast<Condition>(c) : BAIK;
            }
            catch (...)
            {
                item.condition = BAIK;
            }
            try
            {
                item.qtyAvailable = stoi(data[5]);
            }
            catch (...)
            {
                item.qtyAvailable = 0;
            }

            int bCount = 0;
            try
            {
                bCount = stoi(data[6]);
            }
            catch (...)
            {
            }

            int curr = 7;
            for (int i = 0; i < bCount; i++)
            {
                if (curr + 6 < data.size())
                {
                    BorrowerData bd;
                    bd.name = data[curr];
                    bd.contact = data[curr + 1];
                    try
                    {
                        bd.qty = stoi(data[curr + 2]);
                    }
                    catch (...)
                    {
                        bd.qty = 0;
                    }
                    bd.dateBorrowed = data[curr + 3];
                    bd.dateReturned = data[curr + 4];
                    bd.purpose = data[curr + 5];
                    bd.usageLocation = data[curr + 6];
                    item.activeBorrowings.push_back(bd);
                    curr += 7;
                }
            }
        }
        return item;
    }

    // Memotong string agar tabel rapi
    string truncate(string str, size_t w)
    {
        if (str.length() > w)
            return str.substr(0, w - 3) + "...";
        return str;
    }

    // Menampilkan baris data di tabel
    void printTableRows()
    {
        if (qtyAvailable > 0)
        {
            cout << left << setw(6) << id << setw(25) << truncate(name, 24)
                 << setw(10) << (to_string(qtyAvailable) + " Unit") << setw(15) << conditionToString(condition)
                 << setw(15) << "Tersedia" << setw(20) << truncate(location, 19) << setw(20) << "-" << endl;
        }
        for (const auto &b : activeBorrowings)
        {
            cout << left << setw(6) << id << setw(25) << truncate(name, 24)
                 << setw(10) << (to_string(b.qty) + " Unit") << setw(15) << conditionToString(condition)
                 << setw(15) << "KELUAR" << setw(20) << truncate("Dipakai: " + b.usageLocation, 19)
                 << setw(20) << truncate(b.name, 19) << endl;
        }
    }
};

// Class pengelola inventaris utama
class InventoryManager
{
private:
    vector<Item> items;
    const string FILENAME = "data_si_imud_enum.txt";

public:
    InventoryManager() { loadData(); }

    // Memuat data dari file
    void loadData()
    {
        items.clear();
        ifstream file(FILENAME);
        string line;
        while (getline(file, line))
        {
            if (!line.empty())
            {
                Item temp = Item::fromFileString(line);
                if (temp.getId() != 0)
                    items.push_back(temp);
            }
        }
        file.close();
    }

    // Menyimpan data ke file
    void saveData()
    {
        ofstream file(FILENAME);
        for (auto &item : items)
            file << item.toFileString() << endl;
        file.close();
    }

    // Menambah barang baru
    void addItem()
    {
        string n, c, l;
        int q;
        cout << "\n:: TAMBAH DATA BARANG ::\n";
        cout << "Nama Barang  : ";
        cin.ignore();
        getline(cin, n);
        cout << "Kategori     : ";
        getline(cin, c);
        cout << "Lokasi Simpan: ";
        getline(cin, l);
        Condition cond = selectCondition();
        cout << "Jumlah Barang: ";
        while (!(cin >> q))
        {
            cout << "Input angka! Ulangi: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        int maxId = 100;
        for (auto &i : items)
            if (i.getId() > maxId)
                maxId = i.getId();
        items.push_back(Item(maxId + 1, sanitize(n), sanitize(c), sanitize(l), cond, q));
        saveData();
        cout << ">> [OK] Barang tersimpan ID: " << maxId + 1 << endl;
    }

    // Mengedit data barang
    void editItem()
    {
        displayItems();
        int id;
        cout << "\nMasukan ID DIEDIT: ";
        if (!(cin >> id))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        bool found = false;
        for (auto &item : items)
            if (item.getId() == id)
                found = true;
        if (!found)
        {
            cout << ">> [ERR] ID tidak ditemukan.\n";
            return;
        }

        cout << "\n:: EDIT DATA (Tekan ENTER untuk skip) ::\n";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string n, c, l, oldName, oldCat;
        for (auto &item : items)
            if (item.getId() == id)
            {
                oldName = item.getName();
                oldCat = item.getCategory();
                break;
            }

        cout << "Nama Baru (" << oldName << ") : ";
        getline(cin, n);
        cout << "Kategori Baru (" << oldCat << ") : ";
        getline(cin, c);
        cout << "Lokasi Baru : ";
        getline(cin, l);

        char ubahC;
        cout << "Ubah Kondisi Fisik ID ini? (y/n): ";
        cin >> ubahC;
        bool doUpd = (ubahC == 'y' || ubahC == 'Y');
        Condition newC = doUpd ? selectCondition() : BAIK;

        // Opsi update stok
        int deltaStok = 0;
        cout << "Ubah Stok Tersedia? (+/- angka, 0 skip): ";
        while (!(cin >> deltaStok))
        {
            cout << "Input angka! ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        for (auto &item : items)
        {
            if (item.getId() == id)
            {
                item.updateDetails(sanitize(n), sanitize(c), sanitize(l));
                if (doUpd)
                    item.updateCondition(newC);

                if (deltaStok > 0)
                    item.addStock(deltaStok);
                else if (deltaStok < 0)
                {
                    if (!item.reduceStock(abs(deltaStok)))
                        cout << ">> [ERR] Gagal kurangi stok di " << item.getLocation() << ".\n";
                }
            }
        }
        saveData();
        cout << ">> [OK] Data diperbarui.\n";
    }

    // Menampilkan tabel inventaris
    void displayItems()
    {
        sort(items.begin(), items.end(), [](const Item &a, const Item &b)
             { return a.getId() < b.getId(); });
        cout << "\n :: DAFTAR INVENTARIS ::" << endl;
        cout << string(130, '-') << endl;
        cout << left << setw(6) << "ID" << setw(25) << "Nama Barang" << setw(10) << "Jumlah" << setw(15) << "Kondisi"
             << setw(15) << "Status" << setw(20) << "Lokasi" << setw(20) << "Ket/Peminjam" << endl;
        cout << string(130, '-') << endl;
        bool found = false;
        for (auto &item : items)
        {
            item.printTableRows();
            found = true;
        }
        if (!found)
            cout << "   [DATA KOSONG]" << endl;
        cout << string(130, '-') << endl;
    }

    // Mencatat peminjaman
    void recordBorrowing()
    {
        cout << "\n[STOK TERSEDIA]\n";
        int idx = 1;
        vector<int> availIdx;
        for (size_t i = 0; i < items.size(); i++)
        {
            if (items[i].getAvailable() > 0)
            {
                cout << "[" << idx++ << "] " << items[i].getName() << " (ID: " << items[i].getId() << ") Stok: " << items[i].getAvailable()
                     << " | Lokasi: " << items[i].getLocation() << endl;
                availIdx.push_back(i);
            }
        }
        if (availIdx.empty())
        {
            cout << ">> Stok habis.\n";
            return;
        }

        int ch;
        cout << "\nPilih Nomor: ";
        if (!(cin >> ch) || ch < 1 || ch > (int)availIdx.size())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        Item &sel = items[availIdx[ch - 1]];
        int q;
        cout << "Jumlah Pinjam (Maks " << sel.getAvailable() << "): ";
        while (!(cin >> q) || q <= 0 || q > sel.getAvailable())
        {
            cout << "Invalid! Ulangi: ";
            cin.clear();
            cin.ignore();
        }

        string bn, bc, dp, dr, bp, bl;
        cout << "\n:: DATA PEMINJAM ::\n";
        cin.ignore();
        cout << "Nama: ";
        getline(cin, bn);
        cout << "Kontak: ";
        getline(cin, bc);
        cout << "Lokasi Pakai: ";
        getline(cin, bl);
        dp = inputDate("Tgl Pinjam: ");
        dr = inputDate("Tgl Kembali: ");
        cout << "Keperluan: ";
        getline(cin, bp);

        sel.addBorrowing(sanitize(bn), sanitize(bc), q, dp, dr, sanitize(bp), sanitize(bl));
        saveData();
        cout << ">> [OK] Peminjaman tercatat.\n";
    }

    // Mencatat pengembalian
    void recordReturn()
    {
        cout << "\n:: BARANG DIPINJAM ::\n";
        struct Ref
        {
            int iIdx;
            int lIdx;
        };
        vector<Ref> loans;
        int ln = 1;
        for (size_t i = 0; i < items.size(); i++)
        {
            auto &b = items[i].getBorrowers();
            for (size_t j = 0; j < b.size(); j++)
            {
                cout << "[" << ln++ << "] " << items[i].getName() << " | Peminjam: " << b[j].name << " | Qty: " << b[j].qty << endl;
                loans.push_back({(int)i, (int)j});
            }
        }
        if (loans.empty())
        {
            cout << "Tidak ada pinjaman.\n";
            return;
        }

        int ch;
        cout << "\nPilih Nomor Transaksi: ";
        if (!(cin >> ch) || ch < 1 || ch > (int)loans.size())
        {
            cin.clear();
            cin.ignore();
            return;
        }

        Ref r = loans[ch - 1];
        int originIdx = r.iIdx;
        int loanIdx = r.lIdx;

        int originId = items[originIdx].getId();
        string originName = items[originIdx].getName();
        string originCat = items[originIdx].getCategory();
        int maxQ = items[originIdx].getBorrowers()[loanIdx].qty;

        int qtyBalik;
        cout << "\nTotal Barang Dipinjam: " << maxQ << " unit\n";
        cout << "Masukkan jumlah total yang dikembalikan: ";
        while (!(cin >> qtyBalik) || qtyBalik <= 0 || qtyBalik > maxQ)
        {
            cout << "Jumlah tidak valid (Maks " << maxQ << ")! Ulangi: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        // Input Breakdown Kondisi
        int qBaik = 0, qRingan = 0, qBerat = 0;
        cout << "\n--- Rincian Kondisi Barang (" << qtyBalik << " unit) ---\n";
        while (true)
        {
            cout << "Jumlah kondisi BAIK         : ";
            if (!(cin >> qBaik))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                qBaik = 0;
            }

            cout << "Jumlah kondisi RUSAK RINGAN : ";
            if (!(cin >> qRingan))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                qRingan = 0;
            }

            cout << "Jumlah kondisi RUSAK BERAT  : ";
            if (!(cin >> qBerat))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                qBerat = 0;
            }

            if (qBaik + qRingan + qBerat == qtyBalik)
                break;
            cout << "Total tidak pas! Ulangi.\n";
        }

        string loc;
        cin.ignore();
        cout << "Lokasi Kembali: ";
        getline(cin, loc);
        loc = sanitize(loc);
        struct Batch
        {
            Condition c;
            int q;
        };
        vector<Batch> batches;
        if (qBaik > 0)
            batches.push_back(Batch{BAIK, qBaik});
        if (qRingan > 0)
            batches.push_back(Batch{RUSAK_RINGAN, qRingan});
        if (qBerat > 0)
            batches.push_back(Batch{RUSAK_BERAT, qBerat});

        for (auto &b : batches)
        {
            bool merged = false;
            for (size_t i = 0; i < items.size(); i++)
            {
                if (items[i].getId() == originId && items[i].getLocation() == loc && items[i].getCondition() == b.c)
                {
                    items[i].addStock(b.q);
                    merged = true;
                    break;
                }
            }
            if (!merged)
                items.push_back(Item(originId, originName, originCat, loc, b.c, b.q));
        }

        items[originIdx].removeBorrowing(loanIdx, qtyBalik);
        saveData();
        cout << ">> [OK] Pengembalian tercatat.\n";
    }

    // Menampilkan barang dipinjam
    void displayBorrowedOnly()
    {
        cout << "\n :: DAFTAR DIPINJAM & TENGGAT ::" << endl;
        cout << string(150, '-') << endl;
        cout << left << setw(20) << "Nama" << setw(15) << "Peminjam" << setw(12) << "Kontak"
             << setw(5) << "Jml" << setw(15) << "Lokasi Pakai" << setw(20) << "Keperluan"
             << setw(12) << "Tgl Pinjam" << setw(12) << "Tenggat" << endl;
        cout << string(150, '-') << endl;
        bool found = false;
        for (auto &item : items)
        {
            for (const auto &b : item.getBorrowers())
            {
                cout << left << setw(20) << item.truncate(item.getName(), 19) << setw(15) << item.truncate(b.name, 14)
                     << setw(12) << item.truncate(b.contact, 11) << setw(5) << b.qty
                     << setw(15) << item.truncate(b.usageLocation, 14) << setw(20) << item.truncate(b.purpose, 19)
                     << setw(12) << b.dateBorrowed << setw(12) << b.dateReturned << endl;
                found = true;
            }
        }
        if (!found)
            cout << "   [TIDAK ADA PEMINJAMAN]" << endl;
        cout << string(150, '-') << endl;
    }

    // Menghapus barang
    void deleteItem()
    {
        displayItems();
        int id;
        cout << "\nMasukan ID DIHAPUS: ";
        if (!(cin >> id))
        {
            cin.clear();
            cin.ignore();
            return;
        }

        vector<int> idxs;
        for (size_t i = 0; i < items.size(); i++)
            if (items[i].getId() == id)
                idxs.push_back(i);
        if (idxs.empty())
        {
            cout << ">> [ERR] ID tidak ada.\n";
            return;
        }

        cout << "\n:: PILIH ENTRI ::\n";
        for (size_t k = 0; k < idxs.size(); k++)
            cout << "[" << k + 1 << "] Lokasi: " << items[idxs[k]].getLocation() << " | Kond: " << conditionToString(items[idxs[k]].getCondition()) << endl;

        int sub;
        cout << "Pilih No: ";
        if (!(cin >> sub) || sub < 1 || sub > (int)idxs.size())
            return;
        Item &target = items[idxs[sub - 1]];

        cout << "\n[1] Hapus Permanen\n[2] Kurangi Stok\nPilih: ";
        int opt;
        cin >> opt;
        if (opt == 1)
        {
            items.erase(items.begin() + idxs[sub - 1]);
            cout << ">> Dihapus.\n";
        }
        else if (opt == 2)
        {
            int q;
            cout << "Jml dibuang: ";
            cin >> q;
            if (target.reduceStock(q))
                cout << ">> Stok dikurangi.\n";
            else
                cout << ">> Stok kurang.\n";
        }
        saveData();
    }
};

// Main program
int main()
{
    string pwd;
    clearScreen();
    cout << "=== SI-IMUD SECURITY ===\n";
    while (true)
    {
        cout << "Password: ";
        cin >> pwd;
        if (pwd == "admin-imud")
            break;
        cout << ">> Salah!\n";
    }

    InventoryManager app;
    int choice;
    do
    {
        clearScreen();
        cout << "===============================================\n";
        cout << "====[  SISTEM INFORMASI-INVENTARIS MUDAH  ]====\n";
        cout << "===============================================\n";
        cout << "[1] Lihat Semua Inventaris\n[2] Tambah Barang Baru\n[3] Edit Data Barang\n";
        cout << "[4] Catat Peminjaman\n[5] Catat Pengembalian\n[6] Cek Tenggat Waktu\n";
        cout << "[7] Hapus Barang\n[0] Keluar\n-----------------------------------------------\nPilih: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            app.displayItems();
            waitForEnter();
            break;
        case 2:
            app.addItem();
            waitForEnter();
            break;
        case 3:
            app.editItem();
            waitForEnter();
            break;
        case 4:
            app.recordBorrowing();
            waitForEnter();
            break;
        case 5:
            app.recordReturn();
            waitForEnter();
            break;
        case 6:
            app.displayBorrowedOnly();
            waitForEnter();
            break;
        case 7:
            app.deleteItem();
            waitForEnter();
            break;
        case 0:
            cout << ">> Bye!\n";
            break;
        default:
            waitForEnter();
        }
    } while (choice != 0);
    return 0;
}
