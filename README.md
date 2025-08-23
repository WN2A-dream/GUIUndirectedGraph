# GUI Undirected Graph Editor

軽量な無向グラフエディターです。Dear ImGui + GLFW + OpenGLを使用して実装されています。

## 機能

- ノードの作成・編集・削除
- エッジの作成・削除（ドラッグ&ドロップ）
- ノードに任意のkey-valueペア情報を追加
- JSON形式でのグラフの保存・読み込み
- 直感的なGUI操作

## 操作方法

### ノード操作
- **右クリック（空のエリア）**: 新しいノードを作成
- **右クリック（ノード上）**: ノードを編集・削除
- **ドラッグ&ドロップ**: ノード間をドラッグしてエッジを作成

### ファイル操作
- **Ctrl+S**: グラフを保存
- **File > Load**: グラフを読み込み
- **File > Clear**: グラフをクリア

### ノード情報
- ラベル: 必須入力
- 情報: key-valueペアを自由に追加可能

## ビルド方法

### 前提条件
- CMake 3.16以上
- C++17対応コンパイラ
- Git

### ビルド手順

1. **依存関係のセットアップ**（初回のみ）:
   ```powershell
   # プロジェクトディレクトリで実行
   cd libs
   git clone https://github.com/glfw/glfw.git
   git clone https://github.com/ocornut/imgui.git
   mkdir nlohmann
   cd nlohmann
   Invoke-WebRequest -Uri "https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp" -OutFile "json.hpp"
   ```

2. **CMake設定**:
   ```powershell
   cmake -S . -B build
   ```

3. **ビルド**:
   ```powershell
   cmake --build build --config Debug
   ```

4. **実行**:
   ```powershell
   .\build\Debug\GUIUndirectedGraph.exe
   ```

### VS Codeでの開発

1. **CMake Tools拡張**をインストール
2. **Ctrl+Shift+P** → **CMake: Configure**
3. **F5**でデバッグ実行

## JSON形式

保存されるグラフのJSON形式：

```json
{
  "nodes": [
    {
      "id": 1,
      "label": "A",
      "info": {
        "key1": "value1",
        "key2": "value2"
      }
    }
  ],
  "edges": [
    {
      "from": 1,
      "to": 2
    }
  ]
}
```

## 技術仕様

- **GUI**: Dear ImGui (immediate mode)
- **ウィンドウ**: GLFW
- **レンダリング**: OpenGL 3.3
- **JSON**: nlohmann/json
- **ビルド**: CMake
- **言語**: C++17

## 制限事項

- ループエッジは作成できません
- 同じノード間のエッジは1つのみ
- ノードの位置情報は保存されません（レイアウトは自動生成）
