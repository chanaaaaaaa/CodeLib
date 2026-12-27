while True:
    line = input()
    if line == 'END':break
    ans = ""
    al = set()
    for i in range(26):
        al.add(chr(i + 65))
    a , b = 0 , 0
    for i in range(len(line)):
        if line[i] == '-' or line[i] == '_':continue
        elif line[i] in al:
            ans += line[i]
            a += 1
        else:
            ans += line[i]
            b += 1
    print(ans , f"letters={a}" , f"digits={b}")
