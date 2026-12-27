#!/usr/bin/env python3
"""統計各個 Online Judge 與比賽的解題數。

規則：
- 只看題庫資料夾裡的 .cpp 與 .py 程式。
- 檔名含 (Unsolved) 的程式不算解出。
- 同一題有多份程式（例如 (day-16)）只算一題，只要其中一份已解出就算解出。
- hell 測資資料夾、.cph 快取、HPE 的 test 程式不列入。
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.abspath(__file__))
JUDGES = ['Zero Judge', 'UVa', 'CSES', 'Luogu', 'LibreOJ', 'AtCoder', 'Codeforces',
          'NTOU', 'NCPC', 'ICPC', 'HPE CodeWars']
SKIP_DIRS = {'.cph', '.git'}
SKIP_FILES = {'test.cpp', 'test.py'}
SUFFIX = re.compile(r' \((Unsolved|day-\d+|further|further, new|contest)\)')


def collect():
    # (judge, 資料夾, 題目) -> 是否已解出
    problems = {}
    for judge in JUDGES:
        base = os.path.join(ROOT, judge)
        if not os.path.isdir(base):
            continue
        for folder, dirs, files in os.walk(base):
            dirs[:] = [d for d in dirs if d not in SKIP_DIRS and not d.endswith('hell') and '. hell' not in d]
            for name in files:
                if not name.endswith(('.cpp', '.py')) or name in SKIP_FILES:
                    continue
                stem = os.path.splitext(name)[0]
                key = (judge, os.path.relpath(folder, ROOT), SUFFIX.sub('', stem))
                problems[key] = problems.get(key, False) or '(Unsolved)' not in stem
    return problems


def main():
    problems = collect()
    width = max(len(j) for j in JUDGES) + 2
    print(f"{'Online Judge':<{width}}{'解出':>6}{'未解':>6}")
    total_solved = total_open = 0
    for judge in JUDGES:
        flags = [ok for (j, _, _), ok in problems.items() if j == judge]
        if not flags:
            continue
        solved = sum(flags)
        opened = len(flags) - solved
        total_solved += solved
        total_open += opened
        print(f'{judge:<{width}}{solved:>6}{opened:>6}')
    print('-' * (width + 12))
    print(f"{'合計':<{width - 2}}{total_solved:>6}{total_open:>6}")
    return 0


if __name__ == '__main__':
    sys.exit(main())
