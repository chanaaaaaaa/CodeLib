#!/usr/bin/env python3
"""把新題解補進 INDEX.md、刪除對應的 .exe，並 commit、push。

流程：
1. 掃描題庫資料夾，找出 INDEX.md 尚未收錄的 .cpp / .py。
2. 依資料夾與題號順序插入 INDEX.md，既有列的結果、來源、日期與備註保持不變。
3. 刪除與題解同名的 .exe（編譯產生的執行檔）。
4. commit 索引與新題解，push 到目前分支的上游。

用法：
    python sync_index.py            # 實際更新、commit、push
    python sync_index.py --dry-run  # 只列出會做的事，不改檔案
    python sync_index.py --no-push  # 更新並 commit，但不 push
"""
import argparse
import datetime
import os
import re
import subprocess
import sys
from urllib.parse import unquote

ROOT = os.path.dirname(os.path.abspath(__file__))
INDEX = os.path.join(ROOT, 'INDEX.md')
JUDGES = ['Zero Judge', 'UVa', 'CSES', 'Luogu', 'LibreOJ', 'AtCoder', 'Codeforces',
          'NTOU', 'NCPC', 'ICPC', 'HPE CodeWars']
SKIP_DIRS = {'.cph', '.git'}
SKIP_FILES = {'test.cpp', 'test.py'}
LINK = re.compile(r'\]\(<([^>]+)>\)')
TITLE = re.compile(r'^\| \[([^\]]+)\]')
TABLE_HEAD = ['', '| 題目 | 結果 | 來源 | 最後更新 | 備註 |', '|---|---|---|---|---|']
TAIPEI = datetime.timezone(datetime.timedelta(hours=8))


def git(*args, check=True):
    result = subprocess.run(['git', '-c', 'core.quotepath=false', *args], cwd=ROOT,
                            check=False, capture_output=True, text=True, encoding='utf-8')
    if check and result.returncode != 0:
        detail = (result.stderr or result.stdout).strip()
        raise SystemExit(f'git {" ".join(args)} 失敗\n{detail}')
    return result


def natural(text):
    return [int(p) if p.isdigit() else p.lower() for p in re.split(r'(\d+)', text)]


def indexed_paths():
    paths = set()
    with open(INDEX, encoding='utf-8') as f:
        for line in f:
            if line.startswith('| ['):
                m = LINK.search(line)
                if m:
                    paths.add(unquote(m.group(1)))
    return paths


def solution_files():
    found = []
    for judge in JUDGES:
        base = os.path.join(ROOT, judge)
        if not os.path.isdir(base):
            continue
        for folder, dirs, files in os.walk(base):
            dirs[:] = [d for d in dirs if d not in SKIP_DIRS and '. hell' not in d and not d.endswith('hell')]
            for name in files:
                if name.endswith(('.cpp', '.py')) and name not in SKIP_FILES:
                    found.append(os.path.relpath(os.path.join(folder, name), ROOT).replace(os.sep, '/'))
    return sorted(found)


def exe_files(paths):
    """新題解對應的 .exe，例如 `1073. Towers.cpp` 對應 `1073. Towers.exe`。"""
    found = []
    for path in paths:
        stem = os.path.splitext(path)[0]
        for candidate in (stem + '.exe', stem + '.EXE'):
            full = os.path.join(ROOT, candidate)
            if os.path.isfile(full):
                found.append(full)
    return found


def link_target(path):
    return path.replace(' ', '%20')


def row_for(path):
    stem = os.path.splitext(os.path.basename(path))[0]
    result = '未解' if '(Unsolved)' in stem else ''
    today = datetime.datetime.now(TAIPEI).date().isoformat()
    return f'| [{stem}](<{link_target(path)}>) | {result} |  | {today} |  |'


def row_title(line):
    m = TITLE.match(line)
    return m.group(1) if m else line


def updated_index(new_files, known):
    with open(INDEX, encoding='utf-8') as f:
        lines = f.read().split('\n')
    head, sections, current = [], [], None
    for line in lines:
        if line.startswith('## '):
            current = [line[3:].strip(), []]
            sections.append(current)
        elif current is None:
            head.append(line)
        else:
            current[1].append(line)
    by_name = {name: body for name, body in sections}

    for path in new_files:
        folder = os.path.dirname(path)
        body = by_name.get(folder)
        if body is None:
            body = list(TABLE_HEAD) + ['']
            by_name[folder] = body
            sections.append([folder, body])
        rows = [i for i, line in enumerate(body) if line.startswith('| [')]
        name = os.path.splitext(os.path.basename(path))[0]
        at = next((i for i in rows if natural(row_title(body[i])) > natural(name)), None)
        if at is None:
            if rows:
                at = rows[-1] + 1
            else:
                at = body.index('|---|---|---|---|---|') + 1
        body.insert(at, row_for(path))

    sections.sort(key=lambda section: section[0].lower())
    out = list(head)
    while out and out[-1] == '':
        out.pop()
    for name, body in sections:
        body = list(body)
        while body and body[-1] == '':
            body.pop()
        out += ['', '', '## ' + name] + body
    text = '\n'.join(out) + '\n'
    kept = set()
    for line in text.split('\n'):
        if line.startswith('| ['):
            m = LINK.search(line)
            if m:
                kept.add(unquote(m.group(1)))
    missing = (known | set(new_files)) - kept
    if missing:
        sample = ', '.join(sorted(missing)[:5])
        raise SystemExit(f'INDEX.md 更新結果缺少題目，已中止，未寫入：{sample}')
    return text


def main():
    ap = argparse.ArgumentParser(description='同步 INDEX.md、刪除對應的 .exe 並 push')
    ap.add_argument('--dry-run', action='store_true', help='只列出會做的事')
    ap.add_argument('--no-push', action='store_true', help='commit 但不 push')
    args = ap.parse_args()

    if not os.path.isfile(INDEX):
        raise SystemExit('找不到 INDEX.md')

    known = indexed_paths()
    new_files = [p for p in solution_files() if p not in known]
    exes = exe_files(new_files)

    print(f'新增題解 {len(new_files)} 個：')
    for path in new_files:
        print('  +', path)
    print(f'待刪除 .exe {len(exes)} 個：')
    for path in exes:
        print('  -', os.path.relpath(path, ROOT))
    if args.dry_run:
        print('dry-run：未修改任何檔案')
        return 0
    if not new_files and not exes:
        print('沒有需要更新的內容')
        return 0

    # 先產生新內容再寫入。open(..., 'w') 會立刻清空檔案，不能在寫入前才讀 INDEX.md。
    new_index = updated_index(new_files, known) if new_files else None
    if new_index is not None:
        with open(INDEX, 'w', encoding='utf-8', newline='\n') as f:
            f.write(new_index)
        print('已更新 INDEX.md')
    for path in exes:
        os.remove(path)
    if exes:
        print(f'已刪除 {len(exes)} 個 .exe')

    git('add', '--', 'INDEX.md', *new_files)
    tracked_exes = []
    for path in exes:
        rel = os.path.relpath(path, ROOT).replace(os.sep, '/')
        if git('ls-files', '--error-unmatch', '--', rel, check=False).returncode == 0:
            tracked_exes.append(rel)
    if tracked_exes:
        git('rm', '-q', '--cached', '--', *tracked_exes)
    if git('diff', '--cached', '--quiet', check=False).returncode == 0:
        print('沒有需要 commit 的變更')
        return 0
    stamp = datetime.datetime.now(TAIPEI).strftime('%Y/%m/%d %H:%M')
    git('commit', '-q', '-m', f'【{stamp}】INDEX - Update ({len(new_files)} new)',
        '--', 'INDEX.md', *new_files, *tracked_exes)
    print('已 commit')
    if args.no_push:
        print('依 --no-push 略過 push')
        return 0
    push = git('push', check=False)
    if push.returncode != 0:
        print((push.stderr or push.stdout).strip(), file=sys.stderr)
        print('push 失敗，commit 已留在本機', file=sys.stderr)
        return 1
    print('已 push 到 GitHub')
    return 0


if __name__ == '__main__':
    sys.exit(main())
