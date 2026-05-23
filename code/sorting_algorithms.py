import random
import time
import sys

sys.setrecursionlimit(10**6)

def quick_sort(arr, low, high):
    if low < high:
        pi = partition(arr, low, high)
        quick_sort(arr, low, pi - 1)
        quick_sort(arr, pi + 1, high)

def partition(arr, low, high):
    pivot = arr[high]
    i = low - 1
    for j in range(low, high):
        if arr[j] <= pivot:
            i += 1
            arr[i], arr[j] = arr[j], arr[i]
    arr[i + 1], arr[high] = arr[high], arr[i + 1]
    return i + 1

def merge_sort(arr):
    if len(arr) <= 1:
        return arr
    mid = len(arr) // 2
    left = merge_sort(arr[:mid])
    right = merge_sort(arr[mid:])
    return merge(left, right)

def merge(left, right):
    result = []
    i = j = 0
    while i < len(left) and j < len(right):
        if left[i] <= right[j]:
            result.append(left[i])
            i += 1
        else:
            result.append(right[j])
            j += 1
    result.extend(left[i:])
    result.extend(right[j:])
    return result

def heapify(arr, n, i):
    largest = i
    l = 2 * i + 1
    r = 2 * i + 2

    if l < n and arr[l] > arr[largest]:
        largest = l
    if r < n and arr[r] > arr[largest]:
        largest = r
    if largest != i:
        arr[i], arr[largest] = arr[largest], arr[i]
        heapify(arr, n, largest)

def heap_sort(arr):
    n = len(arr)
    for i in range(n // 2 - 1, -1, -1):
        heapify(arr, n, i)
    for i in range(n - 1, 0, -1):
        arr[i], arr[0] = arr[0], arr[i]
        heapify(arr, i, 0)

def measure_time(sort_func, arr, *args):
    start = time.perf_counter()
    if sort_func.__name__ == 'merge_sort':
        result = sort_func(arr)
    else:
        sort_func(arr, *args)
    end = time.perf_counter()
    return (end - start) * 1000

if __name__ == "__main__":
    sizes = [10000, 50000, 100000, 500000]
    print("Размер,Quick Sort,Merge Sort,Heap Sort")
    
    for size in sizes:
        base_arr = [random.randint(0, 1000000) \
                    for _ in range(size)]
        
        arr1 = base_arr.copy()
        time_quick = measure_time(quick_sort, arr1, 0, \
                                  len(arr1) - 1)
        
        arr2 = base_arr.copy()
        time_merge = measure_time(merge_sort, arr2)
        
        arr3 = base_arr.copy()
        time_heap = measure_time(heap_sort, arr3)
        
        print(f"{size},{time_quick:.2f},\
        {time_merge:.2f},{time_heap:.2f}")