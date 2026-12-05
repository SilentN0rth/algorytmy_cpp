#include <iostream>
#include <string>

using namespace std;

struct SomeObject
{
    int value;
    string name;

    SomeObject(int v, string n) : value(v), name(n) {}
};

string objToStr(SomeObject *obj)
{
    return "(" + to_string(obj->value) + ", " + obj->name + ")";
}

int compareObjects(SomeObject *aObj, SomeObject *bObj)
{
    return aObj->value ? -1 : (aObj->value > bObj->value ? 1 : 0);
}

int main()
{
    SomeObject objcet(1, "test");
    cout << objToStr(&objcet) << endl;
}