#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <Windows.h>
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
        DeleteAllItems();
        ifstream file("Supermarket.txt");

        string type, dash, name, category;
        double price;
        int quantity;

        while (file >> type >> dash >> name >> category >> price >> quantity)
        {
            if (type == "FoodProduct")
            {
                int d, m, y;
                char c1, c2;
                file >> d >> c1 >> m >> c2 >> y;

                v.push_back(new FoodProduct(name, category, price, quantity, d, m, y));
            }
            else if (type == "IndustrialGoods")
            {
                v.push_back(new IndustrialGoods(name, category, price, quantity));
            }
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

    void ShowFood() const
    {
        for (auto item : v)
        {
            if (item->getCategory() == "Food")
            {
                item->Show();
                cout << "-------------------" << endl;
            }
        }
    }

    void ShowIndustrial() const
    {
        for (auto item : v)
        {
            if (item->getCategory() != "Food")
            {
                item->Show();
                cout << "-------------------" << endl;
            }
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

    void SearchFood(string name) const
    {
        for (auto item : v)
        {
            if (item->getName() == name && item->getCategory() == "Food")
            {
                item->Show();
                return;
            }
        }
        cout << "Food not found" << endl;
    }

    void SearchGoods(string name) const
    {
        for (auto item : v)
        {
            if (item->getName() == name && item->getCategory() != "Food")
            {
                item->Show();
                return;
            }
        }
        cout << "Goods not found" << endl;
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
    void Selling(string element) const
    {
        for (auto item : v)
        {
            if (item->getName() == element)
            {
                if (item->getQuantity() > 0)
                {
                    cout << "Receipt" << endl;
                    item->Show();
                }
                else
                {
                    cout << "Out of stock" << endl;
                }
                return;
            }
        }
        cout << "Item not found" << endl;
    }

    void SellingFood(string name) const
    {
        for (auto item : v)
        {
            if (item->getName() == name && item->getCategory() == "Food")
            {
                cout << "Receipt" << endl;
                item->Show();
                return;
            }
        }
        cout << "Food not found" << endl;
    }

    void SellingGoods(string name) const
    {
        for (auto item : v)
        {
            if (item->getName() == name && item->getCategory() != "Food")
            {
                cout << "Receipt" << endl;
                item->Show();
                return;
            }
        }
        cout << "Goods not found" << endl;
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

    void DeleteFood(string name)
    {
        for (auto it = v.begin(); it != v.end(); ++it)
        {
            if ((*it)->getName() == name && (*it)->getCategory() == "Food")
            {
                delete* it;
                v.erase(it);
                return;
            }
        }
        cout << "Food not found" << endl;
    }

    void DeleteGoods(string name)
    {
        for (auto it = v.begin(); it != v.end(); ++it)
        {
            if ((*it)->getName() == name && (*it)->getCategory() != "Food")
            {
                delete* it;
                v.erase(it);
                return;
            }
        }
        cout << "Goods not found" << endl;
    }

    ~Supermarket()
    {
        for (auto item : v)
        {
            delete item;
        }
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

        int key;
        do
        {
        cout << "Menu" << endl;
        cout << "1 - Add new food" << endl;
        cout << "2 - Add new goods" << endl;
        cout << "3 - Show all items" << endl;
        cout << "4 - Show food products" << endl;
        cout << "5 - Show industrial goods" << endl;
        cout << "6 - Search food" << endl;
        cout << "7 - Search goods" << endl;
        cout << "8 - Sell food" << endl;
        cout << "9 - Sell goods" << endl;
        cout << "10 - Delete food" << endl;
        cout << "11 - Delete goods" << endl;
        cout << "12 - Save to file" << endl;
        cout << "13 - Load from file" << endl;
        cout << "0 - Exit" << endl;
        
        cout << "Your choice : " << endl;
        cin >> key;
        switch (key)
        {
        case 0:
            cout << "Goodbye! Have a nice day" << endl;
            exit(0);
            break;
        case 1:
        {
            string name, category;
            double price;
            int quantity, day, month, year;

            cout << "Enter name: ";
            cin >> name;
            cout << "Enter category: ";
            cin >> category;
            cout << "Enter price: ";
            cin >> price;
            cout << "Enter quantity: ";
            cin >> quantity;
            cout << "Enter day of expire: ";
            cin >> day;
            cout << "Enter month of expire: ";
            cin >> month;
            cout << "Enter year of expire: ";
            cin >> year;

            s.AddItem(new FoodProduct(name, category, price, quantity, day, month, year));
            break;

        }
        case 2:
        {
            string name, category;
            double price;
            int quantity;

            cout << "Enter name: ";
            cin >> name;
            cout << "Enter category: ";
            cin >> category;
            cout << "Enter price: ";
            cin >> price;
            cout << "Enter quantity: ";
            cin >> quantity;

            s.AddItem(new IndustrialGoods(name, category, price, quantity));
            break;
        }
        case 3:
            s.ShowItems();
            break;
        case 4:
            s.ShowFood();
            break;
        case 5:
            s.ShowIndustrial();
            break;
        case 6:
        {
            string name;
            cout << "Enter name: ";
            cin >> name;
            s.SearchFood(name);
            break;
        }
        case 7:
        {
            string name;
            cout << "Enter name: ";
            cin >> name;
            s.SearchGoods(name);
            break;
        }
        case 8:
        {
            string name;
            cout << "Enter name: ";
            cin >> name;
            s.SellingFood(name);
            break;
        }
        case 9:
        {
            string name;
            cout << "Enter name: ";
            cin >> name;
            s.SellingGoods(name);
            break;
        }
        case 10:
        {
            string name;
            cout << "Enter name: ";
            cin >> name;
            s.DeleteFood(name);
            break;
        }
        case 11:
        {
            string name;
            cout << "Enter name: ";
            cin >> name;
            s.DeleteGoods(name);
            break;
        }
        case 12:
            s.SaveToFile();
            break;
        case 13:
            s.LoadFromFile();
            break;
        default:
            cout << "Incorrect choose" << endl;
            break;
        }

        Sleep(3000);
        system("cls");

        } while (key != 0);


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
