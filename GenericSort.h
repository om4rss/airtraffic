#ifndef GENERICSORT_H
#define GENERICSORT_H

template<class T>
void genericSort(T arr[], int n, bool (*less)(const T&, const T&)) {
    for (int i = 0; i < n - 1; i++) {
        int bestIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (less(arr[j], arr[bestIndex])) {
                bestIndex = j;
            }
        }
        if (bestIndex != i) {
            T temp = arr[i];
            arr[i] = arr[bestIndex];
            arr[bestIndex] = temp;
        }
    }
}

#endif
