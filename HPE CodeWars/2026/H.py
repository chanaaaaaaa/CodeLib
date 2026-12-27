while True:
    try:
        m , n = map(int , input().split())
        arr = {}
        for i in range(m):
            a , b = input().split()
            if a not in arr:
                arr[a] = 0
            if b == "ERROR":
                arr[a] += 1
    except EOFError:break
    arr = sorted(arr.items() , key = lambda x : (-x[1] , x[0]))
    for i in range(n):
        print(arr[i][0] , arr[i][1])