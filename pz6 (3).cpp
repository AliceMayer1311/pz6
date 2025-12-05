#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <string>

class DynamicArray {
private:
    int* data;
    int size;

    bool isValidValue(int value) const {
        return (value >= -100 && value <= 100);
    }

    bool isValidIndex(int index) const {
        return (index >= 0 && index < size);
    }

public:

    DynamicArray(int size = 0) : size(size) {
        data = new int[size]();
    }

    ~DynamicArray() {
        delete[] data;
    }

    DynamicArray(const DynamicArray& other) : size(other.size) {
        data = new int[size];
        std::copy(other.data, other.data + size, data);
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new int[size];
            std::copy(other.data, other.data + size, data);
        }
        return *this;
    }


    int getValue(int index) const {
        if (!isValidIndex(index)) {
            throw std::out_of_range("Index out of range. Valid indices: 0 to " +
                std::to_string(size - 1) + ". Got: " +
                std::to_string(index));
        }
        return data[index];
    }


    void setValue(int index, int value) {
        if (!isValidIndex(index)) {
            throw std::out_of_range("Index out of range. Valid indices: 0 to " +
                std::to_string(size - 1) + ". Got: " +
                std::to_string(index));
        }

        if (!isValidValue(value)) {
            throw std::invalid_argument("Value must be between -100 and 100. Got: " +
                std::to_string(value));
        }

        data[index] = value;
    }


    void push(int value) {
        if (!isValidValue(value)) {
            throw std::invalid_argument("Value must be between -100 and 100. Got: " +
                std::to_string(value));
        }

        int* newData = new int[size + 1];

        std::copy(data, data + size, newData);

        newData[size] = value;


        delete[] data;

        data = newData;
        ++size;
    }


    void add(const DynamicArray& other) {
        for (int i = 0; i < size; ++i) {

            int otherValue = (i < other.size) ? other.data[i] : 0;
            data[i] += otherValue;
        }
    }


    void subtract(const DynamicArray& other) {
        for (int i = 0; i < size; ++i) {

            int otherValue = (i < other.size) ? other.data[i] : 0;
            data[i] -= otherValue;
        }
    }

    void print() const {
        std::cout << "[";
        for (int i = 0; i < size; ++i) {
            std::cout << data[i];
            if (i < size - 1) std::cout << ", ";
        }
        std::cout << "]" << std::endl;
    }

    int getSize() const {
        return size;
    }
};

void testExceptions() {
    std::cout << "=== Testing exceptions ===" << std::endl;

    DynamicArray arr(3);

    try {
        arr.setValue(0, 10);
        arr.setValue(1, -50);
        arr.setValue(2, 100);
        std::cout << "Array after setting values: ";
        arr.print();
    }
    catch (const std::exception& e) {
        std::cout << "Unexpected error: " << e.what() << std::endl;
    }

    try {
        std::cout << "\nTrying to access index 10: ";
        arr.getValue(10);
    }
    catch (const std::out_of_range& e) {
        std::cout << "Caught out_of_range exception: " << e.what() << std::endl;
    }

    try {
        std::cout << "\nTrying to set value 150 at index 0: ";
        arr.setValue(0, 150);
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Caught invalid_argument exception: " << e.what() << std::endl;
    }

    try {
        std::cout << "\nTrying to push value -200: ";
        arr.push(-200);
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Caught invalid_argument exception: " << e.what() << std::endl;
    }
}

void testOperations() {
    std::cout << "\n=== Testing array operations ===" << std::endl;

    DynamicArray arrA(4);
    DynamicArray arrB(3);

    for (int i = 0; i < arrA.getSize(); ++i) {
        arrA.setValue(i, (i + 1) * 10); // 10, 20, 30, 40
    }

    for (int i = 0; i < arrB.getSize(); ++i) {
        arrB.setValue(i, (i + 1) * 5); // 5, 10, 15
    }

    std::cout << "Array A: ";
    arrA.print();
    std::cout << "Array B: ";
    arrB.print();

    DynamicArray arrC = arrA;
    arrC.add(arrB);
    std::cout << "Array A + B: ";
    arrC.print();

    arrC = arrA;
    arrC.subtract(arrB);
    std::cout << "Array A - B: ";
    arrC.print();

    std::cout << "\nTesting push operation:" << std::endl;
    arrA.print();
    arrA.push(50);
    std::cout << "After push(50): ";
    arrA.print();

    std::cout << "\nTesting arrays of different sizes:" << std::endl;
    DynamicArray small(2);
    small.setValue(0, 10);
    small.setValue(1, 20);

    DynamicArray large(4);
    large.setValue(0, 1);
    large.setValue(1, 2);
    large.setValue(2, 3);
    large.setValue(3, 4);

    std::cout << "Small array: ";
    small.print();
    std::cout << "Large array: ";
    large.print();

    small.add(large);
    std::cout << "Small + Large (smaller size unchanged): ";
    small.print();
}

int main() {
    std::cout << "===== PZ6: Dynamic Array with Exception Handling =====" << std::endl;

    std::cout << "\n=== Testing constructors ===" << std::endl;

    DynamicArray arr1(5);
    std::cout << "Created array with size 5: ";
    arr1.print();

    for (int i = 0; i < arr1.getSize(); ++i) {
        arr1.setValue(i, i * 20 - 40); // -40, -20, 0, 20, 40
    }
    std::cout << "After filling with values: ";
    arr1.print();

    DynamicArray arr2 = arr1;
    std::cout << "Copied array: ";
    arr2.print();

    DynamicArray arr3(2);
    arr3.setValue(0, 99);
    arr3.setValue(1, -99);
    std::cout << "Array 3 before assignment: ";
    arr3.print();

    arr3 = arr1;
    std::cout << "Array 3 after assignment: ";
    arr3.print();

    testOperations();

    testExceptions();

    std::cout << "\n=== Additional exception tests ===" << std::endl;

    DynamicArray testArr(3);

    try {
        std::cout << "Trying to get value from empty array at index 5: ";
        int value = testArr.getValue(5);
        std::cout << "Got value: " << value << std::endl;
    }
    catch (const std::out_of_range& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }

    try {
        std::cout << "\nTrying to set value 101 (outside range): ";
        testArr.setValue(0, 101);
        std::cout << "Value set successfully" << std::endl;
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }

    try {
        std::cout << "\nTrying to set value -101 (below range): ";
        testArr.setValue(0, -101);
        std::cout << "Value set successfully" << std::endl;
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }

    try {
        std::cout << "\nWorking correctly with array:" << std::endl;
        testArr.setValue(0, 50);
        testArr.setValue(1, -50);
        testArr.setValue(2, 0);

        std::cout << "Array values: ";
        for (int i = 0; i < testArr.getSize(); ++i) {
            std::cout << testArr.getValue(i) << " ";
        }
        std::cout << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Unexpected error: " << e.what() << std::endl;
    }

    std::cout << "\n===== Program completed successfully =====" << std::endl;
    return 0;
}
