#include "stones.h"
#include "max_heap.h"

int lastStoneWeight(std::vector<int>& stones) {
    MaxHeap<int> heap;
    std::vector<int>::iterator it = stones.begin();    
    for(; it != stones.end(); ++it){
        heap.push(*it);
    }
    if(heap.size() == 0){
        return 0;
    }

    while(heap.size() > 1){
        int largest = heap.top();
        heap.pop();
        int second_largest = heap.top();
        heap.pop();
        if(largest != second_largest){
            heap.push(largest-second_largest);
        }

        else{
            heap.push(0);
        }
    }

    int winner = heap.top();
    
    return winner;
}
