# Goal is to compare runtime differences in reality.
# Generate Text file with array with 10.000, 100.000
# and 1.000.000 elements, then pass them to the
# different sorting algorithms, then compare runtime
# runtime is being captured in C itself and printed to stdout

import random


def filegen(elements: int, minrange: int, maxrange: int):
    with open("array.txt", "w") as f:
        for i in range(0, elements):
            f.write(str(random.randint(minrange, maxrange)))
            f.write(",")
        #f.write("0")
        print(f"finished writing {elements} elements!")
    f.close()

if __name__ == '__main__':
    print("Amount of elements: ")
    elements = int(input())
    print("Minimum random range: ")
    minrange = int(input())
    print("Maximum random range: ")
    maxrange = int(input())
    
    filegen(elements, minrange, maxrange)
    print("exiting")
            
