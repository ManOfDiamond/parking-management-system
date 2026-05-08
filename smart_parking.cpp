#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <vector>
#include <algorithm>
#include <ctime>
using namespace std;

class ParkEx
{
protected:
    string msg;

public:
    ParkEx(string m)
    {
        msg = m;
    }

    virtual string what()
    {
        return msg;
    }
};

class NoSlotEx : public ParkEx
{
public:
    NoSlotEx(string m) : ParkEx(m) {}
};

class BadTicketEx : public ParkEx
{
public:
    BadTicketEx(string m) : ParkEx(m) {}
};

class FineEx : public ParkEx
{
    int fine;

public:
    FineEx(string m, int f) : ParkEx(m)
    {
        fine = f;
    }

    int getFine()
    {
        return fine;
    }
};

class Vehicle
{
protected:
    string no;
    string tp;
    string own;

public:
    Vehicle()
    {
        no = "";
        tp = "";
        own = "";
    }

    Vehicle(string n, string t, string o)
    {
        no = n;
        tp = t;
        own = o;
    }

    string getNo()
    {
        return no;
    }

    string getTp()
    {
        return tp;
    }

    string getOwn()
    {
        return own;
    }

    virtual void show()
    {
        cout << "Vehicle No: " << no << ", Type: " << tp << ", Owner: " << own << endl;
    }
};

class Bike : public Vehicle
{
public:
    Bike(string n, string o) : Vehicle(n, "small", o) {}
};

class Car : public Vehicle
{
public:
    Car(string n, string o) : Vehicle(n, "medium", o) {}
};

class Bus : public Vehicle
{
public:
    Bus(string n, string o) : Vehicle(n, "large", o) {}
};

class ParkingSlot
{
    int id;
    string sz;
    bool free;

public:
    ParkingSlot()
    {
        id = 0;
        sz = "";
        free = true;
    }

    ParkingSlot(int i, string s)
    {
        id = i;
        sz = s;
        free = true;
    }

    int getId()
    {
        return id;
    }

    string getSz()
    {
        return sz;
    }

    bool isFree()
    {
        return free;
    }

    void book()
    {
        free = false;
    }

    void leave()
    {
        free = true;
    }

    void show()
    {
        cout << "Slot " << id << " [" << sz << "] : ";
        if (free)
            cout << "Free";
        else
            cout << "Occupied";
        cout << endl;
    }
};

class Ticket
{
    int tid;
    string vno;
    int sid;
    time_t st;
    bool act;

public:
    Ticket()
    {
        tid = 0;
        vno = "";
        sid = 0;
        st = 0;
        act = false;
    }

    Ticket(int t, string v, int s)
    {
        tid = t;
        vno = v;
        sid = s;
        st = time(0);
        act = true;
    }

    int getTid()
    {
        return tid;
    }

    string getVno()
    {
        return vno;
    }

    int getSid()
    {
        return sid;
    }

    bool isAct()
    {
        return act;
    }

    void close()
    {
        act = false;
    }

    int hrs()
    {
        int h = (int)difftime(time(0), st) / 3600;
        if (h <= 0)
            h = 1;
        return h;
    }

    void show()
    {
        cout << "Ticket: " << tid << ", Vehicle: " << vno << ", Slot: " << sid;
        if (act)
            cout << ", Active";
        else
            cout << ", Closed";
        cout << endl;
    }
};

class Node
{
public:
    Vehicle v;
    Node *next;

    Node(Vehicle x)
    {
        v = x;
        next = NULL;
    }
};

class VList
{
    Node *head;

public:
    VList()
    {
        head = NULL;
    }

    void add(Vehicle v)
    {
        Node *n = new Node(v);
        if (head == NULL)
        {
            head = n;
            return;
        }

        Node *p = head;
        while (p->next != NULL)
            p = p->next;
        p->next = n;
    }

    bool del(string no)
    {
        if (head == NULL)
            return false;

        if (head->v.getNo() == no)
        {
            Node *d = head;
            head = head->next;
            delete d;
            return true;
        }

        Node *p = head;
        while (p->next != NULL && p->next->v.getNo() != no)
            p = p->next;

        if (p->next == NULL)
            return false;

        Node *d = p->next;
        p->next = d->next;
        delete d;
        return true;
    }

    void show()
    {
        if (head == NULL)
        {
            cout << "No vehicles are parked now.\n";
            return;
        }

        Node *p = head;
        while (p != NULL)
        {
            p->v.show();
            p = p->next;
        }
    }

    vector<string> nums()
    {
        vector<string> a;
        Node *p = head;
        while (p != NULL)
        {
            a.push_back(p->v.getNo());
            p = p->next;
        }
        return a;
    }

    ~VList()
    {
        Node *p = head;
        while (p != NULL)
        {
            Node *d = p;
            p = p->next;
            delete d;
        }
    }
};

template <class T>
void sortRec(vector<T> &a)
{
    sort(a.begin(), a.end());
}

template <class T>
int searchRec(vector<T> a, T key)
{
    for (int i = 0; i < (int)a.size(); i++)
    {
        if (a[i] == key)
            return i;
    }
    return -1;
}

class ParkingSystem
{
    vector<ParkingSlot> sl;
    vector<Ticket> tk;
    VList vl;
    queue<Vehicle> waitq;
    stack<string> exits;
    int nt;

    int findSlot(string tp)
    {
        for (int i = 0; i < (int)sl.size(); i++)
        {
            if (sl[i].isFree() && sl[i].getSz() == tp)
                return i;
        }
        return -1;
    }

    int findTicket(int id)
    {
        for (int i = 0; i < (int)tk.size(); i++)
        {
            if (tk[i].getTid() == id && tk[i].isAct())
                return i;
        }
        return -1;
    }

public:
    ParkingSystem()
    {
        nt = 101;

        sl.push_back(ParkingSlot(1, "small"));
        sl.push_back(ParkingSlot(2, "small"));
        sl.push_back(ParkingSlot(3, "medium"));
        sl.push_back(ParkingSlot(4, "medium"));
        sl.push_back(ParkingSlot(5, "large"));
    }

    void enter(Vehicle v)
    {
        try
        {
            int i = findSlot(v.getTp());
            if (i == -1)
                throw NoSlotEx("No " + v.getTp() + " slot available. Vehicle added to waiting queue.");

            sl[i].book();
            vl.add(v);
            Ticket t(nt, v.getNo(), sl[i].getId());
            tk.push_back(t);
            cout << "Vehicle parked successfully. Ticket id: " << nt << endl;
            nt++;
        }
        catch (NoSlotEx &e)
        {
            waitq.push(v);
            cout << "Error: " << e.what() << endl;
            throw;
        }
    }

    void exitV(int id)
    {
        int i = findTicket(id);
        if (i == -1)
            throw BadTicketEx("Invalid ticket or ticket already closed.");

        int h = tk[i].hrs();
        int bill = h * 20;

        if (h > 5)
            throw FineEx("Vehicle overstayed. Extra fine added.", 100);

        for (int j = 0; j < (int)sl.size(); j++)
        {
            if (sl[j].getId() == tk[i].getSid())
            {
                sl[j].leave();
                break;
            }
        }

        vl.del(tk[i].getVno());
        exits.push(tk[i].getVno());
        tk[i].close();

        cout << "Exit done. Hours: " << h << ", Bill: Rs. " << bill << endl;

        if (!waitq.empty())
        {
            Vehicle v = waitq.front();
            waitq.pop();
            cout << "Trying to park waiting vehicle: " << v.getNo() << endl;
            try
            {
                enter(v);
            }
            catch (ParkEx &e)
            {
                cout << "Waiting vehicle could not be parked now.\n";
            }
        }
    }

    void showSlots()
    {
        cout << "\nSlot Availability:\n";
        for (int i = 0; i < (int)sl.size(); i++)
            sl[i].show();
    }

    void showVeh()
    {
        cout << "\nParked Vehicles:\n";
        vl.show();
    }

    void showWait()
    {
        cout << "\nWaiting Queue:\n";
        if (waitq.empty())
        {
            cout << "No vehicle in waiting queue.\n";
            return;
        }

        queue<Vehicle> q = waitq;
        while (!q.empty())
        {
            q.front().show();
            q.pop();
        }
    }

    void showExit()
    {
        cout << "\nRecent Exits Stack:\n";
        if (exits.empty())
        {
            cout << "No recent exits.\n";
            return;
        }

        stack<string> s = exits;
        while (!s.empty())
        {
            cout << s.top() << endl;
            s.pop();
        }
    }

    void sortNums()
    {
        vector<string> a = vl.nums();
        sortRec(a);
        cout << "\nSorted Vehicle Numbers:\n";
        if (a.empty())
            cout << "No record found.\n";
        for (int i = 0; i < (int)a.size(); i++)
            cout << a[i] << endl;
    }

    void searchNum(string x)
    {
        vector<string> a = vl.nums();
        sortRec(a);
        int pos = searchRec(a, x);
        if (pos == -1)
            cout << x << " not found.\n";
        else
            cout << x << " found at sorted position " << pos + 1 << ".\n";
    }
};

class Admin
{
    string nm;

public:
    Admin(string n)
    {
        nm = n;
    }

    void menu(ParkingSystem &ps)
    {
        int ch;
        do
        {
            cout << "\n===== Smart Parking Management System =====\n";
            cout << "1. Vehicle Entry\n";
            cout << "2. Vehicle Exit\n";
            cout << "3. Show Slots\n";
            cout << "4. Show Parked Vehicles\n";
            cout << "5. Show Waiting Queue\n";
            cout << "6. Show Recent Exits\n";
            cout << "7. Sort Vehicle Numbers\n";
            cout << "8. Search Vehicle Number\n";
            cout << "9. Exit Program\n";
            cout << "Enter choice: ";
            cin >> ch;

            try
            {
                if (ch == 1)
                {
                    string no, ow;
                    int tp;
                    cout << "Enter vehicle number: ";
                    cin >> no;
                    cout << "Enter owner name: ";
                    cin >> ow;
                    cout << "1. Bike(small)  2. Car(medium)  3. Bus(large): ";
                    cin >> tp;

                    if (tp == 1)
                    {
                        Bike b(no, ow);
                        ps.enter(b);
                    }
                    else if (tp == 2)
                    {
                        Car c(no, ow);
                        ps.enter(c);
                    }
                    else if (tp == 3)
                    {
                        Bus b(no, ow);
                        ps.enter(b);
                    }
                    else
                        cout << "Invalid vehicle type.\n";
                }
                else if (ch == 2)
                {
                    int id;
                    cout << "Enter ticket id: ";
                    cin >> id;
                    ps.exitV(id);
                }
                else if (ch == 3)
                    ps.showSlots();
                else if (ch == 4)
                    ps.showVeh();
                else if (ch == 5)
                    ps.showWait();
                else if (ch == 6)
                    ps.showExit();
                else if (ch == 7)
                    ps.sortNums();
                else if (ch == 8)
                {
                    string x;
                    cout << "Enter vehicle number to search: ";
                    cin >> x;
                    ps.searchNum(x);
                }
                else if (ch == 9)
                    cout << "Program closed by admin " << nm << ".\n";
                else
                    cout << "Wrong choice.\n";
            }
            catch (FineEx &e)
            {
                cout << "Fine Error: " << e.what() << " Fine = Rs. " << e.getFine() << endl;
            }
            catch (ParkEx &e)
            {
                cout << "Handled in Admin: " << e.what() << endl;
            }
        } while (ch != 9);
    }
};

int main()
{
    ParkingSystem ps;
    Admin ad("TA");
    ad.menu(ps);
    return 0;
}
