#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <chrono>
using namespace std;
using namespace chrono;

int found = 0;
int found2 = 0;

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        swap(arr[i], arr[minIndex]);
    }
}
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

void gnomeSort(int arr[], int n) {
    int index = 0;
    while (index < n) {
        if (index == 0 || arr[index] >= arr[index - 1]) {
            index++;
        }
        else {
            swap(arr[index], arr[index - 1]);
            index--;
        }
    }
}

void quicksort(int arr[], int begin, int end) {

    if (begin >= end) return;
    int left = begin;
    int right = end;
    int mid = arr[(left + right) / 2];
    while (left <= right) {
        while (arr[left] < mid) left++;
        while (arr[right] > mid) right--;
        if (left <= right) {
            swap(arr[left], arr[right]);
            left++;
            right--;
        }
    }
    if (begin < right) quicksort(arr, begin, right);
    if (left < end) quicksort(arr, left, end);
}

int binarySearch(int arr[], int value, int start, int end) {
    while (end >= start) {
        int mid = start + (end - start) / 2;
        if (arr[mid] == value) {
            return mid;
        }
        if (arr[mid] > value) {
            end = mid - 1;
        }
        else {
            start = mid + 1;
        }
    }
    return -1;
}
int linearSearch(int arr[], int size, int value) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == value) {
            return i;
        }
    }
    return -1;
}

void findMode(int arr[], int n) {
    auto start = steady_clock::now();
    int tempArr[100];
    for (int i = 0; i < n; i++) {
        tempArr[i] = arr[i];
    }
    sort(tempArr, tempArr + n);
    int topCount = 0;
    int nowCount = 1;
    for (int i = 1; i < n; i++) {
        if (tempArr[i] == tempArr[i - 1]) {
            nowCount++;
        }
        else {
            if (nowCount > topCount) topCount = nowCount;
            nowCount = 1;
        }
    }
    if (nowCount > topCount) topCount = nowCount;
    cout << "Мода массива: ";
    if (topCount == 1) {
        cout << "Моды нет" << endl;
    }
    else {
        nowCount = 1;
        for (int i = 1; i <= n; i++) {
            if (i < n && tempArr[i] == tempArr[i - 1]) {
                nowCount++;
            }
            else {
                if (nowCount == topCount) {
                    cout << tempArr[i - 1] << " ";
                }
                nowCount = 1;
            }
        }
        cout << endl << "Количество повторений: " << topCount << endl;
    }

    auto end = steady_clock::now();
    auto time = duration_cast<nanoseconds>(end - start);
    cout << "Время поиска: " << time.count() << "нс" << endl;
}
int main()
{
    setlocale(LC_ALL, "rus");
    const int n = 100;
    int randomDigits[n];
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        randomDigits[i] = -99 + rand() % 199;
    }

    int arr5[n];
    for (int i = 0; i < n; i++) arr5[i] = randomDigits[i];
    quicksort(arr5, 0, n - 1);

    int choice;
    char repeat;

    do {
        cout << "=== МЕНЮ ===" << endl;
        cout << "1. Показать исходный массив" << endl;
        cout << "2. Время сортировок" << endl;
        cout << "3. Макс/мин элементы" << endl;
        cout << "4. Среднее значение" << endl;
        cout << "5. Элементы меньше числа" << endl;
        cout << "6. Элементы больше числа" << endl;
        cout << "7. Поиск числа" << endl;
        cout << "8. Обмен элементов" << endl;
        cout << "9. Показать отсорт. массив" << endl;
        cout << "10. Найти моду" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            cout << "Исходный массив:" << endl;
            for (int i = 0; i < n; i++) {
                cout << randomDigits[i] << " ";
                if ((i + 1) % 10 == 0) cout << endl;
            }
            break;
        }

        case 2: {
            int arr1[n], arr2[n], arr3[n], arr4[n];
            for (int i = 0; i < n; i++) arr1[i] = randomDigits[i];
            for (int i = 0; i < n; i++) arr2[i] = randomDigits[i];
            for (int i = 0; i < n; i++) arr3[i] = randomDigits[i];
            for (int i = 0; i < n; i++) arr4[i] = randomDigits[i];

            auto start1 = steady_clock::now();
            bubbleSort(arr1, n);
            auto end1 = steady_clock::now();
            auto time_bubble = duration_cast<microseconds>(end1 - start1);

            auto start2 = steady_clock::now();
            selectionSort(arr2, n);
            auto end2 = steady_clock::now();
            auto time_selection = duration_cast<microseconds>(end2 - start2);

            auto start3 = steady_clock::now();
            insertionSort(arr3, n);
            auto end3 = steady_clock::now();
            auto time_insertion = duration_cast<microseconds>(end3 - start3);

            auto start4 = steady_clock::now();
            gnomeSort(arr4, n);
            auto end4 = steady_clock::now();
            auto time_gnome = duration_cast<microseconds>(end4 - start4);

            auto start5 = steady_clock::now();
            quicksort(arr5, 0, n - 1);
            auto end5 = steady_clock::now();
            auto time_quick = duration_cast<microseconds>(end5 - start5);

            cout << "Пузырьковая: " << time_bubble.count() << "мкс" << endl;
            cout << "Выбором: " << time_selection.count() << "мкс" << endl;
            cout << "Вставками: " << time_insertion.count() << "мкс" << endl;
            cout << "Гномья: " << time_gnome.count() << "мкс" << endl;
            cout << "Быстрая: " << time_quick.count() << "мкс" << endl;
            break;
        }

        case 3: {
            auto start_unsorted = steady_clock::now();
            int minUnsorted = randomDigits[0];
            int maxUnsorted = randomDigits[0];
            for (int i = 1; i < n; i++) {
                if (randomDigits[i] < minUnsorted) minUnsorted = randomDigits[i];
                if (randomDigits[i] > maxUnsorted) maxUnsorted = randomDigits[i];
            }
            auto end_unsorted = steady_clock::now();
            auto time_unsorted = duration_cast<nanoseconds>(end_unsorted - start_unsorted);
            cout << "Неотсортированный массив:" << endl;
            cout << "Максимальное значение: " << maxUnsorted << endl;
            cout << "Минимальное значение: " << minUnsorted << endl;
            cout << "Время, потраченное на процедуру: " << time_unsorted.count() << "нс" << endl;

            auto start_sorted = steady_clock::now();
            int minSorted = arr5[0];
            int maxSorted = arr5[0];
            for (int i = 0; i < n; i++) {
                if (arr5[i] < minSorted) minSorted = arr5[i];
                if (arr5[i] > maxSorted) maxSorted = arr5[i];
            }
            auto end_sorted = steady_clock::now();
            auto time_sorted = duration_cast<nanoseconds>(end_sorted - start_sorted);
            cout << "Отсортированный массив:" << endl;
            cout << "Максимальное значение: " << maxSorted << endl;
            cout << "Минимальное значение: " << minSorted << endl;
            cout << "Время, потраченное на процедуру: " << time_sorted.count() << "нс" << endl;
            break;
        }

        case 4: {
            int minUnsorted = randomDigits[0];
            int maxUnsorted = randomDigits[0];
            for (int i = 1; i < n; i++) {
                if (randomDigits[i] < minUnsorted) minUnsorted = randomDigits[i];
                if (randomDigits[i] > maxUnsorted) maxUnsorted = randomDigits[i];
            }
            int minSorted = arr5[0];
            int maxSorted = arr5[0];
            for (int i = 0; i < n; i++) {
                if (arr5[i] < minSorted) minSorted = arr5[i];
                if (arr5[i] > maxSorted) maxSorted = arr5[i];
            }

            float midValueUnsorted = (minUnsorted + maxUnsorted) / 2;
            float midValueSorted = (minSorted + maxSorted) / 2;
            cout << "Среднее значение максимального и минимального значений неотсортированного массива: " << midValueUnsorted << endl;
            cout << "Среднее значение максимального и минимального значений отсортированного массива: " << midValueSorted << endl;

            auto start_array = steady_clock::now();
            for (int i = 0; i < n; i++) {
                if (arr5[i] == midValueSorted || arr5[i] == midValueUnsorted) {
                    cout << "Индекс: " << i << endl;
                }
            }
            auto end_array = steady_clock::now();
            auto time_array = duration_cast<nanoseconds>(end_array - start_array);
            cout << "Время, потраченное на процедуру: " << time_array.count() << "нс" << endl;
            break;
        }

        case 5: {
            found = 0;
            int request;
            cout << "Введите число, с помощью которого вы получите количество элементов меньше своего: ";
            cin >> request;
            for (int i = 0; i < n; i++) {
                if (arr5[i] < request) {
                    found++;
                }
            }
            cout << "Количество элементов: " << found << endl;
            break;
        }
        case 6: {
            found2 = 0;
            int request2;
            cout << "Введите число, с помощью которого вы получите количество элементов больше своего: ";
            cin >> request2;
            for (int i = 0; i < n; i++) {
                if (arr5[i] > request2) {
                    found2++;
                }
            }
            cout << "Количество элементов: " << found2 << endl;
            break;
        }

        case 7: {
            int searchValue;
            cout << "Введите число для поиска: ";
            cin >> searchValue;

            auto startLinear = steady_clock::now();
            int linearResult = linearSearch(arr5, n, searchValue);
            auto endLinear = steady_clock::now();
            auto timeLinear = duration_cast<nanoseconds>(endLinear - startLinear);

            auto startBinary = steady_clock::now();
            int binaryResult = binarySearch(arr5, searchValue, 0, n - 1);
            auto endBinary = steady_clock::now();
            auto timeBinary = duration_cast<nanoseconds>(endBinary - startBinary);

            if (linearResult != -1) {
                cout << "Число " << searchValue << " найдено. Индекс: " << linearResult << endl;
            }
            else {
                cout << "Число " << searchValue << " не найдено." << endl;
            }

            cout << "Время, отведенное для проведения линейного поиска: " << timeLinear.count() << "нс" << endl;
            cout << "Время, отведенное для проведения бинарного поиска: " << timeBinary.count() << "нс" << endl;
            break;
        }

        case 8: {
            int firstIndex, secondIndex;
            cout << "Введите индекс, который хотите заменить: ";
            cin >> firstIndex;
            cout << "Введите индекс, на который хотите заменить: ";
            cin >> secondIndex;

            if (firstIndex >= 0 && firstIndex < n && secondIndex >= 0 && secondIndex < n) {
                auto startSwap = steady_clock::now();
                swap(arr5[firstIndex], arr5[secondIndex]);
                auto endSwap = steady_clock::now();
                auto timeSwap = duration_cast<nanoseconds>(endSwap - startSwap);
                cout << "Время обмена: " << timeSwap.count() << "нс" << endl;
            }
            else {
                cout << "Ошибка индексов!" << endl;
            }
            break;
        }

        case 9: {
            cout << "Отсортированный массив:" << endl;
            for (int i = 0; i < n; i++) {
                cout << arr5[i] << " ";
                if ((i + 1) % 10 == 0) cout << endl;
            }
            break;
        }

        case 10: {
            int choice10;
            cout << "1. Мода исходного массива" << endl;
            cout << "2. Мода отсортированного массива" << endl;
            cout << "Выберите: ";
            cin >> choice10;

            if (choice10 == 1) {
                findMode(randomDigits, n);
            }
            else if (choice10 == 2) {
                findMode(arr5, n);
            }
            else {
                cout << "Неверный выбор!" << endl;
            }
            break;
        }
        case 0:
            cout << "Выход" << endl;
            break;
        default:
            cout << "Неверный выбор!" << endl;
        }
        if (choice != 0) {
            cout << "\nВернуться в меню? (y/n): ";
            cin >> repeat;
        }
    } while (choice != 0 && (repeat == 'y' || repeat == 'Y'));
    return 0;
}