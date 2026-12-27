while True:
    try:
        n = int(input())
        a , b = 0 , 0
        for i in range(n):
            p1 , p2 = map(int , input().split())
            a += p1
            b += p1 / p2
        result = int(input())
    except EOFError:break
    c = a / b
    d = b * result
    e = d - a
    f = e / a * 100
    print(f"TOTAL_INVESTMENT {a:.2f}")
    print(f"TOTAL_UNITS {b:.2f}")
    print(f"AVERAGE_COST {c:.2f}")
    print(f"MARKET_VALUE {d:.2f}")
    print(f"PROFIT_LOSS {e:.2f}")
    print(f"RETURN_RATE {f:.2f}")