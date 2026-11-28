#include <iostream>

class DynamicArray {
private:
    int* data;
    int arraySize;
    int arrayCapacity;

    void grow() {
        int newCapacity = arrayCapacity * 2;
        int* newData = new int[newCapacity];
        for (int i = 0; i < arraySize; ++i) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        arrayCapacity = newCapacity;
    }

public:
    DynamicArray() : data(new int[4]), arraySize(0), arrayCapacity(4) {}

    ~DynamicArray() { delete[] data; }

    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    int size() const { return arraySize; }

    int get(int index) const {
        if (index < 0 || index >= arraySize) {
            std::cout << "Index out of range: " << index << '\n';
            return -1;
        }
        return data[index];
    }

    void pushBack(int value) {
        if (arraySize == arrayCapacity) {
            grow();
        }
        data[arraySize++] = value;
    }

    void insertAt(int index, int value) {
        if (index < 0 || index > arraySize) {
            std::cout << "Insert index out of range: " << index << '\n';
            return;
        }
        if (arraySize == arrayCapacity) {
            grow();
        }
        for (int i = arraySize; i > index; --i) {
            data[i] = data[i - 1];
        }
        data[index] = value;
        ++arraySize;
    }

    void removeAt(int index) {
        if (index < 0 || index >= arraySize) {
            std::cout << "Remove index out of range: " << index << '\n';
            return;
        }
        for (int i = index; i < arraySize - 1; ++i) {
            data[i] = data[i + 1];
        }
        --arraySize;
    }

    int linearSearch(int value) const {
        for (int i = 0; i < arraySize; ++i) {
            if (data[i] == value) {
                return i;
            }
        }
        return -1;
    }

    int binarySearch(int value) const {
        int left = 0;
        int right = arraySize - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (data[mid] == value) {
                return mid;
            }
            if (data[mid] < value) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return -1;
    }

    void sort() {
        for (int i = 0; i < arraySize - 1; ++i) {
            for (int j = 0; j < arraySize - i - 1; ++j) {
                if (data[j] > data[j + 1]) {
                    int temp = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = temp;
                }
            }
        }
    }

    void print() const {
        std::cout << "[";
        for (int i = 0; i < arraySize; ++i) {
            std::cout << data[i];
            if (i + 1 < arraySize) {
                std::cout << ", ";
            }
        }
        std::cout << "]\n";
    }
};

int main() {
    DynamicArray arr;
    arr.pushBack(30);
    arr.pushBack(10);
    arr.pushBack(20);
    arr.pushBack(40);
    std::cout << "Initial: ";
    arr.print();

    arr.insertAt(1, 15);
    std::cout << "After insert 15 at index 1: ";
    arr.print();

    arr.removeAt(0);
    std::cout << "After remove at index 0: ";
    arr.print();

    std::cout << "Linear search for 20: index " << arr.linearSearch(20) << '\n';
    std::cout << "Linear search for 99: index " << arr.linearSearch(99) << '\n';

    arr.sort();
    std::cout << "After sort: ";
    arr.print();
    std::cout << "Binary search for 20: index " << arr.binarySearch(20) << '\n';
    std::cout << "Binary search for 99: index " << arr.binarySearch(99) << '\n';
    std::cout << "Size: " << arr.size() << '\n';
    return 0;
}
