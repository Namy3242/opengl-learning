# OpenGL 固定パイプライン学習プロジェクト

このプロジェクトは、OpenGL固定パイプラインを使用して段階的に3Dグラフィックスを学習するためのものです。

## 学習段階

1. ✅ **点（Point）**
2. ✅ **線（Line）**
3. ✅ **面（Polygon）** ← 現在のステップ
4. 立体（3D Objects）
5. ライティング（Lighting）

## 現在の実装：点、線、面の描画

### OpenGL固定パイプラインとは

OpenGL固定パイプラインは、OpenGLの古いバージョン（主にOpenGL 2.1以前）で使用されていた描画手法です。現代的なシェーダーベースの描画と比較して、以下の特徴があります：

- **簡単な学習曲線**: 複雑なシェーダーコードを書く必要がない
- **直感的なAPI**: `glBegin()`と`glEnd()`で囲んで頂点を指定するだけ
- **教育目的に最適**: 3Dグラフィックスの基本概念を理解しやすい

### 点と線の描画について

#### 座標系

OpenGLでは正規化デバイス座標（NDC: Normalized Device Coordinates）を使用します：
- X軸: -1.0（左）〜 1.0（右）
- Y軸: -1.0（下）〜 1.0（上）
- Z軸: -1.0（手前）〜 1.0（奥）

#### 1. 点の描画（GL_POINTS）

点は3Dグラフィックスの最も基本的な要素です。

```cpp
glBegin(GL_POINTS);
glColor3f(1.0f, 0.0f, 0.0f);  // 赤色
glVertex3f(0.0f, 0.0f, 0.0f); // 中央
glEnd();
```

#### 2. 線の描画

OpenGLでは3種類の線描画プリミティブがあります：

##### GL_LINES - 独立した線分
各頂点ペアが独立した線分を形成します。

```cpp
glBegin(GL_LINES);
glVertex3f(-0.5f, 0.0f, 0.0f); // 線の開始点
glVertex3f(0.5f, 0.0f, 0.0f);  // 線の終了点
glEnd();
```

##### GL_LINE_STRIP - 連続する線分
頂点が連続して接続された線分を形成します。

```cpp
glBegin(GL_LINE_STRIP);
glVertex3f(-0.5f, -0.5f, 0.0f); // 1番目の点
glVertex3f(0.0f, 0.5f, 0.0f);   // 2番目の点
glVertex3f(0.5f, -0.5f, 0.0f);  // 3番目の点
glEnd();
```

##### GL_LINE_LOOP - 閉じた線分
GL_LINE_STRIPと同様ですが、最後の頂点と最初の頂点が自動的に接続されます。

```cpp
glBegin(GL_LINE_LOOP);
glVertex3f(-0.5f, 0.5f, 0.0f);  // 1番目の点
glVertex3f(0.5f, 0.5f, 0.0f);   // 2番目の点
glVertex3f(0.0f, -0.5f, 0.0f);  // 3番目の点
// 自動的に1番目の点と接続される
glEnd();
```

#### 3. 面（ポリゴン）の描画

OpenGLでは5種類のポリゴン描画プリミティブがあります：

##### GL_TRIANGLES - 独立した三角形
各3つの頂点が独立した三角形を形成します。3Dグラフィックスの基本要素です。

```cpp
glBegin(GL_TRIANGLES);
glColor3f(1.0f, 0.0f, 0.0f);  // 赤
glVertex3f(0.0f, 0.5f, 0.0f);   // 上
glVertex3f(-0.5f, -0.5f, 0.0f); // 左下
glVertex3f(0.5f, -0.5f, 0.0f);  // 右下
glEnd();
```

##### GL_TRIANGLE_STRIP - 三角形ストリップ
頂点が連続して接続された三角形を効率的に描画します。

```cpp
glBegin(GL_TRIANGLE_STRIP);
// 最初の三角形: v0, v1, v2
// 次の三角形: v1, v2, v3 (v1とv2を共有)
glVertex3f(-0.5f, 0.5f, 0.0f);   // v0
glVertex3f(-0.5f, -0.5f, 0.0f);  // v1
glVertex3f(0.0f, 0.5f, 0.0f);    // v2
glVertex3f(0.0f, -0.5f, 0.0f);   // v3
glEnd();
```

##### GL_TRIANGLE_FAN - 三角形ファン
中央の頂点を共有して放射状に広がる三角形を描画します。

```cpp
glBegin(GL_TRIANGLE_FAN);
glVertex3f(0.0f, 0.0f, 0.0f);    // 中央点（すべての三角形で共有）
glVertex3f(0.5f, 0.0f, 0.0f);    // 1番目の外周点
glVertex3f(0.0f, 0.5f, 0.0f);    // 2番目の外周点
glVertex3f(-0.5f, 0.0f, 0.0f);   // 3番目の外周点
glEnd();
```

##### GL_QUADS - 四角形
各4つの頂点が四角形を形成します。

```cpp
glBegin(GL_QUADS);
glColor3f(1.0f, 0.0f, 0.0f);  // 赤（左上）
glVertex3f(-0.5f, 0.5f, 0.0f);
glColor3f(0.0f, 1.0f, 0.0f);  // 緑（右上）
glVertex3f(0.5f, 0.5f, 0.0f);
glColor3f(0.0f, 0.0f, 1.0f);  // 青（右下）
glVertex3f(0.5f, -0.5f, 0.0f);
glColor3f(1.0f, 1.0f, 0.0f);  // 黄（左下）
glVertex3f(-0.5f, -0.5f, 0.0f);
glEnd();
```

##### GL_POLYGON - 任意のポリゴン
任意の数の頂点で凸多角形を描画します。

```cpp
glBegin(GL_POLYGON);
// 五角形の例
for (int i = 0; i < 5; i++) {
    float angle = 2.0f * PI * i / 5;
    glVertex3f(0.5f * cos(angle), 0.5f * sin(angle), 0.0f);
}
glEnd();
```

#### 重要な関数の説明

- `glBegin(primitive)`: 描画プリミティブを指定
- `glColor3f(r, g, b)`: 色を指定（0.0〜1.0の範囲）
- `glVertex3f(x, y, z)`: 3D座標を指定
- `glPointSize(size)`: 点のサイズ（ピクセル単位）
- `glLineWidth(width)`: 線の太さ（ピクセル単位）
- `glPolygonMode(face, mode)`: ポリゴンの描画モード（GL_FILL or GL_LINE）
- `glEnable(GL_CULL_FACE)`: 背面カリングの有効化
- `glCullFace(mode)`: カリングする面の指定（GL_BACK or GL_FRONT）
- `glFrontFace(orientation)`: 正面の向きを指定（GL_CCW or GL_CW）
- `glEnd()`: 描画モードを終了

### インタラクティブ操作

プログラム実行中に以下のキーで描画モードを切り替えできます：

#### 基本の描画モード
- **1キー**: 点描画モード（GL_POINTS）
- **2キー**: 線描画モード（GL_LINES）
- **3キー**: 線ストリップモード（GL_LINE_STRIP）
- **4キー**: 線ループモード（GL_LINE_LOOP）

#### ポリゴン描画モード
- **5キー**: 三角形モード（GL_TRIANGLES）
- **6キー**: 三角形ストリップモード（GL_TRIANGLE_STRIP）
- **7キー**: 三角形ファンモード（GL_TRIANGLE_FAN）
- **8キー**: 四角形モード（GL_QUADS）
- **9キー**: ポリゴンモード（GL_POLYGON）

#### 描画オプション
- **Wキー**: ワイヤーフレームモードの切り替え
- **Cキー**: 背面カリングの切り替え
- **ESCキー**: プログラム終了

## 環境設定

### 必要なライブラリ

1. **GLFW** - ウィンドウ管理とイベント処理
2. **GLEW** - OpenGL拡張機能の管理
3. **OpenGL** - グラフィックスAPI（Windows標準）

### ライブラリのダウンロードとセットアップ

#### 1. GLFWのダウンロード

1. [GLFW公式サイト](https://www.glfw.org/download.html)から Windows pre-compiled binaries をダウンロード
2. ダウンロードしたzipファイルを展開
3. プロジェクトフォルダに `lib/glfw/` ディレクトリを作成
4. 以下のファイルをコピー：
   - `include/` フォルダ全体 → `lib/glfw/include/`
   - `lib-vc2022/` フォルダ全体 → `lib/glfw/lib-vc2022/`

#### 2. GLEWのダウンロード

1. [GLEW公式サイト](http://glew.sourceforge.net/)から Windows 32-bit and 64-bit をダウンロード
2. ダウンロードしたzipファイルを展開
3. プロジェクトフォルダに `lib/glew/` ディレクトリを作成
4. 以下のファイルをコピー：
   - `include/` フォルダ全体 → `lib/glew/include/`
   - `lib/` フォルダ全体 → `lib/glew/lib/`
   - `bin/` フォルダ内の `.dll` ファイル → 実行ファイルと同じディレクトリ

### プロジェクト構造

```
opengl-learning/
├── opengl-learning.sln          # Visual Studioソリューションファイル
├── opengl-learning/
│   ├── main.cpp                 # メインソースコード
│   ├── opengl-learning.vcxproj  # プロジェクトファイル
│   └── lib/                     # ライブラリフォルダ
│       ├── glfw/
│       │   ├── include/         # GLFWヘッダーファイル
│       │   └── lib-vc2022/      # GLFWライブラリファイル
│       └── glew/
│           ├── include/         # GLEWヘッダーファイル
│           ├── lib/             # GLEWライブラリファイル
│           └── bin/             # GLEW DLLファイル
└── README.md                    # このファイル
```

### ビルド方法

1. Visual Studio 2022で `opengl-learning.sln` を開く
2. ソリューション構成を「Debug」または「Release」に設定
3. プラットフォームを「x64」に設定（推奨）
4. ビルド → ソリューションのビルド（F7）

### 実行方法

1. ビルドが成功したら F5 キーで実行
2. 800x600のウィンドウが開き、デフォルトで点が表示される
3. 数字キーで描画モードを切り替え：
   - **1**: 5つの異なる色の点
   - **2**: 赤い水平線、緑い垂直線、青い対角線
   - **3**: オレンジ系の色でジグザグ線
   - **4**: レインボーカラーの五角形（線）
   - **5**: 3つのグラデーション三角形
   - **6**: レインボーの三角形ストリップ
   - **7**: 放射状の円形三角形ファン
   - **8**: グラデーション四角形とダイヤモンド
   - **9**: レインボーカラーの八角形
4. **W**キーでワイヤーフレーム表示切り替え
5. **C**キーで背面カリング切り替え
6. ESCキーで終了

## トラブルシューティング

### ビルドエラーが発生する場合

1. **ライブラリパスの確認**: プロジェクトプロパティでライブラリのパスが正しく設定されているか確認
2. **プラットフォームの一致**: プロジェクトとライブラリが同じアーキテクチャ（x64またはx86）になっているか確認
3. **DLLファイル**: GLEW DLLが実行ファイルと同じディレクトリにあるか確認

### 実行時エラーが発生する場合

1. **OpenGLドライバ**: グラフィックドライバが最新になっているか確認
2. **DLLの不足**: 必要なDLLファイル（glew32.dll等）が不足していないか確認

## 学習のポイント

### 固定パイプラインの理解

1. **即座モード**: `glBegin()`と`glEnd()`で囲んで頂点を定義
2. **状態マシン**: OpenGLは状態を保持し、設定が次の描画まで継続
3. **座標変換**: 3D座標から2Dスクリーン座標への変換は自動的に行われる

### 次のステップへの準備

点、線、面の描画を理解したら、次は立体（3Dオブジェクト）の描画に進みます：
- **3D変換**: 平行移動、回転、スケーリング
- **投影変換**: 透視投影と平行投影
- **ビュー変換**: カメラの位置と向きの制御
- **基本的な3D形状**: 立方体、球体、円柱
- **深度バッファリング**: Z座標による前後関係の処理

## 技術情報

- **OpenGLバージョン**: 2.1（固定パイプライン対応）
- **開発環境**: Visual Studio 2022
- **対象プラットフォーム**: Windows 10/11
- **言語**: C++

---

このプロジェクトは、OpenGLの基礎を段階的に学習するために作成されています。質問や問題がある場合は、各段階のコードとコメントを参照してください。