# OpenGL 固定パイプライン学習プロジェクト

このプロジェクトは、OpenGL固定パイプラインを使用して段階的に3Dグラフィックスを学習するためのものです。

## 学習段階

1. ✅ **点（Point）**
2. ✅ **線（Line）**
3. ✅ **面（Polygon）**
4. ✅ **立体（3D Objects）**
5. ✅ **ライティング（Lighting）** ← 現在のステップ

## 現在の実装：点、線、面、3D立体、ライティング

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

#### 4. ライティング（照明）システム

3Dオブジェクトをよりリアルに見せるためには、光の計算が必要です。OpenGL固定パイプラインでは、Phongライティングモデルを使用します。

##### ライティングの基本概念

**光の三要素**

1. **環境光（Ambient Light）**
   - 全方向からの均一な光
   - 影の部分でも完全に真っ暗にならないための基本照明
   ```cpp
   float ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
   glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
   ```

2. **拡散光（Diffuse Light）**
   - 方向性を持つ主要な光源
   - 面の向き（法線）と光源の方向で強度が決まる
   - Lambert's Lawに従う：intensity = max(0, dot(normal, lightDir))
   ```cpp
   float diffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
   glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
   ```

3. **鏡面反射光（Specular Light）**
   - 光沢やハイライトを表現
   - 視点と反射方向の関係で決まる
   - 材質の光沢度（shininess）で制御
   ```cpp
   float specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
   glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
   glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 64.0f);
   ```

##### 光源の種類

**1. 基本ライティング（Basic Lighting）**
- 固定位置の点光源
- 環境光 + 拡散光 + 鏡面反射の組み合わせ

**2. 平行光源（Directional Light）**
- 太陽光のような無限遠からの光
- 方向のみ指定（位置の4番目の要素を0.0に設定）
```cpp
float direction[] = { -1.0f, -1.0f, -0.5f, 0.0f };  // w=0で平行光源
glLightfv(GL_LIGHT0, GL_POSITION, direction);
```

**3. 点光源（Point Light）**
- 特定の位置から全方向に放射する光
- 距離による減衰あり
- アニメーションで光源を動かす例を実装
```cpp
float position[] = { x, y, z, 1.0f };  // w=1.0で点光源
glLightfv(GL_LIGHT0, GL_POSITION, position);
// 減衰の設定
glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 1.0f);
glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.1f);
glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.02f);
```

**4. スポットライト（Spot Light）**
- 懐中電灯のような円錐状の光
- 方向と拡散角を指定
```cpp
float direction[] = { 0.0f, -1.0f, -1.0f };  // 光の方向
glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, direction);
glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 30.0f);    // 30度の円錐
glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, 2.0f);   // 光の減衰指数
```

##### 法線ベクトル（Normal Vectors）

ライティング計算には、各面の向きを表す法線ベクトルが必要です。

**平面の法線**
```cpp
// 立方体の前面（Z正方向）
glNormal3f(0.0f, 0.0f, 1.0f);
glBegin(GL_QUADS);
// 頂点を指定...
```

**球面の法線**
```cpp
// 球面上の点では、中心からその点への単位ベクトルが法線
float nx = x / radius;
float ny = y / radius;  
float nz = z / radius;
glNormal3f(nx, ny, nz);
```

**円柱の法線**
```cpp
// 側面：中心軸からの径方向ベクトル
glNormal3f(cosf(angle), sinf(angle), 0.0f);

// 上面・底面：軸方向
glNormal3f(0.0f, 0.0f, 1.0f);  // 上面
glNormal3f(0.0f, 0.0f, -1.0f); // 底面
```

##### 材質プロパティ

各オブジェクトに異なる材質を設定できます：

```cpp
// プラスチック風
glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 32.0f);

// 金属風  
glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 128.0f);

// 光沢のある材質
glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 256.0f);
```

##### ライティングの有効化

```cpp
glEnable(GL_LIGHTING);        // ライティングシステムを有効化
glEnable(GL_LIGHT0);          // 光源0を有効化
glEnable(GL_COLOR_MATERIAL);  // glColorで材質色を制御
glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
```

#### 5. 3D立体の描画

3Dグラフィックスでは、3D座標空間で立体的な形状を描画します。

##### 3D座標系
- **X軸**: 左(-)から右(+)
- **Y軸**: 下(-)から上(+)
- **Z軸**: 手前(+)から奥(-)

##### 3D変換

**平行移動 (Translation)**
```cpp
glTranslatef(x, y, z); // 物体を(x, y, z)方向に移動
```

**回転 (Rotation)**
```cpp
glRotatef(angle, x, y, z); // (x, y, z)軸周りにangle度回転
```

**スケーリング (Scaling)**
```cpp
glScalef(sx, sy, sz); // X, Y, Z方向にそれぞれ拡大/縮小
```

##### 投影変換

**透視投影 (Perspective Projection)**
現実の視覚と同じで、遠くの物体が小さく見えます。

```cpp
glMatrixMode(GL_PROJECTION);
gluPerspective(45.0f, aspect, 0.1f, 100.0f);
// 45度の視野角、アスペクト比、近平面0.1、遠平面100
```

**平行投影 (Orthographic Projection)**
遠近感がなく、物体の大きさが一定です。

```cpp
glOrtho(-2.0, 2.0, -2.0, 2.0, -10.0, 10.0);
// 左、右、下、上、近、遠の平面を指定
```

##### 3D形状の例

**立方体 (Cube)**
```cpp
// 6つの面をGL_QUADSで描画
glBegin(GL_QUADS);
// 前面
glVertex3f(-1.0f, -1.0f,  1.0f);
glVertex3f( 1.0f, -1.0f,  1.0f);
glVertex3f( 1.0f,  1.0f,  1.0f);
glVertex3f(-1.0f,  1.0f,  1.0f);
// ... 他の5面
glEnd();
```

**球体 (Sphere)**
```cpp
// 緯度と経度で分割してGL_TRIANGLE_STRIPで描画
float x = radius * cos(lat) * cos(lng);
float y = radius * cos(lat) * sin(lng);
float z = radius * sin(lat);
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

#### 3D描画関連関数
- `glMatrixMode(mode)`: 行列モードを指定（GL_PROJECTION or GL_MODELVIEW）
- `glLoadIdentity()`: 単位行列で初期化
- `glTranslatef(x, y, z)`: 平行移動変換
- `glRotatef(angle, x, y, z)`: 回転変換
- `glScalef(sx, sy, sz)`: スケーリング変換
- `glEnable(GL_DEPTH_TEST)`: 深度テストの有効化
- `glClear(GL_DEPTH_BUFFER_BIT)`: 深度バッファのクリア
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

#### 3D立体モード
- **Qキー**: 3D立方体（カラフルな6面体）
- **Eキー**: 3D球体（グラデーション球）
- **Rキー**: 3D円柱（キャップ付き）
- **Tキー**: 3Dトーラス（ドーナツ型）

#### ライティング制御（3Dモード時）
- **Lキー**: ライティングのON/OFF切り替え
- **1キー**: 基本ライティング（固定点光源）
- **2キー**: 平行光源（太陽光風）
- **3キー**: 点光源（アニメーション付き）
- **4キー**: スポットライト（円錐状の光）

#### 描画オプション
- **Wキー**: ワイヤーフレームモードの切り替え
- **Cキー**: 背面カリングの切り替え
- **Aキー**: アニメーション（回転・光源移動）の切り替え
- **+/-キー**: ズームイン/アウト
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
4. 3D立体モードの切り替え：
   - **Q**: カラフルな6面キューブ（回転アニメーション）
   - **E**: グラデーション球体（数学的な経緯度分割）
   - **R**: キャップ付き円柱（上下の蓋あり）
   - **T**: ドーナツ型トーラス（レインボーカラー）
5. **W**キーでワイヤーフレーム表示切り替え
6. **C**キーで背面カリング切り替え
7. **A**キーでアニメーション切り替え
8. **+/-**キーでズームイン/アウト
9. ESCキーで終了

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

### 学習の完成

このプロジェクトで学習した内容：
- ✅ **基本図形**: 点、線、ポリゴンの描画
- ✅ **3D座標系**: 3次元空間での形状定義
- ✅ **3D変換**: 平行移動、回転、スケーリング
- ✅ **投影変換**: 透視投影と平行投影
- ✅ **3D形状**: 立方体、球体、円柱、トーラスの数学的生成
- ✅ **ライティングシステム**: 
  - 環境光（Ambient Light）: 全体的な基本照明
  - 拡散光（Diffuse Light）: 方向性を持つ主照明  
  - 鏡面反射（Specular Light）: ハイライトや光沢
  - 材質プロパティ: 物体の光の反射特性
  - 法線ベクトル: 面の向きを指定してライティング計算
  - 複数の光源: 点光源、平行光源、スポットライト

### 次のステップの提案

OpenGL固定パイプラインの基礎を理解したら、以下のトピックに進むことができます：
- **テクスチャマッピング**: 画像を3Dオブジェクトに貼り付け
- **アルファブレンディング**: 半透明効果
- **フォグ（霧）効果**: 遠方のオブジェクトをぼやかす
- **現代的OpenGL**: シェーダープログラミング（GLSL）
- **3Dモデル読み込み**: OBJ、FBXファイルの読み込み
- **物理シミュレーション**: 衝突判定、重力シミュレーション

## 技術情報

- **OpenGLバージョン**: 2.1（固定パイプライン対応）
- **開発環境**: Visual Studio 2022
- **対象プラットフォーム**: Windows 10/11
- **言語**: C++

---

このプロジェクトは、OpenGLの基礎を段階的に学習するために作成されています。質問や問題がある場合は、各段階のコードとコメントを参照してください。