#include <iostream>
#include <string>
#include <type_traits>
#include <cmath>
#include <ctime>
#include <cstdlib>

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

    T *getAt(int index)
    {
        if (index < 0 || index >= size)
            return nullptr;
        return &arr[index];
    }

    bool setAt(int index, T value, bool freeOldMem = false)
    {
        if (index < 0 || index >= size)
            return false;
        if constexpr (is_pointer<T>::value)
        {
            if (freeOldMem)
                delete arr[index];
        }
        arr[index] = value;
        return true;
    }

    T &operator[](int ind)
    {
        return arr[ind];
    }

    void clear(bool freeMemory = false)
    {
        (void)freeMemory;
        size = 0;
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
    int maxArrSize;
    int size;

    void growArray()
    {
        int newMaxSize = maxArrSize * 2;
        T *newArr = new T[newMaxSize];
        for (int i = 0; i < size; i++)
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

    DynamicArray<int> *da = new DynamicArray<int>();
    for (int i = 0; i < 5; i++)
        da->add(i * 10);

    cout << "getAt(2): " << *da->getAt(2) << endl;
    cout << "getAt(-1): " << (da->getAt(-1) == nullptr ? "nullptr" : "ok") << endl;
    cout << "getAt(5): " << (da->getAt(5) == nullptr ? "nullptr" : "ok") << endl;
    cout << "setAt(1, 99): " << da->setAt(1, 99) << endl;
    cout << "setAt(5, 99): " << da->setAt(5, 99) << endl;
    cout << "da[1]: " << (*da)[1] << endl;
    (*da)[0] = 7;
    cout << "da[0]: " << (*da)[0] << endl;
    delete da;
    return 0;
}
