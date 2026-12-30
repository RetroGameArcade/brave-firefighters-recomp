Brave Firefighters Recomp（PC 版，測試版）
========================================

這是把 Sega Hikaru《Brave Firefighters》以 recompilation 方式移植到 PC 的非官方專案，
引擎 fork 自 Pocket_lucho 的 Planet Harriers Recomp（GPL v2，見 LICENSE）。
與 SEGA 無關。本包不含任何遊戲 ROM/BIOS，請自備。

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

已知問題（測試版）
------------------
- 聲音與 gameplay 場景已修好（本機 headless 驗證）；Windows/Vega 8 實機未驗證。
- Windows / Vega 8 實機尚未驗證：Vulkan 初始化、速度、滑鼠手感都需實測回報。
- 2P：第二支手把，或鍵盤 D/G/R/F 瞄準、A=WATER、S=FOG、Q=OUT OF SCREEN、2=START、6=投幣。

請把整個資料夾放在可寫入的短英文路徑（例如 C:\Games\BraveFirefighters-Recomp），
不要放在 Program Files。
