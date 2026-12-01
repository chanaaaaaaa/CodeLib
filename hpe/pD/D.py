while True:
    try:
        n , k = map(int , input().split())
        arr = list(map(int , input().split())) 
    except EOFError:break
    a , b = 0 , 0
    ans = []
    for i in range(1 , n-1):
        if arr[i] > arr[i-1] and arr[i] > arr[i+1]:
            ans.append(arr[i])
            a += 1
            if arr[i] - max(arr[i-1] , arr[i+1]) >= k:
                b += 1
                
    print(f"Spikes: {a}")
    print(f"Dangerous: {b}")
    if a == 0:print("None")
    else:
        print(' '.join(map(str , ans)))