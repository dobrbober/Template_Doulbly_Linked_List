#include <iostream>
#include <conio.h>

using namespace std;

template <typename T>
struct List
{
    T* Data = nullptr;

    List* Next = nullptr;
    List* Before = nullptr;
};

//Функции добавления и удаления в начало и конец списка
template <typename T>
inline void Push_back(const T& input, List<T>* List);
template <typename T>
inline void Push_front(const T& input, List<T>* list);
template <typename T>
inline void Pop_back(List<T>*& list);
template <typename T>
inline void Pop_front(List<T>*& list);

//Системные функции прописаные вручную
template <typename T>
inline void emplace(const T& input, List<T>* After);
template <typename T>
inline void swap(const int& posFirst, const int& posSec, List<T>* list);
template <typename T>
inline void swap(List<T>* ptrFirst, List<T>* ptrSec);
template <typename T>
inline void fill(const T& input, List<T>* list);
template <typename T>
inline void clear(List<T>*& list);

//Функции не требующие выбора
template <typename T>
inline void CreateList(List<T>*& list);
template <typename T>
inline void DeleteList(List<T>*& list);
template <typename T>
inline void Output(List<T>* list);

//Самописные фунции
template <typename T>
int sizeList(List<T>* list);
template <typename T>
inline void FindElement(const T& DesiredEl, List<T>* list);
template<typename T>
List<T>* FindPtrElement(const int& iFindPtrElement, List<T>* list);
template <typename T>
inline void MinEl(List<T>* list);
template <typename T>
inline void MaxEl(List<T>* list);
template <typename T>
inline void SortList(List<T>* list);

//Функция для взаимодействия со списком
template <typename T>
void ControlList(List<T>* list);

//Проверка правильности ввода позиции элемента
template <typename T>
void CheckInputPosition (int& iInputPosition, List<T>* list);

int main()
{
    setlocale(LC_ALL, "RUS");
    
    while (true)
    {
        system("cls");

        cout << "Выберите тип списка, который хотите создать:\n i.Список целых чисел\n d.Список дробных чисеk с повышенной точностью\n f.Список дробных чисел\n c.Список из отдельных символов\n s.Список для текстовых значений\n e.Выход из программы" << endl;   

        switch (_getch())
        {
            case 'i':
            {
                system("cls");
                List<int>* list = nullptr;
                CreateList(list);
                ControlList(list);
                DeleteList(list);
                break; 
            }
            case 'd':
            {
                system("cls");
                List<double>* list = nullptr;
                CreateList(list);
                ControlList(list);
                DeleteList(list);
                break;
            }
            case 'f':
            {
                system("cls");
                List<float>* list = nullptr;
                CreateList(list);
                ControlList(list);
                DeleteList(list);
                break;
            }
            case 'c':
            {
                system("cls");
                List<char>* list = nullptr;
                CreateList(list);
                ControlList(list);
                DeleteList(list);
                break;
            }
            case 's':
            {
                system("cls");
                List<string>* list = nullptr;
                CreateList(list);
                ControlList(list);
                DeleteList(list);
                break;
            }
            case 'e': return 0;
            default:
            {
                cout << "Неверный символ! Выберите снова. Проверьте раскладку клавиатуры, должна быть английская раскладка!" << endl;
                system("pause");
                break;
            }
        }
    }
}

template<typename T>
inline void CreateList(List<T>*& list) //Создание списка
{
    list = new List<T>;
    list->Data = new T;
    cout << "Введите элемент начала списка: ";
    cin >> *(list->Data);
    system("cls");
};

template<typename T>
inline void DeleteList(List<T>*& list) //Удаление списка
{
    while (list->Next != nullptr) list = list->Next;
    while (list->Before != nullptr)
    {
        list = list->Before;
        delete list->Next->Data;
        list->Next->Data = nullptr;
        delete list->Next;
        list->Next = nullptr;
    }
    delete list;
    list = nullptr;
};

template<typename T>
inline void Output(List<T>* list) //Вывод списка
{
    cout << "В списке сейчас:\n";

    while (list->Before != nullptr) list = list->Before;
    while (list->Next != nullptr)
    {
        cout << *(list->Data) << "\t";
        list = list->Next;
    }
    cout << *(list->Data) << endl;
}

template<typename T>
inline void Push_back(const T& input, List<T>* list) //Добавление элемента в конец списка
{
    while (list->Next != nullptr) list = list->Next;
    list->Next = new List<T>;
    list->Next->Before = list;
    list->Next->Data = new T;
    *(list->Next->Data) = input;
};

template<typename T>
inline void Push_front(const T& input, List<T>* list) //Добаление элемента в начало списка
{
    while (list->Before != nullptr) list = list->Before;
    list->Before = new List<T>;
    list->Before->Next = list;
    list->Before->Data = new T;
    *(list->Before->Data) = input;
};

template<typename T>
inline void Pop_back(List<T>*& list) //Удаление последнего элемента в списке
{
    while (list->Next != nullptr) list = list->Next;
    list = list->Before;
    delete list->Next;
    list->Next = nullptr;
};

template<typename T>
inline void Pop_front(List<T>*& list) //Удаление первого элемента в списке
{
    while (list->Before != nullptr) list = list->Before;
    list = list->Next;
    delete list->Before;
    list->Before = nullptr;
};

template<typename T>
inline void emplace(const T& input, List<T>* After) //Вставка элемента после конкретного элемента в списке
{
    if (After == nullptr) return;
    if (After->Next == nullptr)
    {
        Push_back(input, After);
        return;
    }

    List<T>* ptrTemplateList = After->Next;

    After->Next = new List<T>;
    After->Next->Before = After;
    After->Next->Data = new T;
    *(After->Next->Data) = input;

    After = After->Next;

    After->Next = ptrTemplateList;
    After->Next->Before = After;
}

template<typename T>
inline void swap(const int& posFirst, const int& posSec, List<T>* list)//Замена данных элементов списка друг на друга при помощи конкретных позиций
{
    while (list->Before != nullptr) list = list->Before;

    List<T>* ptrFirst = list;
    List<T>* ptrSec = list;

    for (int i = 0; i < posFirst - 1; i++) ptrFirst = ptrFirst->Next;
    for (int i = 0; i < posSec - 1; i++) ptrSec = ptrSec->Next;

    T tTemplate = *(ptrFirst->Data);

    *(ptrFirst->Data) = *(ptrSec->Data);
    *(ptrSec->Data) = tTemplate;
};

template<typename T>
void swap(List<T>* ptrFirst, List<T>* ptrSec)//Замена переменных друг на друга при помощи указателей на элементы списка
{
    T tTemplate = *(ptrFirst->Data);

    *(ptrFirst->Data) = *(ptrSec->Data);
    *(ptrSec->Data) = tTemplate;
};

template<typename T>
inline void fill(const T& input, List<T>* list)//Заполнение всего списка одним значением
{
    while (list->Before != nullptr) list = list->Before;
    while (list->Next != nullptr)
    {
        *(list->Data) = input;
        list = list->Next;
    }
    *(list->Data) = input;
};

template<typename T>
inline void clear(List<T>*& list)//Очистка списка
{
    DeleteList(list);
    CreateList(list);
};

template<typename T>
inline int sizeList(List<T>* list)//Возвращение количества элиментов в списке
{
    int iSize = 1;

    while (list->Next != nullptr) list = list->Next;
    while (list->Before != nullptr)
    {
        iSize++;
        list = list->Before;
    }

    return iSize;
};

template<typename T>
inline void FindElement(const T& DesiredEl, List<T>* list)//Поиск элемента по значению
{
    int iQuantity = 0;
    while (list->Before != nullptr) list = list->Before;
    while (list->Next != nullptr)
    {
        if (DesiredEl == *(list->Data))
        {
            cout << *(list->Data) << "\t";
            iQuantity++;
        }
        list = list->Next;
    }
    cout << "Количество найденых элементов" << iQuantity << endl;
}
;

template<typename T>
List<T>* FindPtrElement(const int& iFindPtrElement, List<T>* list)//Поиск элемента по 
{
    while (list->Before != nullptr) list = list->Before;
    
    List<T>* ptrDesiredElement = list;
    
    if(sizeList(list) == iFindPtrElement)
    {
       while (ptrDesiredElement->Next != nullptr) ptrDesiredElement = ptrDesiredElement->Next;
       return ptrDesiredElement;
    }
    else
    {
        for (int i = 0; i < iFindPtrElement - 1; i++) ptrDesiredElement = ptrDesiredElement->Next;
        return ptrDesiredElement;
    }
}
;

template<typename T>
inline void MinEl(List<T>* list) //Поиск минимального элемента
{
    while (list->Before != nullptr) list = list->Before;

    T tMinEl = *(list->Data);
    while (list->Next != nullptr)
    {
        list = list->Next;
        if (tMinEl > *(list->Data)) tMinEl = *(list->Data);
    }
    cout << "Минимальный элемент списка: " << tMinEl << endl;
};

template<typename T>
inline void MaxEl(List<T>* list) //Поиск максимального элемента
{
    while (list->Before != nullptr) list = list->Before;

    T tMaxEl = *(list->Data);
    while (list->Next != nullptr)
    {
        list = list->Next;
        if (tMaxEl < *(list->Data))
        {
            tMaxEl = *(list->Data);
        }
    }
    cout << "Максимальный элемент списка: " <<tMaxEl << endl;
};

template<typename T>
inline void SortList(List<T>* list) //Сортировка списка на увелечение
{
    while (list->Before != nullptr) list = list->Before;

    List<T>* ptrStart = list;
    List<T>* ptrFirst = list;
    List<T>* ptrSec = list;

    bool bSorted = true;

    while (bSorted)
    {
        bSorted = false;
        ptrFirst = ptrStart;

        while (ptrFirst->Next != nullptr)
        {
            ptrSec = ptrFirst->Next;

            if (*(ptrFirst->Data) > *(ptrSec->Data))
            {
                swap(ptrFirst, ptrSec);
                bSorted = true;
            }
            ptrFirst = ptrFirst->Next;
        }
    }
};

template<typename T>
void ControlList(List<T>* list)
{
    int iChoice = -1;

    while (true)
    {
        cout << "Введите число от 0 до 13 для выбора действий со списком:\n 1.Добавить в конец списка\n 2.Добавить в начало списка\n 3.Убрать с конца списка\n 4.Убрать с начала списка\n 5.Вставить элемент в список\n 6.Поменять два элемента местами\n 7.Заполнить весь список одним значением\n 8.Очистить список от значений\n 9.Вывод размера списка\n 10.Найти элемент в списке\n 11.Минимальный элемент списка\n 12.Максимальный элемент списка\n 13.Сортировка списка от меньшего к большему\n 0.Выход\n" << endl;

        cin >> iChoice;

        system("cls");

        switch (iChoice)
        {
        case 1:
        {
            T tInput;
            cout << "Введите элемент для добавления в конец списка: ";
            cin >> tInput;
            Push_back(tInput, list);
            break;
        }
        case 2:
        {
            T tInput;
            cout << "Введите элемент для добавления в начало списка: ";
            cin >> tInput;
            Push_front(tInput, list);
            break;
        }
        case  3:
        {
            Pop_back(list);
            break;
        }
        case  4:
        {
            Pop_front(list);
            break;
        }
        case  5:
        {
            T tInput;
            int iElementAfter;
            
            cout << "Введите новый элемент, который хотите вставить: " << endl;
            cin >> tInput;

            cout << "Введите номер элемента, после которого хотите вставить элимент: " << endl;
            cin >> iElementAfter;
            
            CheckInputPosition(iElementAfter, list);

            List<T>* ptrElementAfter = FindPtrElement(iElementAfter, list);

            emplace(tInput, ptrElementAfter);
            break;
        }
        case  6:
        {
            int iInput1;
            int iInput2;
            
            cout << "Введите два порядковых номера элементов, которые хотите поменять местами" << endl;

            cin >> iInput1;
            cin >> iInput2;

            CheckInputPosition(iInput1, list);
            CheckInputPosition(iInput2, list);

            swap(iInput1, iInput2, list);
            break;
        }
        case  7:
        {
            T tInput;

            cout << "Введите элемент, которым хотите заполнить список" << endl;
            cin >> tInput;
            
            fill(tInput, list);
            break;
        }
        case  8:
        {
            clear(list);
            break;
        }
        case  9:
        {
            cout << "Количество элементов в списке: " << sizeList(list) << endl;
            break;
        }
        case  10:
        {
            T tInput;
            cin >> tInput;
            FindElement(tInput, list);
            break;
        }
        case  11:
        {
            MinEl(list);
            break;
        }
        case  12:
        {
            MaxEl(list);
            break;
        }
        case  13:
        {
            SortList(list);
            break;
        }
        case  0: 
        {
            return;
        }
        default:
            cout << "Неверное значение! Выберите другое число." << endl;
            break;
        }
        Output(list);
        system("pause");
        system("cls");
    }
}
template<typename T>
void CheckInputPosition( int& iInputPosition, List<T>* list)
{
    while (true)
    {
        if (iInputPosition > sizeList(list) || iInputPosition < 0)
        {
            cout << "Неверный номер элемента!\n Введите номер элемента, после которого хотите вставить новый элемент: " << endl;
            cin >> iInputPosition;
            system("cls");
        }
        else
        {
            break;
        }
    }
}
;