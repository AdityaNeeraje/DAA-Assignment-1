import sys

def read_and_sort():
    n = int(input().strip())  # Read first number
    m = int(input().strip())  # Read second number
    W = int(input().strip())
    edges = []
    
    for _ in range(m):
        line = list(map(int, input().strip().split()))
        edges.append(line)
    
    # Sort by the third field (index 2)
    edges.sort(key=lambda x: x[2])
    
    # Print sorted edges
    print(n)
    print(m)
    print(W)
    for edge in edges:
        print(" ".join(map(str, edge)))

if __name__ == "__main__":
    read_and_sort()
