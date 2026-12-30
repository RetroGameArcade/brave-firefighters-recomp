# Brave Firefighters Recomp

把 Sega Hikaru 大型機台《Brave Firefighters》（1999）以靜態重新編譯
（static recompilation）方式移植到 PC 的非官方專案。遊戲 SH-4 程式碼被
翻譯成原生 PC 程式碼執行，Hikaru 硬體（GPU、AICA 音效、JVS 輸入）由
軟體模擬——不是模擬器，也不是原始碼移植。

引擎 fork 自 Pocket_lucho 的 Planet Harriers Recomp（GPL v2，見
`LICENSE` 與 `CHANGES.md`）。與 SEGA 無關，非官方粉絲專案。

**本專案不含任何遊戲 ROM/BIOS，也不含由 ROM 產生的程式碼。**
你必須自備 MAME romset `braveff.zip`（split set 另需 `hikaru.zip`），
加速模組由 builder 在你的電腦上從你的 ROM 產生，請勿散布該模組。

![標題畫面](screenshots/title.png)
![遊戲畫面](screenshots/gameplay.png)
![三語設定頁面](screenshots/settings-zh.png)

## 系統需求

- 64-bit Windows 10/11，或 Linux x86_64（glibc 2.38+，需系統 SDL2）
- 支援 Vulkan 1.1 的顯示驅動
- builder 首次執行會下載約 180MB 的 llvm-mingw 編譯器（Windows），需網路

## 安裝（Windows）

1. 從 Releases 下載 Windows 包，解壓到可寫入的短英文路徑
   （例如 `C:\Games\BraveFirefighters-Recomp`，不要放 Program Files）。
2. 把你的 `braveff.zip` 放進 `roms\` 資料夾；split set 再放 `hikaru.zip`。
3. 執行 `BraveFirefighters-Recomp.exe`（直譯器模式，先確認能進標題畫面）。
   SmartScreen 可能攔截未簽章程式：「更多資訊」→「仍要執行」。
4. 執行 `BUILD_GAME.bat` 產生加速模組 `bff_game.dll`（首次下載編譯器）。
   之後再執行 exe 即為 AOT 加速模式，gameplay 約 60fps。

Linux：解壓後放 ROM 到 `roms/`，執行 `./build_game.sh` 產生
`libbff_game.so`，再執行 `BraveFirefighters.sh`。

從原始碼建置見 `BUILDING.md`。

## 操作

1P：

- 滑鼠：水槍瞄準（絕對座標）；左鍵 = WATER（噴水）、右鍵 = FOG（水霧）、
  中鍵 = START；準星移到畫面外（黑邊）= OUT OF SCREEN
- **水霧要 WATER 與 FOG 同時按住**（例如滑鼠左右鍵同時按），單按 FOG 不是水霧
- 放開 WATER 回復水壓；噴到水量耗盡會顯示 TURN THE HOSE OFF
- 鍵盤：方向鍵瞄準、Z = WATER、X = FOG、C = OUT OF SCREEN、
  1 = START、5 = 投幣、F2 = TEST、F1 = SERVICE
- 手把：左搖桿瞄準、RT/A = WATER、LT/B = FOG、LB/Y = OUT OF SCREEN、
  Start = START、Back（放開）= 投幣；噴嘴震動傳到手把震動

2P：第二支手把，或鍵盤 D/G/R/F 瞄準、A = WATER、S = FOG、
Q = OUT OF SCREEN、2 = START、6 = 投幣。

設定選單（Esc/F10）支援滑鼠點選；「系統」頁可切換語言
（自動／繁體中文／日本語／English），全部項目與說明同步翻譯，
選擇存入 `braveff.ini`。Shift+F9 開啟按鍵設定視窗（三語）。

即時存檔：F5 存檔、F9 讀檔（F8 亦可），或暫停選單「遊戲」頁操作；
共 4 格，欄位顯示存檔日期時間。存檔僅適用於本程式版本，
不相容/損壞的存檔會顯示提示，不會當機。

## 已知問題

- 過場（cutscene）fps 可能低於 60 或波動；gameplay 約 60fps。
- 即時存檔欄位只顯示時間，沒有關卡名稱（引擎狀態無法可靠判定關卡）。
- 關卡覆蓋誠實標示：headless 腳本驗證中 Scene 1 全段正常清至 Results；
  Scene 2、Scene 3 大部分段落正常清，部分段落（結局/staff roll/
  NAME ENTRY）為輔助跳段覆蓋，非正常清關；無 continue 清關未達成。
  未覆蓋的程式碼路徑會走直譯器（較慢但可玩）。
- 橘色霧與轉場黑幀是原作表現，不是 bug。
- builder 若中途被中斷，請刪除 `builder\gen`、`builder\obj`、
  `builder\work` 後重跑；這些目錄含由你的 ROM 產生的資料，請勿散布。

## 致謝

- Pocket_lucho：Planet Harriers Recomp 引擎，本專案的 fork 基礎
- Odin（Hikaru 模擬器）：行為對照與驗證參考
- MAME 團隊：romset 定義與硬體文件

## 授權

GPL v2（見 `LICENSE`）。第三方元件授權見 `THIRD-PARTY-NOTICES.txt`。
遊戲本身版權屬 SEGA；本專案不含 ROM/BIOS 或衍生遊戲程式碼，
加速模組由使用者從自備 ROM 在本機產生，請勿散布。

---

## English summary

Unofficial static recompilation of Sega Hikaru's *Brave Firefighters*
(1999) for Windows/Linux, forked from Pocket_lucho's Planet Harriers
Recomp engine (GPL v2). SH-4 game code is translated to native PC code;
Hikaru hardware is software-emulated. No ROM/BIOS or derived game code
is included — supply your own MAME romset `braveff.zip` (plus
`hikaru.zip` for split sets) in `roms/`, run the exe once, then run
`BUILD_GAME.bat` to generate the AOT module locally from your ROM.
Mouse aim, left = WATER, right = FOG (hold both for fog stream),
F5/F9 save/load states, trilingual (Traditional Chinese / Japanese /
English) settings menu. Known issues: cutscene fps may dip below 60;
save slots show timestamps only; some late segments were verified via
assisted-skip coverage rather than normal clears. Not affiliated with
SEGA.

## 日本語概要

Sega Hikaru『Brave Firefighters』(1999) の非公式スタティック
リコンパイル（Windows/Linux）。Pocket_lucho 氏の Planet Harriers
Recomp エンジン（GPL v2）のフォークです。SH-4 のゲームコードを
ネイティブ PC コードに変換し、Hikaru ハードウェアをソフトウェアで
再現します。ROM/BIOS や派生ゲームコードは含まれません。ご自身の
MAME romset `braveff.zip`（split set は `hikaru.zip` も）を `roms/`
に入れ、exe を一度起動してから `BUILD_GAME.bat` で AOT モジュールを
ローカル生成してください。マウス照準、左 = WATER、右 = FOG
（霧は同時押し）、F5/F9 ステートセーブ、繁体字中国語／日本語／
英語の設定メニュー対応。既知の問題：カットシーンの fps 低下、
セーブスロットは時刻のみ表示、一部後半セグメントは補助スキップで
検証。SEGA とは無関係です。
