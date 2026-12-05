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

    void add(T val)
    {
        if (size == maxArrSize)
            growArray();
        arr[size++] = val;
    }

    void clear(bool freeMemory = false)
    {
        (void)freeMemory;
        size = 0;
        arr = nullptr;
    }

    int getSize() const
    {
        return size;
    }

    int getMaxSize() const
    {
        return maxArrSize;
    }

private:
    T *arr;
    size_t maxArrSize;
    size_t size;

    void growArray()
    {
        int newMaxSize = maxArrSize * 2;
        T *newArr = new T[newMaxSize];
        for (size_t i = 0; i < size; i++)
        {
            newArr[i] = arr[i];
        }
        delete[] arr;
        arr = newArr;
        maxArrSize = newMaxSize;
    }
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

    DynamicArray<int> *arr = new DynamicArray<int>();

    for (int i = 0; i < 10; i++)
    {
        arr->add(i);
        cout << "size array: " << arr->getSize() << endl;
        cout << "max size array: " << arr->getMaxSize() << endl;
    }

    delete arr;
    return 0;
}