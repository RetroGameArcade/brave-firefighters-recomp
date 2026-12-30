Brave Firefighters Recomp 0.1.0-test（PC 版，測試版）
========================================

這是把 Sega Hikaru《Brave Firefighters》以 recompilation 方式移植到 PC 的非官方專案，
引擎 fork 自 Pocket_lucho 的 Planet Harriers Recomp（GPL v2，見 LICENSE）。
與 SEGA 無關。本包不含任何遊戲 ROM/BIOS，請自備。
對應原始碼（corresponding source）為同版本
BraveFirefighters-Recomp-0.1.0-test-source.tar.gz（GPL v2）。

使用方式
--------
1. 把你的 braveff.zip 放進 roms\ 資料夾。若是 split set，再把 hikaru.zip 放同一資料夾。
2. 直接執行 BraveFirefighters-Recomp.exe（直譯器模式，可先確認能否開窗進標題畫面）。
   Windows SmartScreen 可能攔截未簽章程式：點「更多資訊」→「仍要執行」。
3. 確認能跑後，執行 BUILD_GAME.bat 產生加速模組 bff_game.dll
   （首次會下載約 180MB 的 llvm-mingw 編譯器，需網路；之後重跑免下載）。
   完成後再執行 exe 即為 AOT 加速模式。bff_game.dll 由你的 ROM 產生，請勿散布。

操作（1P）
----------
- 滑鼠：水槍瞄準（絕對座標）；左鍵=WATER（噴水）、右鍵=FOG（水霧）、中鍵=START
- 準星移到畫面外（黑邊）= OUT OF SCREEN
- 水霧（fog stream）：WATER 與 FOG 要同時按住（例如滑鼠左右鍵同時按），單按 FOG 不是水霧。
- 水壓回復：放開 WATER 即可回復水壓；一直噴到水量耗盡會顯示 TURN THE HOSE OFF。
- 鍵盤：方向鍵瞄準、Z=WATER、X=FOG、C=OUT OF SCREEN、1=START、5=投幣、F2=TEST、F1=SERVICE
- 手把：左搖桿瞄準、RT/A=WATER、LT/B=FOG、LB/Y=OUT OF SCREEN、Start=START、Back（放開）=投幣
  噴嘴震動會傳到手把震動。

系統需求
--------
- 64-bit Windows 10/11、支援 Vulkan 1.1 的顯示驅動。
- builder 首次下載 llvm-mingw 約 180MB（解壓後更大），需網路與磁碟空間。

已知問題（測試版）
------------------
- 聲音與 gameplay 場景已修好（本機 headless 驗證）。
- 火焰紋理塗抹（pt13）已修復：wrap/mirror 軸向定義改正＋半透明
  深度排序（headless 驗證，title 畫面不變）。橘霧與轉場黑幀為
  原作表現，不是 bug。
- 關卡覆蓋（headless 腳本驗證，全程使用 continue）：
  Scene 1 全段正常噴射清完至 Results；Scene 2 正常清至 DANGER
  救援段自然進入，但該路線 gauge 未歸零、未轉場（另一路線曾
  正常清 DANGER 並自然轉入 Scene 3）；Scene 3 前段正常清，
  門口 DANGER 救援 33b/33c 清零但未轉場；SCENE 3 CLEARED
  結局/staff roll/NAME ENTRY 為輔助跳段覆蓋，非正常清關。
  無 continue 清關未達成。未覆蓋處會走直譯器（較慢但可玩）。
- Scene 2 後段濃煙/DANGER 先前偏暗已判定為研究副本舊 touch budget
  artifact；主線預設停用該 guard，等價對照下 DANGER 房間/火焰正常、
  濃煙橘霧大幅減少（焦黑紋理為原作設定）。實機對照未驗證。
- Windows / Vega 8 實機尚未驗證：Vulkan 初始化、速度、滑鼠手感都需實測回報。
- builder 若中途被中斷（Ctrl+C/關窗），請刪除 builder\gen、builder\obj、
  builder\work 後再重跑；這些目錄含由你的 ROM 產生的資料，請勿散布。
- 2P：第二支手把，或鍵盤 D/G/R/F 瞄準、A=WATER、S=FOG、Q=OUT OF SCREEN、2=START、6=投幣。

請把整個資料夾放在可寫入的短英文路徑（例如 C:\Games\BraveFirefighters-Recomp），
不要放在 Program Files。
