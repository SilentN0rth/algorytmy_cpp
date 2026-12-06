// ....
// MAKSYMILIAN SZEWCZYK
// sm60057@zut.edu.pl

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
    typedef string (*PrintFunction)(T);
    typedef int (*DataComp)(T, T);

    DynamicArray()
    {
        maxSize = 1;
        size = 0;
        arr = new T[maxSize];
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
        if (size == maxSize)
        {
            resize();
        }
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
        if (freeOldMem)
            delete arr[index];
        arr[index] = value;
        return true;
    }

    T &operator[](int ind)
    {
        return arr[ind];
    }

    void clear(bool freeMemory = false)
    {
        if (freeMemory)
        {
            for (int i = 0; i < size; i++)
                delete arr[i];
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
                bool swap = false;
                if (compare != nullptr)
                {
                    if (compare(arr[j], arr[j + 1]) > 0)
                        swap = true;
                }
                else
                {
                    if (arr[j] > arr[j + 1])
                        swap = true;
                }
                if (swap)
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

    string toStr(int maxItems = 10, PrintFunction printer = nullptr) const
    {
        string msg = "(array, size=" + to_string(size) + ", maxSize=" + to_string(maxSize) + "): ";
        for (int i = 0; i < (int)size && i < maxItems; i++)
        {
            if (i > 0)
                msg += ", ";
            if (printer != nullptr)
                msg += printer(arr[i]);
        }
        if ((int)size > maxItems)
            msg += ", ";

        return msg;
    }

    int getSize() const
    {
        return size;
    }

    int getMaxSize() const
    {
        return maxSize;
    }

private:
    T *arr;
    int maxSize;
    int size; // size_t

    void resize()
    {
        // todo sprawdzic
        int newSize = maxSize * 2;
        T *newArr = new T[newSize];
        for (int i = 0; i < size; i++)
        {
            newArr[i] = arr[i];
        }
        delete[] arr;
        arr = newArr;
        maxSize = newSize;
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
    if (aObj->value < bObj->value)
        return -1;
    if (aObj->value > bObj->value)
        return 1;
    return 0;
}

int main()
{
    srand(time(nullptr));

    DynamicArray<SomeObject *> *arr1 = new DynamicArray<SomeObject *>();

    const int order = 7;
    const int n = pow(10, order);

    clock_t t1 = clock();
    double maxTime = 0.0;

    for (int i = 0; i < n; i++)
    {
        SomeObject *so = new SomeObject(rand() % 100000, "so" + to_string(i));
        clock_t t1Elem = clock();
        arr1->add(so);
        clock_t t2Elem = clock();
        double timePerElem = (double)(t2Elem - t1Elem) / CLOCKS_PER_SEC;
        if (timePerElem > maxTime)
        {
            maxTime = timePerElem;
            cout << "new bad time per element: " << timePerElem * 1000 << " ms, index: " << i << endl;
        }
    }

    clock_t t2 = clock();
    double total = (double)(t2 - t1) / CLOCKS_PER_SEC;
    cout << arr1->toStr(10, objToStr) << endl;
    cout << "total time: " << total << " s" << endl;
    cout << "amortized time: " << total / n * 1e9 << " ns" << endl;
    cout << " ----- " << endl;

    cout << "getAt(5): " << objToStr(*arr1->getAt(5)) << endl;
    cout << "getAt(-1): " << (arr1->getAt(-1) == nullptr ? "out of range" : "ok") << endl;
    cout << " ----- " << endl;

    cout << "setAt(0): " << arr1->setAt(0, new SomeObject(-1, "new"), true) << endl;
    cout << "setAt(n): " << arr1->setAt(n, nullptr) << endl;
    cout << " ----- " << endl;

    DynamicArray<SomeObject *> *arr2 = new DynamicArray<SomeObject *>();
    for (int i = 0; i < 10; i++)
        arr2->add(new SomeObject(rand() % 100, "so" + to_string(i)));
    cout << "before: " << arr2->toStr(10, objToStr) << endl;
    arr2->bubbleSort(compareObjects);
    cout << "after: " << arr2->toStr(10, objToStr) << endl;
    arr2->clear(true);
    arr1->clear(true);
    cout << arr1->toStr(10, objToStr) << endl;
    delete arr1;

    delete arr2;
    return 0;
}
