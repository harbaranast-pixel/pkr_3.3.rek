#include <iostream>
using namespace std;

typedef int Info;
struct Elem
{
    Elem* next, * prev;
    Info info;
};

void enqueue(Elem*& current, Elem*& last, Info value);
void Remove(Elem*& first, Elem* current, Info target);
void printList(Elem* current);

void enqueue(Elem*& current, Elem*& last, Info value) {
    if (current == NULL) {
        current = new Elem;
        current->info = value;
        current->next = NULL;
        current->prev = NULL;
        last = current;
        return;
    }

    if (current->next == NULL) {
        Elem* tmp = new Elem;
        tmp->info = value;
        tmp->next = NULL;
        tmp->prev = current;  
        current->next = tmp;  
        last = tmp;           
        return;
    }

    enqueue(current->next, last, value);
}

void Remove(Elem*& first, Elem* current, Info target)
{
    if (current == NULL)
        return;

    Elem* nextNode = current->next;

    if (current->info == target) //2
    {
        Elem* toDel = current->prev; //3

        if (toDel != NULL)
        {
            Elem* beforeDel = toDel->prev; //4
            current->prev = beforeDel; //5

            if (beforeDel != NULL)
                beforeDel->next = current; // 6
            else
                first = current;

            delete toDel; //7
        }
    }

    Remove(first, nextNode, target);
}

void printList(Elem* current)
{
    if (current == NULL) {
        cout << "nullptr" << endl;
        return;
    }

    cout << current->info << " <-> ";
    printList(current->next);
}

int main()
{
    Elem* first = NULL;
    Elem* last = NULL;

    enqueue(first, last, 10);
    enqueue(first, last, 20);
    enqueue(first, last, 30);
    enqueue(first, last, 40);
    enqueue(first, last, 25);
    enqueue(first, last, 30);

    cout << "Spysok do vydalennya: ";
    printList(first);

    int target;
    cout << "Vvedit znachennya, pered yakym treba vydalyty element: ";
    cin >> target;

    Elem* current = first; //1
    Remove(first, current, target);

    cout << "Spysok pislya vydalennya: ";
    printList(first);

    return 0;
}