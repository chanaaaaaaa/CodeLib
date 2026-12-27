from heapq import *

idx = {}
now = 0
arr = [[0 , 23] , [24 , 51] , [52 , 70] , [71 , 93] , [94 , 114]]
count = 0
for i in range(1 , 25):
    if i < 10:
        idx["BR"+'0'+str(i)] = now
        now += 1
        continue
    idx["BR"+str(i)] = now
    now += 1
for i in range(1 , 29):
    if i < 10:
        idx["R"+'0'+str(i)] = now
        now += 1
        continue
    idx["R"+str(i)] = now
    now += 1
for i in range(1 , 20):
    if i < 10:
        idx["G"+'0'+str(i)] = now
        now += 1
        continue
    idx["G"+str(i)] = now
    now += 1
for i in range(1 , 24):
    if i < 10:
        idx["BL"+'0'+str(i)] = now
        now += 1
        continue
    idx["BL"+str(i)] = now
    now += 1
for i in range(1 , 22):
    if i < 10:
        idx["O"+'0'+str(i)] = now
        now += 1
        continue
    idx["O"+str(i)] = now
    now += 1
print(idx)
lines = {}
lines[idx["BL23"]] = idx["BR24"]
lines[idx["BR24"]] = idx["BL23"]
lines[idx["BL11"]] = idx["G12"]
lines[idx["G12"]] = idx["BL11"]

lines[idx["BL12"]] = idx["R10"]
lines[idx["R10"]] = idx["BL12"]
lines[idx["BL14"]] = idx["O07"]
lines[idx["O07"]] = idx["BL14"]
lines[idx["BL15"]] = idx["BR10"]
lines[idx["BR10"]] = idx["BL15"]

lines[idx["G09"]] = idx["O05"]
lines[idx["O05"]] = idx["G09"]

lines[idx["G10"]] = idx["R08"]
lines[idx["R08"]] = idx["G10"]

lines[idx["G14"]] = idx["R11"]
lines[idx["R11"]] = idx["G14"]

lines[idx["G15"]] = idx["O06"]
lines[idx["O06"]] = idx["G15"]

lines[idx["G16"]] = idx["BR11"]
lines[idx["BR11"]] = idx["G16"]

lines[idx["R05"]] = idx["BR09"]
lines[idx["BR09"]] = idx["R05"]

lines[idx["R07"]] = idx["O06"]
lines[idx["O06"]] = idx["R07"]

lines[idx["R13"]] = idx["O11"]
lines[idx["O11"]] = idx["R13"]

def cal(lines , start , n , m , now):
    
    dis = [1 << 32]*now
    dis[start] = 0
    q = []
    heappush(q , [0 , start])
    if start in lines:
        heappush(q , [0 , lines[start]])
        dis[lines[start]] = 0
    while q:
        count , u = heappop(q)
        if count != dis[u]:continue
        for a , b in arr:
            if u == a or u == b:
                break
        
        



while True:
    try:
        n , m = map(int , input().split())
        start = idx[input()]
    except EOFError:break
    cal(lines , start , n , m , now)