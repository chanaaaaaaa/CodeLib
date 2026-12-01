while True:
    try:
        r , c , t = map(int , input().split())
        arr = []
        for i in range(r):
            arr.append([0]+list(map(int , input().split())))
        arr = [[0]*(c+1)] + arr
        pre1 = [[0]*(c+1) for i in range(r+1)]
        pre2 = [[0]*(c+1) for i in range(r+1)]
        for i in range(1 , r+1):
            for j in range(1 , c+1):
                pre1[i][j] = arr[i][j] + pre1[i][j-1] + pre1[i-1][j] - pre1[i-1][j-1]
                if arr[i][j] >= t:
                    pre2[i][j] = 1
                pre2[i][j] += pre2[i][j-1] + pre2[i-1][j] - pre2[i-1][j-1]
        q = int(input())
        for i in range(q):
            r1 , c1 , r2 , c2 = map(int , input().split())
            total = pre1[r2][c2] - pre1[r1-1][c2] - pre1[r2][c1-1] + pre1[r1-1][c1-1]
            b = pre2[r2][c2] - pre2[r1-1][c2] - pre2[r2][c1-1] + pre2[r1-1][c1-1]
            a = int(total / ((r2-r1+1)*(c2-c1+1)))
            print(a , b)
    except EOFError:break