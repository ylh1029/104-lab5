#include <vector>
#include <algorithm>
#include <stdexcept>
#include <iostream>

#define LEFT_CHILD_IDX(parent_idx) (size_t(parent_idx*2)+1)
#define RIGHT_CHILD_IDX(parent_idx) (size_t(parent_idx*2)+2)

template <typename T>
class MaxHeap {
private:
    std::vector<T> data;
public:
    void push(const T& item);
    // Removes the largest element in the heap
    void pop();
    // Returns the largest element in the heap (but does not remove it)
    T const& top() const;
    std::size_t size() const;
    void print(int) const;
};

template <typename T>
void MaxHeap<T>::push(const T& item) {
    data.push_back(item);
    std::size_t index = data.size() - 1;
    while (index != 0) {
        std::size_t parent_index = (index - 1) / 2;
        T& current = data[index];
        T& parent = data[parent_index];
        if (current <= parent) {
            break;
        }
        std::swap(current, parent);
        index = parent_index;
    }
}

template <typename T>
void MaxHeap<T>::pop() {
    if (data.empty()) {
        throw std::out_of_range("heap is empty");
    }

    if(data.size() == 1){
        data.pop_back();
    }

    else{
        data[0] = data[data.size()-1];
        data.pop_back();
        int currIndex = 0;

        // print(currIndex);

        // std::cout << "START WHILE LOOP" << std::endl;
        while(RIGHT_CHILD_IDX(currIndex) < data.size()){
            // std::cout << "NEW ITERATION" << std::endl;
            T& leftChild = data[LEFT_CHILD_IDX(currIndex)];
            T& rightChild = data[RIGHT_CHILD_IDX(currIndex)];


            // std:: cout << "Current: " << data[currIndex] << std::endl;
            // std:: cout << "Left child: " << data[LEFT_CHILD_IDX(currIndex)] << std::endl;
            // std:: cout << "Right child: " << data[RIGHT_CHILD_IDX(currIndex)] << std::endl;

            if(leftChild < rightChild && rightChild > data[currIndex]){
                // std::cout << "Swapping " << data[RIGHT_CHILD_IDX(currIndex)] << " and " << data[currIndex] << std::endl;
                std::swap(data[RIGHT_CHILD_IDX(currIndex)], data[currIndex]);
                currIndex = RIGHT_CHILD_IDX(currIndex);
            }

            else if(rightChild < leftChild && leftChild > data[currIndex]){
                // std::cout << "Swapping " << data[LEFT_CHILD_IDX(currIndex)] << " and " << data[currIndex] << std::endl;
                std::swap(data[LEFT_CHILD_IDX(currIndex)], data[currIndex]);
                currIndex = LEFT_CHILD_IDX(currIndex);
            }

            else if(rightChild > data[currIndex]){
                // std::cout << "Swapping " << data[RIGHT_CHILD_IDX(currIndex)] << " and " << data[currIndex] << std::endl;
                std::swap(data[RIGHT_CHILD_IDX(currIndex)], data[currIndex]);
                currIndex = RIGHT_CHILD_IDX(currIndex);
            }

            else{
                break;
            }

            // std::cout << std::boolalpha << (RIGHT_CHILD_IDX(currIndex) < data.size()) << std::endl;
            // print(currIndex);
        }

        // std::cout << "LEFT WHILTE LOOP" << std::endl;
        if(LEFT_CHILD_IDX(currIndex) < data.size() && data[LEFT_CHILD_IDX(currIndex)] > data[currIndex]){
            std::swap(data[currIndex], data[LEFT_CHILD_IDX(currIndex)]);
        }
    }
}

template <typename T>
T const& MaxHeap<T>::top() const {
    if (data.empty()) {
        throw std::out_of_range("heap is empty");
    }
    return data[0];
}

template <typename T>
std::size_t MaxHeap<T>::size() const {
    return data.size();
}

template <typename T>
void MaxHeap<T>::print(int currIndex) const{
    std::cout << "We are currently at:: " << currIndex << std::endl;
    std::cout << "Size of the data:: " << data.size() << std::endl;
    typename std::vector<T>::const_iterator it = data.begin();
    for(; it != data.end(); ++it){
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}