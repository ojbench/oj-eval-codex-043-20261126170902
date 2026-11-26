#include <iostream>
#include <cstdio>
using namespace std;

namespace LIST
{

struct NODE
{
    int value;
    NODE *next;
    NODE *prev;
};

NODE *head = nullptr, *tail = nullptr;
int len = 0;

void Pre()
{
    head = tail = nullptr;
    len = 0;
}
NODE* move(int i)
{
    if (i < 0 || i >= len)
        return nullptr;

    if (i < len / 2)
    {
        NODE *node = head;
        for (int position = 0; position < i; ++position)
            node = node->next;
        return node;
    }
    NODE *node = tail;
    for (int position = len - 1; position > i; --position)
        node = node->prev;
    return node;
}
void insert(int i, int x)
{
    NODE *right = move(i);
    NODE *left = right ? right->prev : tail;
    NODE *node = new NODE{x, right, left};
    if (left)
        left->next = node;
    else
        head = node;
    if (right)
        right->prev = node;
    else
        tail = node;
    ++len;
}
void remove(int i)
{
    NODE *node = move(i);
    if (node->prev)
        node->prev->next = node->next;
    else
        head = node->next;
    if (node->next)
        node->next->prev = node->prev;
    else
        tail = node->prev;
    delete node;
    --len;
}
int Get_length()
{
    return len;
}
int Query(int i)
{
    NODE *node = move(i);
    return node ? node->value : -1;
}

void Print()
{
    if (!head)
    {
        cout << -1 << endl;
        return;
    }
    for (NODE *node = head; node; node = node->next)
    {
        if (node != head)
            cout << ' ';
        cout << node->value;
    }
    cout << endl;
}

void Clear()
{
    while (head)
    {
        NODE *next = head->next;
        delete head;
        head = next;
    }
    tail = nullptr;
    len = 0;
}

}
int n;
int main()
{
    cin >> n;
    int op, x, p, ans;
    LIST::Pre();
    for (int _=0;_<n;++_)
    {
        cin >> op;
        switch(op)
        {
            case 0:
                ans = LIST::Get_length();
                cout << ans << endl;
                break;
            case 1:
                cin >> p >> x;
                LIST::insert(p,x);
                break;
            case 2:
                cin >> p;
                ans = LIST::Query(p);
                cout << ans << endl;
                break;
            case 3:
                cin >> p;
                LIST::remove(p);
                break;
            case 4:
                LIST::Print();
                break;
        }
    }
    LIST::Clear();
    return 0;
}
