# CodeLib

競程題解與練習紀錄。目錄結構參考 [Moyu0730/CP-Question-Record](https://github.com/Moyu0730/CP-Question-Record)：依線上評測系統或比賽分資料夾，檔名使用官方題號與題名。

## 目錄

| 資料夾 | 內容 | 檔名範例 |
|---|---|---|
| `Zero Judge/` | ZeroJudge | `d275. 11586 - Train Tracks.cpp` |
| `UVa/` | UVa Online Judge | `10038. Jolly Jumpers.cpp` |
| `CSES/` | CSES Problem Set | `1073. Towers.cpp` |
| `Luogu/` | 洛谷 | `P1429. 平面最近点对（加强版）.cpp` |
| `LibreOJ/` | LibreOJ | `2185.【SDOI2015】约数个数和.cpp` |
| `AtCoder/` | AtCoder，每場比賽一個資料夾 | `Beginner Contest 486/A. Phonetic Alphabet.cpp` |
| `Codeforces/` | Codeforces；單題直接放在資料夾下，整場比賽放子資料夾 | `1631C. And Matching.cpp` |
| `NTOU/`、`NCPC/`、`ICPC/`、`HPE CodeWars/` | 校內外實體或線上比賽，以日期或屆次分資料夾 | `NTOU/2025-11-08/A. Traffic Light.cpp` |
| `AlgorithmLib/` | 演算法模板 | |
| `screeps/` | Screeps 腳本 | |

## 檔名規則

- 一題一份程式，放在所屬的評測系統或比賽資料夾。
- 原資料夾沒有標示結果的練習題，檔名不加後綴。
- 比賽題沿用原本資料夾的標記：`_AC` 不加後綴；`_AF`、`AfterContest` 記為賽後 AC；其餘記為 `(Unsolved)`。HPE 的空檔案也記為 `(Unsolved)`。
- 同一題有多份不同的程式時，以括號區分來源，例如 `(day-16)`、`(further, new)`。
- `day-N`、`further` 這類原本的練習日期，保留在 [INDEX.md](INDEX.md) 的「來源」欄。
- 題目 PDF 與程式同名（`A. Traffic Light.pdf`）；測資與筆記以 `.in.txt`、`.note.txt` 接在題名後；NCPC E 的地獄級測資放在 `NCPC/2026 Preliminary/E. hell/`。
- 檔名中 Windows 不允許的字元改用全形：`？ ： ／ ｜`。

## 搬移時修正的標示

這些原檔名或資料夾與程式內容不符，已依官方題名與題目敘述改正，詳見 INDEX.md 的備註欄：

- `code/day-216/AtCoder_abc170_*` 的程式與 ABC 341 的題目相同。
- `code/day-102/UVa_10348.cpp` 與 `ZeroJudge_d762-UVa_10344.cpp` 內容相同，是 ZeroJudge d762。
- `ZeroJudge_d057` 在 ZeroJudge 上對應的是 UVa 11494。
- `contest/AtCoder/AtCoder_abc456/pD_AC` 的內容與 ABC 458 D 相同。
- `contest/Codeforces/1134` 是 Codeforces Round 1134 (Div. 4)，`contest/Codeforces/513` 是 Codeforces Round 513 by Barcelona Bootcamp。
- `contest/AtCoder/AtCoder_abc367 (Other Account)` 是以另一個帳號參賽。

內容完全相同的重複檔案只保留一份，共 37 個。`contest/list.txt` 的內容併入本頁。

## 原本的比賽清單（contest/list.txt）

```
on site:
	CPE
	APCS
	社團期末程式設計競賽
	資訊學院資訊週程式設計競賽

	(確定有獎金)
	跨校聯盟程式設計競賽
	中區大專院校程式設計競賽
online:
	AtCoder -> atcoder.jp
	NTOU -> 海洋大學期中期末程式競賽(校外組)
file_name:
	ContestName_ContestCode_Problems_Grade

	AtCoder競賽 abc469場 問題C Accepted
	Ex: AtCoder_abc469_pC_AC

	NTOU競賽 2025-11-08場 問題E After_Contest
	Ex: NTOU_2025-11-08_pR_AF
```

## 解題數統計

在 repo 根目錄執行 `python3 count_solved.py`，會列出各個 Online Judge 與比賽的解出題數與未解題數。同一題的多份程式只算一題，檔名含 `(Unsolved)` 的不算解出。

## 同步索引

新增題解後，在 repo 根目錄執行：

```bash
python3 sync_index.py --dry-run
python3 sync_index.py
```

腳本會找出 [INDEX.md](INDEX.md) 尚未收錄的 `.cpp` 與 `.py`，依資料夾與題號插入表格，刪除這些新檔案同名的 `.exe`，然後 commit 並 push 到目前分支。既有列的結果、來源、日期與備註不會被改寫。檔名含 `(Unsolved)` 的新列，「結果」記為未解。`--dry-run` 只列出會做的事，`--no-push` 會 commit 但不 push。

目前 `HPE CodeWars/2026/` 的 18 份題解還沒寫進 INDEX.md。第一次執行時會把它們補上。

## 編譯

```bash
g++ -std=c++17 -O2 -o /tmp/sol "CSES/1073. Towers.cpp"
/tmp/sol < input.txt
```
