# GitHub Copilot Instructions

## 概要

無向グラフを以下の形式で表現したいが、これを手動で書くのは面倒なため、GUIツールを使って効率的に作成したい  
nodesは、idは自動生成、labelは必須入力として、それ以外の値はgui上でkeyとvalueをセットで自由に追加できるようにしたい

```json
{
  "nodes": [
    {"id": 1, "label": "A", "info": {"key1": "value1", "key2": "value2"}},
    {"id": 2, "label": "B", "info": {"key2": "value2"}},
    {"id": 3, "label": "C", "info": {"key3": "value3"}}
  ],
  "edges": [
    {"from": 1, "to": 2},
    {"from": 2, "to": 3},
    {"from": 3, "to": 1}
  ]
}
```

## 要件

- ノードのIDは自動生成されること
- ノードのラベルは必須入力であること
- ノードの情報はGUI上で自由に追加できること
    - 何もないところに右クリックすると新規ノードが生成される
    - 既存のノードを右クリックすると、そのノードの情報を編集できる（削除も同様）
    - ノードを別のノードにドラッグ＆ドロップすることで、エッジを生成できる
    - ノードの位置は保持しない。あくまでつながりのみを表現する
    - ノードの情報はkeyとvalueのセットで追加できること
    - 同じ組み合わせのノード間エッジは複数生成できないこと
    - ループエッジは生成できないこと
- グラフはctrl+SでJSON形式で保存される
- 保存されたJSONは、再度GUIで読み込むことができること
- GUIはポップアップを出さず、画面上で完結すること（ウィンドウ内でポップアップのようなものを出すのは大丈夫）

## ビルド・実行方法

### 初回セットアップ
```powershell
# プロジェクトディレクトリに移動
cd "c:\Users\horin\Documents\vscode-cpp\GUIUndirectedGraph"

# ビルドディレクトリを作成
mkdir build
cd build

# CMakeでプロジェクトを設定
cmake -G "MinGW Makefiles" ..
```

### ビルド
```powershell
# buildディレクトリに移動
cd "c:\Users\horin\Documents\vscode-cpp\GUIUndirectedGraph\build"

# ビルド実行
mingw32-make -j4

# クリーンビルドが必要な場合
mingw32-make clean
mingw32-make -j4
```

### 実行
```powershell
cd "c:\Users\horin\Documents\vscode-cpp\GUIUndirectedGraph"
.\build\GUIUndirectedGraph.exe
```

## 技術仕様

### アーキテクチャ
- **GUI Framework**: Dear ImGui with GLFW and OpenGL 3.0
- **JSON Library**: nlohmann/json for graph serialization
- **Build System**: CMake with MinGW-w64 compiler
- **Animation System**: Custom NodeAnimation structures with chrono-based timing
- **Color Scheme**: Dark theme with light blue base colors and magenta-orange accent colors
- **Fonts**: Consolas primary, with fallback to Courier New Bold and default fonts

### プロジェクト構造
```
src/
├── main.cpp       # アプリケーションエントリーポイント
├── graph.h/cpp    # グラフデータ構造とJSON保存/読み込み
└── gui.h/cpp      # ImGuiベースのユーザーインターフェース

libs/
├── glfw/          # ウィンドウ管理ライブラリ
├── imgui/         # Immediate Mode GUI ライブラリ
└── json/          # JSON処理ライブラリ

build/             # CMakeビルド出力
```

### 主要機能
- ダークテーマUI（薄い青ベース + マゼンタオレンジアクセント）
- ノード作成・編集・削除（右クリックメニュー）
- エッジ作成（ドラッグ&ドロップ）
- JSON形式でのグラフ保存・読み込み
- アニメーション効果（ノード作成時）
- Key-Valueペアでの自由なノード情報追加

