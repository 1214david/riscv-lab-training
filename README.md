# 本週工作報告

- 姓名：黃昭維
- 本週目標：完成 CentOS SSH 連線、Git SSH Key 設定與 sum_bench.c 編譯與組語觀察

## 心得
- 透過 SSH Key 從系上工作站連線 GitHub，不用每次輸入帳密或 Token，版本控制與後續專題開發都更順手。

---

## 1. 系統與版本控制題：Linux Terminal Git 初體驗（含 SSH Key）

### 1) 預測結果（Prediction）
- 設定 Ed25519 SSH 金鑰並加入 GitHub 後，從 CentOS 工作站執行 `ssh -T git@github.com` 與 `git push` 時可直接透過金鑰驗證，不需要每次輸入密碼或 Token。

### 2) 實測截圖與輸出（Evidence）
![第一題 SSH 與 git log 驗證截圖](%E8%9E%A2%E5%B9%95%E6%93%B7%E5%8F%96%E7%95%AB%E9%9D%A2%202026-12-30%20205211.png)
- GitHub Repo 連結：`https://github.com/1214david/riscv-lab-training`
- 已完成兩次 `README.md` 的 commit 與 push，並使用 `git diff` 檢視修改差異、`git log --oneline` 確認提交紀錄。
- 終端機截圖已留存 `ssh -T git@github.com` 與 `git log --oneline` 驗證畫面。

### 3) 觀察與學習心得（Reflection）
- 透過終端機搭配 `git status`、`git diff` 與 `git log --oneline` 追蹤每次修改，能清楚掌握工作區與歷史紀錄的差異，有助於後續專題與實驗室協作。

---

## 2. 程式題：C pointer、編譯器優化與組語觀察（sum_bench.c）

### 1) 預測結果（Prediction）
- 在 `-O0` 無優化下，每次迴圈都直接存取記憶體與變數，指標遞增（`*p++`）可能比索引位址計算（`arr[i]`）略快或相近，但整體都會比 `-O2` 慢許多。
- 開啟 `-O2` 後，編譯器會進行暫存器配置與迴圈優化（如向量化或展開），因此 `index` 與 `pointer` 的執行時間都會大幅縮短且彼此差距縮小；「指標一定比陣列索引快」在有編譯器優化時不一定成立。

### 2) 實測截圖與輸出（Evidence）
![-O0 與 -O2 實測截圖](w1_sum_bench/%E8%9E%A2%E5%B9%95%E6%93%B7%E5%8F%96%E7%95%AB%E9%9D%A2%202026-12-30%20202253.png)
- 實測輸出（`N = 50000000`）：
  - `./bench_O0`：`index sum: 2475133561, time: 0.247593 s`、`pointer sum: 2475133561, time: 0.181886 s`
  - `./bench_O2`：`index sum: 2475133561, time: 0.045973 s`、`pointer sum: 2475133561, time: 0.045678 s`
- 組語檔大小：`sum_bench_O0.s`（4.6K） vs `sum_bench_O2.s`（3.4K）。
- 核心加總迴圈組語片段（5～10 行）：
  - `-O0` 片段：
```asm
	movq	%rsp, %rbp
	movq	%rdi, %rax
	movq	%rsi, %r8
	movq	%rax, %rsi
	movq	%rdx, %rdi
	movq	%r8, %rdi
	movq	%rsi, -16(%rbp)
	movq	%rdi, -8(%rbp)
```
  - `-O2` 片段：
```asm
	je	.L4
	leaq	(%rdi,%rsi,4), %rcx
	movslq	(%rdi), %rdx
	addq	$4, %rdi
	addq	%rdx, %rax
	cmpq	%rcx, %rdi
	jne	.L3
	leaq	(%rdi,%rsi,4), %rcx
```

### 3) 觀察與學習心得（Reflection）
- `-O0` 下 `pointer`（0.181886 s）快於 `index`（0.247593 s），但 `-O2` 下兩者都降到約 0.046 s 左右，效能幾乎一致。
- 透過 `gcc -S` 對照組合語言與執行時間，能更具體理解 C 程式碼經過編譯器優化後如何轉換成底層機器指令，也提醒自己在做效能評估時務必印出計算結果，避免迴圈被優化掉而失真。
