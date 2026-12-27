while True:
    try:
        a , b , c = map(int , input().split())
    except EOFError:break
    print(min(a // 2 , b // 16 , c // 4))