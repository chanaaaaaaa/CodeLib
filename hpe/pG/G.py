while True:
    try:
        n = int(input())
    except EOFError:break
    arr = []
    for i in range(n):
        line = input()
        a , b = line.split('-')
        a = int(a[1:])
        b = int(b[1:])
        arr.append([a , b , line])
    arr = sorted(arr)
    for a , b , c in arr:
        print(c)