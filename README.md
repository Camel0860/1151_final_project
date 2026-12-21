本專案使用 C++17 與 Allegro 5.2。以下以 Windows 64 位元、VS Code 和 PowerShell 為例。

- 安裝 [MinGW-w64](https://www.mingw-w64.org/) 的 64 位元工具鏈，需包含支援 C++17 的 `g++` 和 GNU Make（`mingw32-make.exe` 或 `make.exe`）。
- 從 [Allegro 5 發行頁面](https://github.com/liballeg/allegro5/releases) 下載與編譯器相容的 MinGW 64 位元開發套件，確認包含下表列出的標頭檔和連結庫。專案附的 DLL 只供執行時使用。
- 解壓縮專案，將 `MinGW`、`allegro` 和專案資料夾放在同一層。專案資料夾可以改名。

用 VS Code 開啟專案後，
在 PowerShell 依序執行下列指令。第一行只修改目前終端機的搜尋路徑。若已將 MinGW 加入系統 PATH，可略過第一行。

```powershell
$env:Path = "$(Resolve-Path ..\MinGW\bin);$env:Path"
g++ --version
mingw32-make release
```

若工具鏈提供的是 `make.exe`，請將所有指令中的 `mingw32-make` 換成 `make`。請指定 `release`，直接執行 `make` 會使用預設的 Debug 模式。

編譯成功後，根目錄會產生 `game.exe`，即可在同一個終端機啟動遊戲。