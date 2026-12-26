/*
Bubble Sort :

Bubble Sort is a sorting algorithm that repeatedly compares adjacent elements and 
swaps them if they are in the wrong order.

In simple words:
Compare neighbors → swap if wrong → repeat.

The largest element gradually moves to the end, like a bubble rising to the top.



j < n - i - 1 because, after every pass, the largest unsorted element reaches its correct position at the end. 
So, we don't need to compare those already-sorted elements again.

*/

// Bubble Sort for Ascending Order  : 

void bubbleSort(int arr[], int n)
{
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            if(arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Bubble Sort for Descending Order  :

void bubbleSort(int arr[], int n)
{
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            if(arr[j] < arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}
/*
Counting Sort : 
Counting Sort is a sorting algorithm that counts how many times each 
value occurs and then uses those counts to place the elements in sorted order.

Suppose:
4  2  2  8  3  3  1

Step 1: Find the largest number
int max = arr[0];

Go through the array and find the biggest value.
Here:
max = 8

Step 2: Create a count array
int count[max + 1] = {0};

Create an array to store how many times each number appears.
Value:  0  1  2  3  4  5  6  7  8
Count:  0  1  2  2  1  0  0  0  1

Step 3: Count each element
count[arr[i]]++;

For every number in the original array, increase its count.
For example:
2 appears → count[2]++
2 appears → count[2]++
3 appears → count[3]++

So:
2 → 2 times
3 → 2 times

Step 4: Go through the count array
for(int i = 0; i <= max; i++)

Here i represents the actual number.
So i goes:
    0 → 1 → 2 → 3 → 4 → ... → 8

Step 5: Put numbers back into the original array
while(count[i] > 0)
{
    arr[k] = i;
    k++;
    count[i]--;
}

If:
count[2] = 2

put 2 into the array twice:
2 2

If:
count[3] = 2

put 3 twice:
3 3

Continue for all numbers.
Final result:
1 2 2 3 3 4 8


*/


void counting_sort(int arr[], int n)
{
    int max = arr[0];

    // Find maximum
    for(int i = 1; i < n; i++)
    {
        if(arr[i] > max)
            max = arr[i];
    }

    // Create count array
    int count[max + 1] = {0};

    // Count each element
    for(int i = 0; i < n; i++)
    {
        count[arr[i]]++;
    }

    // Put elements back in sorted order

    int k = 0; // for traversing the original array from zero

    for(int i = 0; i <= max; i++)
    {
        while(count[i] > 0) // run for number of times each element present in the array
        {
            arr[k] = i; 
            k++;
            count[i]--; 
        }
    }
}

/*
Heap Sort :

Heap Sort is a sorting algorithm that uses a heap data structure to 
repeatedly find the largest or smallest element and place it in its correct position.


2. Simple idea
For ascending order:
        Array
        ↓
        Build Max Heap
        ↓
        Largest element comes to root
        ↓
        Swap root with last element
        ↓
        Reduce heap size
        ↓
        Heapify again
        ↓
        Repeat


3. What is a Max Heap?
A Max Heap follows:
        50
       /  \
     30    40
    / \    /
   10 20  35
The parent is always greater than its children.
So the largest element is always at:
    arr[0]

4. Important formulas
For an element at index i:
Left child  = 2*i + 1
Right child = 2*i + 2
Parent      = (i-1)/2


5. Main steps
Suppose:
5  3  8  4  1
First build a Max Heap:
        8
       / \
      4   5
     / \
    3   1
Array representation:
8  4  5  3  1
Now swap the root with the last element:
1  4  5  3  8
            ↑
          sorted
Heapify the remaining part:
5  4  1  3 | 8
Repeat:
4  3  1 | 5 8
Then:
3  1 | 4 5 8
Finally:
1 3 4 5 8
⭐ Key point
For ascending Heap Sort → use Max Heap
For descending Heap Sort → use Min Heap



Part 1: heapify()
The purpose of heapify() is to make the given subtree a Max Heap.
1. Assume the current element is the largest:
   largest = i;
2. Find its children:
   left = 2*i + 1;
   right = 2*i + 2;
3. Compare the left child with the current largest.
   - If left is bigger → make largest = left.
4. Compare the right child with the current largest.
   - If right is bigger → make largest = right.
5. If the largest element is not the current element:
   - Swap them.
6. The smaller element has now moved down.
   - So call heapify() again on its new position.


Compare children
      ↓
Find largest
      ↓
Swap if needed
      ↓
Heapify the new position


Part 2: Build Max Heap
for(int i = n/2 - 1; i >= 0; i--)
    heapify(arr, n, i);

1. Start from the last non-leaf node.
2. Call heapify() for each node going backwards.
3. Finally, the entire array becomes a Max Heap.
4. Therefore, the largest element is at arr[0].
        Largest
           ↓
         arr[0]

         

Part 3: Sorting
for(int i = n-1; i > 0; i--)

1. The largest element is at arr[0].
2. Swap arr[0] with arr[i].
3. Now the largest element is in its correct final position.
4. Reduce the heap size from n to i.
5. Call heapify(arr, i, 0) to rebuild the Max Heap.
6. Repeat until the array is sorted.
Example:
8 4 5 3 1
↑       ↑
max     last

Swap:

1 4 5 3 8
        ↑
      sorted

Then heapify only:
1 4 5 3   |   8
<--heap--> sorted


*/

void heapify(int arr[], int n, int i)
{
    int largest = i;

    int left = 2 * i + 1; // left child
    int right = 2 * i + 2; // right child

// parent should be greater than both children in max heap

    if(left < n && arr[left] > arr[largest]) 
        largest = left;

    if(right < n && arr[right] > arr[largest])
        largest = right;

// swap(arr[largest] , arr[i] ) if  the parent is less than their child
    if(largest != i)
    {
        int temp = arr[largest];
        arr[largest] = arr[i];
        arr[i] = temp;

        heapify(arr, n, largest); // start from the largest after swapping
    }
}

void heap_sort(int arr[], int n)
{
// elements from n/2 to n are leaf nodes ie.nodes without child.
    // Build Max Heap
    for(int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr, n, i);
    }

    // Move largest element to the end
    for(int i = n - 1; i > 0; i--)
    {
        // swap ( arr[0] , arr[i]) i is the last position and will decrease by one for each iteration.
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;

        heapify(arr, i, 0); // pass i as n as array size to be heapified will decrease after moving front element and last element
    }
}



/*
Ascending (Max Heap)	        Descending (Min Heap)
int largest = i;	        int smallest = i;
arr[left] > arr[largest]	arr[left] < arr[smallest]
arr[right] > arr[largest]	arr[right] < arr[smallest]
if(largest != i)	        if(smallest != i)
heapify(arr, n, largest);	heapify(arr, n, smallest);

All other lines remain exactly the same, including the entire heap_sort() function.

Remember: Just change largest to smallest and > to < in heapify().

*/

/*

Insertion Sort : 
Insertion Sort is a sorting algorithm that builds the sorted array one element at a time by taking each element and 
inserting it into its correct position among the previously sorted elements.
In simple words:
Take one element → find its correct position in the sorted part → insert it there.


Suppose:
int arr[] = {7, 3, 8, 2, 6};
We start from index 1 because index 0 is considered sorted.
i = 1
i = 2
i = 3
i = 4
For every i:
1. Store arr[i] in key.
2. Compare key with elements before it.
3. If the previous element is greater, shift it one position right.
4. Continue until the correct position is found.
5. Insert key.

Insertion Sort in Ascending Order in Iterative approach : 

*/

#include <iostream>
using namespace std;

void insertionSort(int arr[], int n)
{
    for(int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;

        while(j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

int main()
{
    int arr[] = {7, 3, 8, 2, 6};
    int n = 5;

    insertionSort(arr, n);

    for(int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    return 0;
}

/*

Insertion Sort in Descending Order in Iterative approach : 

*/

void insertionSort(int arr[], int n)
{
    for(int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;

        while(j >= 0 && arr[j] < key)
        {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}


/*

Insertion Sort in Ascending Order in Recursive approach : 

*/

void insertionSort(int arr[], int n)
{
    if(n <= 1)
        return;

    insertionSort(arr, n - 1);

    int key = arr[n - 1];
    int j = n - 2;

    while(j >= 0 && arr[j] > key)
    {
        arr[j + 1] = arr[j];
        j--;
    }

    arr[j + 1] = key;
}

/*

Insertion Sort in Descending Order in Recursive approach : 

*/

void insertionSort(int arr[], int n)
{
    if(n <= 1)
        return;

    insertionSort(arr, n - 1);

    int key = arr[n - 1];
    int j = n - 2;

    while(j >= 0 && arr[j] < key)
    {
        arr[j + 1] = arr[j];
        j--;
    }

    arr[j + 1] = key;
}

/*
Merge Sort :
Merge Sort is a divide-and-conquer sorting algorithm that repeatedly divides an array into smaller halves, 
sorts those halves, and then merges the sorted halves to produce the final sorted array.

In simple words:
Divide → Sort → Merge


Merge Sort for Ascending Order :
*/

#include <iostream>
using namespace std;

void merge(int arr[], int low, int mid, int high)
{
    int temp[100];

    int i = low;
    int j = mid + 1;
    int k = low;

    while(i <= mid && j <= high)
    {
        if(arr[i] < arr[j])
        {
            temp[k] = arr[i];
            i++;
        }
        else
        {
            temp[k] = arr[j];
            j++;
        }

        k++;
    }

    while(i <= mid)
    {
        temp[k] = arr[i];
        i++;
        k++;
    }

    while(j <= high)
    {
        temp[k] = arr[j];
        j++;
        k++;
    }

    for(i = low; i <= high; i++)
    {
        arr[i] = temp[i];
    }
}

void mergeSort(int arr[], int low, int high)
{
    if(low >= high)
        return;

    int mid = (low + high) / 2;

    mergeSort(arr, low, mid);

    mergeSort(arr, mid + 1, high);

    merge(arr, low, mid, high);
}

int main()
{
    int arr[] = {38, 12, 27, 43, 9, 31, 18, 25};
    int n = 8;

    mergeSort(arr, 0, n - 1);

    for(int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    return 0;
}

// Merge Sort for Descending Order :

#include <iostream>
using namespace std;

void merge(int arr[], int low, int mid, int high)
{
    int temp[100];

    int i = low;
    int j = mid + 1;
    int k = low;

    while(i <= mid && j <= high)
    {
        if(arr[i] > arr[j]) // only one difference from ascending order
        {
            temp[k] = arr[i];
            i++;
        }
        else
        {
            temp[k] = arr[j];
            j++;
        }

        k++;
    }

    while(i <= mid)
    {
        temp[k] = arr[i];
        i++;
        k++;
    }

    while(j <= high)
    {
        temp[k] = arr[j];
        j++;
        k++;
    }

    for(i = low; i <= high; i++)
    {
        arr[i] = temp[i];
    }
}

void mergeSort(int arr[], int low, int high)
{
    if(low >= high)
        return;

    int mid = (low + high) / 2;

    mergeSort(arr, low, mid);
    mergeSort(arr, mid + 1, high);

    merge(arr, low, mid, high);
}

int main()
{
    int arr[] = {38, 12, 27, 43, 9, 31, 18, 25};
    int n = 8;

    mergeSort(arr, 0, n - 1);

    for(int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    return 0;
}

/*

Quick Sort : 

Based on Divide and conquer.
We are choosing a random element as a pivot element and 
move the elements less than pivot to the left of the pivot and
move the elements greater than pivot to the right of the pivot and


Initial : 
pivot | remaining elements
End of Partition : 
less than pivot | pivot | greater than pivot


pivot = first element

start → move right until arr[start] > pivot
end   → move left until arr[end] <= pivot

swap start and end

when start >= end:
    swap pivot with arr[end]

return end


*/


int partition(int arr[], int low, int high)
{ 
// low and high are the indices of  lowerbound and upperbound elements

    int pivot = arr[low]; // choose first element as pivot element

    int start = low;
    int end = high;

    while(start < end)
    {
        while(start < high && arr[start] <= pivot) // move start forward till the arr[start] < pivot
            start++; // Purpose: Skip elements that are already on the correct side of the pivot.

        while(end > low && arr[end] > pivot)
            end--; // Purpose: Skip elements that are already greater than the pivot and correctly belong on the right side

        if(start < end) // if the arr[start] is greater than pivot and arr[end] is less than pivot, swap arr[start] and arr[end]. 
        {
            int temp = arr[start];
            arr[start] = arr[end];
            arr[end] = temp;
        }
    }
// if start > end , then swap arr[low] and arr[end] and return end (index of the pivot element)
// After the pointers meet:
// - Elements before end are less than or equal to the pivot.
// - Elements from end + 1 onward are greater than the pivot.
// - The pivot is still at arr[low].
 // So we swap the pivot with arr[end].
    
    int temp = arr[low];
    arr[low] = arr[end];
    arr[end] = temp;

    return end; // return the index and not the element
}

void quick_sort(int arr[], int low, int high)
{
    if(low < high)
    {
        int p = partition(arr, low, high);

        quick_sort(arr, low, p - 1);
        quick_sort(arr, p + 1, high);
    }
}

// Call using : 
quick_sort(arr, 0, n - 1);

/*

Selection Sort :

Selection Sort is a sorting algorithm that repeatedly finds the smallest element 
from the unsorted part and places it at the beginning of that part.

In simple words:
Find the smallest → swap it with the first unsorted element → repeat.

Selection Sort in Ascending Order : 

*/
void selectionSort(int arr[], int n)
{
    for(int i = 0; i < n - 1; i++)
    {
        int minIndex = i;

        for(int j = i + 1; j < n; j++)
        {
            if(arr[j] < arr[minIndex])
            {
                minIndex = j;
            }
        }

        int temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

// Selection sort in Descending order : 

void selectionSort(int arr[], int n)
{
    for(int i = 0; i < n - 1; i++)
    {
        int maxIndex = i;

        for(int j = i + 1; j < n; j++)
        {
            if(arr[j] > arr[maxIndex])
            {
                maxIndex = j;
            }
        }

        int temp = arr[i];
        arr[i] = arr[maxIndex];
        arr[maxIndex] = temp;
    }
}
