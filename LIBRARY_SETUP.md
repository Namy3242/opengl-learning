# ライブラリセットアップガイド

このドキュメントは、OpenGL固定パイプライン学習プロジェクトに必要なライブラリのセットアップ手順を詳しく説明します。

## 必要なライブラリ

1. **GLFW 3.3.8以降** - ウィンドウ管理とイベント処理
2. **GLEW 2.1.0以降** - OpenGL拡張機能管理

## 詳細なセットアップ手順

### Step 1: GLFWのダウンロードとセットアップ

#### 1.1 ダウンロード
- [GLFW Downloads](https://www.glfw.org/download.html)にアクセス
- **Windows pre-compiled binaries**をクリック
- `glfw-3.3.8.bin.WIN64.zip`（または最新版）をダウンロード

#### 1.2 展開とコピー
```
1. ダウンロードしたzipファイルを展開
2. プロジェクトフォルダに以下のディレクトリを作成：
   opengl-learning/opengl-learning/lib/glfw/

3. 以下のフォルダをコピー：
   glfw-3.3.8.bin.WIN64/include/ → lib/glfw/include/
   glfw-3.3.8.bin.WIN64/lib-vc2022/ → lib/glfw/lib-vc2022/
```

### Step 2: GLEWのダウンロードとセットアップ

#### 2.1 ダウンロード
- [GLEW Downloads](http://glew.sourceforge.net/)にアクセス
- **Binaries**セクションから**Windows 32-bit and 64-bit**をクリック
- `glew-2.1.0-win32.zip`（または最新版）をダウンロード

#### 2.2 展開とコピー
```
1. ダウンロードしたzipファイルを展開
2. プロジェクトフォルダに以下のディレクトリを作成：
   opengl-learning/opengl-learning/lib/glew/

3. 以下のフォルダをコピー：
   glew-2.1.0/include/ → lib/glew/include/
   glew-2.1.0/lib/ → lib/glew/lib/
   glew-2.1.0/bin/ → lib/glew/bin/
```

#### 2.3 DLLファイルのコピー
実行時に必要なDLLファイルを適切な場所にコピーします：

**Debugビルドの場合：**
```
lib/glew/bin/Release/x64/glew32.dll → Debug/glew32.dll
```

**Releaseビルドの場合：**
```
lib/glew/bin/Release/x64/glew32.dll → Release/glew32.dll
```

### Step 3: 最終的なディレクトリ構造

セットアップ完了後のディレクトリ構造：

```
opengl-learning/
├── .gitignore
├── README.md
├── LIBRARY_SETUP.md
├── opengl-learning.sln
└── opengl-learning/
    ├── main.cpp
    ├── opengl-learning.vcxproj
    └── lib/
        ├── glfw/
        │   ├── include/
        │   │   └── GLFW/
        │   │       ├── glfw3.h
        │   │       └── glfw3native.h
        │   └── lib-vc2022/
        │       ├── glfw3.lib
        │       ├── glfw3dll.lib
        │       └── glfw3.dll
        └── glew/
            ├── include/
            │   └── GL/
            │       ├── glew.h
            │       ├── glxew.h
            │       └── wglew.h
            ├── lib/
            │   └── Release/
            │       ├── Win32/
            │       │   ├── glew32.lib
            │       │   └── glew32s.lib
            │       └── x64/
            │           ├── glew32.lib
            │           └── glew32s.lib
            └── bin/
                └── Release/
                    ├── Win32/
                    │   └── glew32.dll
                    └── x64/
                        └── glew32.dll
```

## ビルド手順

### 1. Visual Studioでプロジェクトを開く
```
opengl-learning.sln をダブルクリック
```

### 2. ビルド構成の設定
- **ソリューション構成**: Debug または Release
- **ソリューションプラットフォーム**: x64（推奨）

### 3. ビルド実行
- メニューから「ビルド」→「ソリューションのビルド」
- または F7 キーを押す

### 4. 実行
- F5キーまたは「デバッグ」→「デバッグ開始」

## トラブルシューティング

### ビルドエラーの対処

#### エラー: "fatal error C1083: インクルード ファイルを開けません: 'GLFW/glfw3.h'"
**原因**: GLFWのインクルードパスが正しく設定されていない  
**対処**: lib/glfw/include/ フォルダが正しい場所にあるか確認

#### エラー: "error LNK2019: 未解決の外部シンボル"
**原因**: ライブラリファイルが見つからない  
**対処**: 
1. lib/glfw/lib-vc2022/ と lib/glew/lib/Release/x64/ フォルダが存在するか確認
2. プロジェクトのプラットフォーム（x64/x86）とライブラリが一致しているか確認

#### エラー: "プログラムを開始できません。glew32.dllがありません"
**原因**: 実行時にDLLファイルが見つからない  
**対処**: lib/glew/bin/Release/x64/glew32.dll を実行ファイルと同じフォルダにコピー

### 実行時問題の対処

#### 黒いウィンドウしか表示されない
**原因**: OpenGLドライバが古い可能性  
**対処**: グラフィックドライバを最新版に更新

#### ウィンドウが作成されない
**原因**: GLFWの初期化エラー  
**対処**: 
1. コンソール出力でエラーメッセージを確認
2. 管理者権限で実行してみる

## 動作確認

プロジェクトが正常にビルド・実行されると：

1. 800x600ピクセルのウィンドウが開く
2. ウィンドウタイトル: "OpenGL Fixed Pipeline - Point Rendering"
3. 黒い背景に3つの点が表示される：
   - 中央に赤い点
   - 右上に緑の点
   - 左下に青い点
4. ESCキーでプログラムが終了

## 次のステップ

点の描画が成功したら、次は線の描画に進むことができます。このセットアップは後続のすべての段階で使用されます。