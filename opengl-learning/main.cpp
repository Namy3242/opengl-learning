/*
 * OpenGL固定パイプライン学習プロジェクト - 点の描画
 * 
 * このプロジェクトは、OpenGLの固定パイプラインを使用して、
 * 段階的に点、線、面、立体、ライティングを学習するためのものです。
 * 
 * 第1段階：点の描画
 * - GLFWによるウィンドウ作成
 * - OpenGLコンテキストの初期化
 * - 固定パイプラインでの点の描画
 */

#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

// ウィンドウサイズの定数
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

/*
 * エラーコールバック関数
 * GLFWのエラーを処理するためのコールバック関数
 */
void errorCallback(int error, const char* description)
{
    std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

/*
 * キーボード入力コールバック関数
 * ESCキーでウィンドウを閉じる処理
 */
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

/*
 * OpenGL固定パイプラインで点を描画する関数
 * 
 * 固定パイプラインでは、以下の流れで描画が行われます：
 * 1. glBegin()で描画するプリミティブタイプを指定
 * 2. glVertex*()で頂点座標を指定
 * 3. glEnd()で描画終了を通知
 */
void renderPoint()
{
    // 画面をクリア（背景色で塗りつぶし）
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // 点の描画開始
    // GL_POINTSは点を描画するためのプリミティブタイプ
    glBegin(GL_POINTS);
    
    // 点の色を設定（RGB値で赤色）
    glColor3f(1.0f, 0.0f, 0.0f);
    
    // 点の座標を指定（画面中央）
    // OpenGLの座標系は-1.0～1.0の正規化デバイス座標（NDC）を使用
    // (0.0, 0.0) = 画面中央
    glVertex3f(0.0f, 0.0f, 0.0f);
    
    // 追加で他の点も描画
    glColor3f(0.0f, 1.0f, 0.0f); // 緑色
    glVertex3f(0.5f, 0.5f, 0.0f);
    
    glColor3f(0.0f, 0.0f, 1.0f); // 青色
    glVertex3f(-0.5f, -0.5f, 0.0f);
    
    // 点の描画終了
    glEnd();
}

/*
 * OpenGLの初期設定を行う関数
 */
void initializeOpenGL()
{
    // 背景色を黒に設定（R, G, B, Alpha）
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    
    // 点のサイズを設定（ピクセル単位）
    glPointSize(10.0f);
    
    // デプステストを有効にする
    glEnable(GL_DEPTH_TEST);
    
    // ビューポート設定（ウィンドウ全体を使用）
    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
}

/*
 * メイン関数
 */
int main()
{
    std::cout << "OpenGL固定パイプライン学習プロジェクト - 点の描画" << std::endl;
    std::cout << "ESCキーで終了します。" << std::endl;

    // GLFWの初期化
    if (!glfwInit())
    {
        std::cerr << "GLFWの初期化に失敗しました。" << std::endl;
        return -1;
    }

    // エラーコールバック設定
    glfwSetErrorCallback(errorCallback);

    // OpenGLのバージョン設定（固定パイプライン用）
    // OpenGL 2.1を指定（固定パイプラインが使用可能）
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    // ウィンドウ作成
    GLFWwindow* window = glfwCreateWindow(
        WINDOW_WIDTH, 
        WINDOW_HEIGHT, 
        "OpenGL Fixed Pipeline - Point Rendering", 
        nullptr, 
        nullptr
    );

    if (!window)
    {
        std::cerr << "ウィンドウの作成に失敗しました。" << std::endl;
        glfwTerminate();
        return -1;
    }

    // OpenGLコンテキストを現在のスレッドに設定
    glfwMakeContextCurrent(window);

    // キーボードコールバック設定
    glfwSetKeyCallback(window, keyCallback);

    // GLEWの初期化（OpenGL拡張機能の読み込み）
    if (glewInit() != GLEW_OK)
    {
        std::cerr << "GLEWの初期化に失敗しました。" << std::endl;
        glfwTerminate();
        return -1;
    }

    // OpenGL情報表示
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "OpenGL Renderer: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "OpenGL Vendor: " << glGetString(GL_VENDOR) << std::endl;

    // OpenGLの初期設定
    initializeOpenGL();

    // メインループ
    while (!glfwWindowShouldClose(window))
    {
        // イベント処理
        glfwPollEvents();

        // 描画処理
        renderPoint();

        // フロントバッファとバックバッファを交換
        glfwSwapBuffers(window);
    }

    // 終了処理
    glfwDestroyWindow(window);
    glfwTerminate();

    std::cout << "プログラムが正常に終了しました。" << std::endl;
    return 0;
}