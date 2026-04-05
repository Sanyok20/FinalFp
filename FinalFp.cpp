#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

class Item
{
protected:
    string name;
    string category;
    double price;
    int quantity;
public:
    Item() : name("no name"), category("no category"), price(0), quantity(0) {};
    Item(string n, string c, double p, int q) : name(n), category(c), price(p), quantity(q)
    {
        if (p < 0)
            throw "Price can't be negative";
        if (q < 0)
            throw "Quantity can't be negative";
    };
    virtual void Show()const
    {
        cout << "Info about item" << endl;
        cout << name << endl;
        cout << category << endl;
        cout << price << endl;
        cout << quantity << endl;
    }
    string getName() const
    {
        return name;
    }
    string getCategory()const
    {
        return category;
    }
    double getPrice()const
    {
        return price;
    }
    int getQuantity()const
    {
        return quantity;
    }
    virtual void WriteToFile(ofstream& file)const
    {
        file << name << " " << category << " " << price << " " << quantity;
    }
    virtual ~Item() {};
};

class Supermarket
{
public:
    vector<Item*> v;

    void AddItem(Item* element)
    {
        bool exists = false;
        for (auto item : v)
        {
            if (item->getName() == element->getName())
            {
                exists = true;
                break;
            }
        }

        if (!exists)
        {
            v.push_back(element);
        }
        else
        {
            cout << "This element has already pasted" << endl;
        }
    }
    void SaveToFile()
    {
        ofstream file("Supermarket.txt");

        for (auto item : v)
        {
            item->WriteToFile(file);
            file << endl;
        }

        file.close();
    }
    void LoadFromFile()
    {
        ifstream file("Supermarket.txt");
        string name;
        while (getline(file, name))
        {
            cout << name << endl;
        }

        file.close();
    }
    void ShowItems()const
    {
        for (auto item : v)
        {
            item->Show();
            cout << "---------------------------" << endl;
        }
    }
    void SearchItem(string element)const
    {
        bool found = false;

        for (auto item : v)
        {
            if (item->getName() == element)
            {
                item->Show();
                found = true;
                break;
            }
        }

        if (!found)
        {
            cout << "There was no element in array" << endl;
        }
    }
    void DeleteItem(string element)
    {
        for (auto item = v.begin(); item != v.end(); ++item)
        {
            if ((*item)->getName() == element)
            {
                delete* item;
                v.erase(item);
                break;
            }
        }
    }
    void Selling(string element)const
    {
        for (auto item : v)
        {
            if (item->getName() == element)
            {
                cout << "Receipt" << endl;
                item->Show();
                break;
            }
        }
    }
    void DeleteAllItems()
    {
        if (v.size() > 0)
        {
            for (auto item : v)
            {
                delete item;
            }
            v.clear();
        }

        else
            cout << "Vector is empty" << endl;
    }
    ~Supermarket()
    {
        for (auto item : v)
        {
            delete item;
        }
    }
};

class FoodProduct : public Item
{
public:
    struct ExpirationDate
    {
        int day;
        int month;
        int year;
    } expDate;
    FoodProduct(string n, string c, double p, int q, int d, int m, int y) : Item(n, c, p, q)
    {
        expDate.day = d;
        expDate.month = m;
        expDate.year = y;
    };
    void Show() const override
    {
        cout << "Info about food product" << endl;
        cout << name << endl;
        cout << category << endl;
        cout << price << endl;
        cout << quantity << endl;
    }
    void WriteToFile(ofstream& file)const override
    {
        file << "FoodProduct - " << name << " " << category << " " << price << " " << quantity << " " << expDate.day << ":" << expDate.month << ":" << expDate.year;
    }
};

class IndustrialGoods : public Item
{
public:
    IndustrialGoods(string n, string c, double p, int q) : Item(n, c, p, q) {};
    void Show() const override
    {
        cout << "Info about industrial goods" << endl;
        cout << name << endl;
        cout << category << endl;
        cout << price << endl;
        cout << quantity << endl;
    }
    void WriteToFile(ofstream& file)const override
    {
        file << "IndustrialGoods - " << name << " " << category << " " << price << " " << quantity;
    }
};

int main()
{
    Supermarket s;

    try
    {
        Item* a = new FoodProduct("Milk", "Food", 45, 10, 1, 5, 2026);
        Item* b = new IndustrialGoods("Soap", "Hygiene", 33, 5);
        Item* c = new IndustrialGoods("Shampoo", "Hygiene", 200, 3);

        s.AddItem(a);
        s.AddItem(b);
        s.AddItem(c);

        s.ShowItems();

        s.SearchItem("Milk");

        cout << "---------------------------" << endl;

        s.SearchItem("Shampoo");

        cout << "---------------------------" << endl;

        s.Selling("Soap");

        cout << "---------------------------" << endl;

        s.SaveToFile();

        s.DeleteItem("Milk");

        s.ShowItems();
    }
    catch (const char* error)
    {
        cout << error << endl;
    }
    s.DeleteAllItems();
}
