#include <iostream>
#include <string>
#include <exception>

using namespace std;

template <class T> class Set;
template <class T> ostream& operator << (ostream&, Set<T>&);
template <class T> istream& operator >> (istream&, Set<T>&);

template <class T>
class Set
{
    T* v;        // внутрішній динамічний масив
    int size;    // кількість елементів у множині

public:
    Set();                              // конструктор за замовчуванням
    Set(const Set<T>&);                 // конструктор копіювання
    ~Set();                             // деструктор

    bool contains(T item);              // перевірка наявності елемента
    Set<T>& operator += (T item);       // додавання елемента (з перевіркою на унікальність)
    Set<T>& operator -= (T item);       // видалення елемента
    Set<T> operator + (Set<T>& other);  // об'єднання двох множин
    T& operator [] (int index);         // індексування (для генерації винятку)
    Set<T>& operator = (const Set<T>&); // оператор присвоєння

    friend ostream& operator << <>(ostream&, Set<T>&);
    friend istream& operator >> <>(istream&, Set<T>&);
};


template <class T>
Set<T>::Set()
{
    v = 0; 
    size = 0;
}

template <class T>
Set<T>::Set(const Set<T>& x)
{
    size = x.size;
    if (size > 0)
    {
        v = new T[size];
        for (int i = 0; i < size; i++)
            v[i] = x.v[i];
    }
    else
    {
        v = 0;
    }
}

template <class T>
Set<T>::~Set()
{
    if (v != 0)
        delete[] v;
}

template <class T>
bool Set<T>::contains(T item)
{
    for (int i = 0; i < size; i++)
    {
        if (v[i] == item) return true;
    }
    return false;
}

template <class T>
Set<T>& Set<T>::operator += (T item)
{
    // зберігає лише унікальні елементи
    if (contains(item))
        return *this;

    // новий масив більшого розміру
    T* temp = new T[size + 1];
    for (int i = 0; i < size; i++)
        temp[i] = v[i];

    temp[size] = item; 

    if (v != 0) delete[] v; 
    v = temp;
    size++;

    return *this;
}

template <class T>
Set<T>& Set<T>::operator -= (T item)
{
    if (!contains(item))
    {
        throw exception("Error: Element not found in the Set!");
    }

    T* temp = new T[size - 1];
    int j = 0;
    for (int i = 0; i < size; i++)
    {
        if (v[i] != item)
        {
            temp[j] = v[i];
            j++;
        }
    }

    delete[] v;
    v = temp;
    size--;

    return *this;
}

template <class T>
Set<T> Set<T>::operator + (Set<T>& other)
{
    Set<T> result(*this); // копія поточної множини
    for (int i = 0; i < other.size; i++)
    {
        result += other.v[i]; // += автоматично відкине дублікати
    }
    return result;
}

template <class T>
T& Set<T>::operator [] (int index)
{
    if (index < 0 || index >= size)
    {
        throw exception("Error: Index out of the range!");
    }
    return v[index];
}

template <class T>
Set<T>& Set<T>::operator = (const Set<T>& x)
{
    if (this != &x)
    {
        if (v != 0) delete[] v;
        size = x.size;
        if (size > 0)
        {
            v = new T[size];
            for (int i = 0; i < size; i++)
                v[i] = x.v[i];
        }
        else
        {
            v = 0;
        }
    }
    return *this;
}

template <class T>
istream& operator >> (istream& is, Set<T>& x)
{
    int n;
    cout << "How many elements to add? ";
    is >> n;
    for (int i = 0; i < n; i++)
    {
        T temp;
        cout << "element[" << i << "] = ? ";
        is >> temp;
        x += temp; 
    }
    return is;
}

template <class T>
ostream& operator << (ostream& os, Set<T>& x)
{
    os << "{ ";
    for (int i = 0; i < x.size; i++)
        os << x.v[i] << " ";
    os << "}" << endl;
    return os;
}

int main()
{
    try
    {
        // 1. INT
        cout << "--- 1. Set of INT ---" << endl;
        Set<int> setInt1, setInt2;
        setInt1 += 5;
        setInt1 += 10;
        setInt1 += 5; // Спроба додати дублікат (не додасться)

        cout << "Set 1: " << setInt1;

        setInt2 += 10;
        setInt2 += 20;
        cout << "Set 2: " << setInt2;

        Set<int> unionInt = setInt1 + setInt2;
        cout << "Union (Set1 + Set2): " << unionInt;
        cout << endl;

        // 2. DOUBLE
        cout << "--- 2. Set of DOUBLE ---" << endl;
        Set<double> setDouble;
        setDouble += 3.14;
        setDouble += 2.71;
        cout << "Double Set: " << setDouble;
        cout << "Removing 3.14..." << endl;
        setDouble -= 3.14;
        cout << "Double Set now: " << setDouble;
        cout << endl;

        // 3. std::string
        cout << "--- 3. Set of STRING ---" << endl;
        Set<string> setStr;
        setStr += "Hello";
        setStr += "World";
        setStr += "C++";
        cout << "String Set: " << setStr;
        cout << endl;

        // 4. Винятки
        cout << "--- 4. Exceptions Testing ---" << endl;

        cout << "Attempting to access element out of range [10]..." << endl;
        cout << setInt1[10] << endl; 

    }
    catch (exception e)
    {
        cerr << "\nEXCEPTION CAUGHT: " << e.what() << endl;
    }

    system("pause");
    return 0;
}