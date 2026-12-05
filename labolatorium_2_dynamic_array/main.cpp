#include <iostream>
#include <string>

using namespace std;

template <typename T>
class DynamicArray
{
public:
    typedef string (*DataToStr)(T);
    typedef int (*DataComp)(T, T);

    DynamicArray()
    {
        maxArrSize = 1;
        size = 0;
        arr = new T[maxArrSize];
    }

    DynamicArray(const DynamicArray &) = delete;
    DynamicArray &operator=(const DynamicArray &) = delete;

    ~DynamicArray()
    {
        clear(true);
        delete[] arr;
    }

    void clear(bool freeMemory = false)
    {
        (void)freeMemory;
        size = 0;
        arr = nullptr;
    }

private:
    T *arr;
    size_t maxArrSize;
    size_t size;
};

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
    return aObj->value < bObj->value ? -1 : (aObj->value > bObj->value ? 1 : 0);
}

int main()
{
    SomeObject object(1, "test");
    cout << objToStr(&object) << endl;

    DynamicArray<int> *arr = new DynamicArray<int>();
    delete arr;
    return 0;
}