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
        if constexpr (is_pointer<T>::value)
        {
            if (freeMemory)
            {
                for (int i = 0; i < size; i++)
                    delete arr[i];
            }
        }
        size = 0;
    }

    void bubbleSort(DataComp compare = nullptr)
    {
        for (int i = 0; i < size - 1; i++)
        {
            bool flag = false;
            for (int j = 0; j < size - 1 - i; j++)
            {
                bool greater = compare != nullptr ? compare(arr[j], arr[j + 1]) > 0 : arr[j] > arr[j + 1];
                if (greater)
                {
                    T tmp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = tmp;
                    flag = true;
                }
            }
            if (!flag)
                break;
        }
    }

    string toStr(int maxItems = 10, DataToStr printer = nullptr) const
    {
        string msg = "(array, size=" + to_string(size) + ", maxSize=" + to_string(maxArrSize) + "): ";
        for (int i = 0; i < (int)size && i < maxItems; i++)
        {
            if (i > 0)
                msg += ", ";
            if (printer != nullptr)
                msg += printer(arr[i]);
            else if constexpr (is_arithmetic<T>::value)
                msg += to_string(arr[i]);
        }
        if ((int)size > maxItems)
            msg += ", ...";

        return msg;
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

    // DynamicArray<int> *da = new DynamicArray<int>();
    // for (int i = 0; i < 5; i++)
    //     da->add(i * 10);

    // cout << "getAt(2): " << *da->getAt(2) << endl;
    // cout << "getAt(-1): " << (da->getAt(-1) == nullptr ? "nullptr" : "ok") << endl;
    // cout << "getAt(5): " << (da->getAt(5) == nullptr ? "nullptr" : "ok") << endl;
    // cout << "setAt(1, 99): " << da->setAt(1, 99) << endl;
    // cout << "setAt(5, 99): " << da->setAt(5, 99) << endl;
    // cout << "da[1]: " << (*da)[1] << endl;
    // (*da)[0] = 7;
    // cout << "da[0]: " << (*da)[0] << endl;
    // delete da;
    // return 0;

    // DynamicArray<SomeObject *> *da = new DynamicArray<SomeObject *>();
    // for (int i = 0; i < 5; i++)
    // {
    //     da->add(new SomeObject(i, "obj" + to_string(i)));
    // }

    // da->setAt(0, new SomeObject(100, "new"), true);
    // cout << "size before clear: " << da->getSize() << endl;
    // da->clear(true);
    // cout << "size after clear: " << da->getSize() << endl;

    // for (int i = 0; i < 3; i++)
    //     da->add(new SomeObject(i, "again" + to_string(i)));
    // delete da;
    // return 0;

    // DynamicArray<int> *da = new DynamicArray<int>();
    // for (int i = 0; i < 15; i++)
    //     da->add(i * i);

    // cout << da->toStr() << endl;
    // cout << da->toStr(3) << endl;

    // DynamicArray<SomeObject *> *objs = new DynamicArray<SomeObject *>();
    // for (int i = 0; i < 5; i++)
    //     objs->add(new SomeObject(i, "object" + to_string(i)));
    // cout << objs->toStr(10, objToStr) << endl;
    // objs->clear(true);

    // delete da;
    // delete objs;
    // return 0;

    srand(time(nullptr));

    DynamicArray<int> *da = new DynamicArray<int>();
    for (int i = 0; i < 15; i++)
        da->add(rand() % 100);
    cout << "before bubble sortt: " << da->toStr() << endl;
    da->bubbleSort();
    cout << "after bubble sort: " << da->toStr() << endl;
    delete da;

    DynamicArray<SomeObject *> *objs = new DynamicArray<SomeObject *>();
    for (int i = 0; i < 10; i++)
        objs->add(new SomeObject(rand() % 100, "so" + to_string(i)));
    cout << "before bubble sort: " << objs->toStr(10, objToStr) << endl;
    objs->bubbleSort(compareObjects);
    cout << "after bubble sort: " << objs->toStr(10, objToStr) << endl;
    objs->clear(true);

    delete objs;
    return 0;
}
