#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "gui.h"

#ifdef _WIN32
#include <windows.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#endif

static void glfw_error_callback(int error, const char* description) {
    std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

#ifdef _WIN32
// Windowsリソースからアイコンを読み込んでGLFWウィンドウに設定する関数
void setWindowIconFromResource(GLFWwindow* window) {
    // Windowハンドルを取得
    HWND hwnd = glfwGetWin32Window(window);
    if (!hwnd) return;
    
    // アプリケーションリソースからアイコンを読み込み
    HINSTANCE hInstance = GetModuleHandle(nullptr);
    
    // 大きいアイコン（通常32x32）
    HICON hIconLarge = (HICON)LoadImage(hInstance, MAKEINTRESOURCE(1), IMAGE_ICON, 
                                       GetSystemMetrics(SM_CXICON), 
                                       GetSystemMetrics(SM_CYICON), 0);
    
    // 小さいアイコン（通常16x16）
    HICON hIconSmall = (HICON)LoadImage(hInstance, MAKEINTRESOURCE(1), IMAGE_ICON,
                                       GetSystemMetrics(SM_CXSMICON), 
                                       GetSystemMetrics(SM_CYSMICON), 0);
    
    // ウィンドウアイコンを設定
    if (hIconLarge) {
        SendMessage(hwnd, WM_SETICON, ICON_BIG, (LPARAM)hIconLarge);
    }
    
    if (hIconSmall) {
        SendMessage(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)hIconSmall);
    }
    
    // タスクバーアイコンの更新を強制
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, 
                 SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);
    
#ifdef _DEBUG
    if (hIconLarge || hIconSmall) {
        std::cout << "Window icon set successfully" << std::endl;
    } else {
        std::cout << "Failed to load window icon from resources" << std::endl;
    }
#endif
}
#endif

int main() {
    // デバッグ時にのみコンソールを表示（リリースビルド時は非表示）
#ifdef _WIN32
#ifdef _DEBUG
    // デバッグ時のみコンソールを割り当て
    AllocConsole();
    freopen_s((FILE**)stdout, "CONOUT$", "w", stdout);
    freopen_s((FILE**)stderr, "CONOUT$", "w", stderr);
    freopen_s((FILE**)stdin, "CONIN$", "r", stdin);
    std::cout << "Debug mode: Console allocated" << std::endl;
#endif
#endif

#ifdef _DEBUG
    std::cout << "Starting GUI Undirected Graph Editor..." << std::endl;
#endif
    
    // GLFWの初期化
#ifdef _DEBUG
    std::cout << "Initializing GLFW..." << std::endl;
#endif
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
#ifdef _DEBUG
        std::cin.get(); // エラーメッセージを表示するため一時停止
#endif
        return -1;
    }
#ifdef _DEBUG
    std::cout << "GLFW initialized successfully" << std::endl;
#endif

    // OpenGL 3.0互換モードを指定（より広い互換性のため）
#ifdef _DEBUG
    std::cout << "Setting up OpenGL context..." << std::endl;
#endif
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    // glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // コメントアウト

    // ウィンドウの作成
#ifdef _DEBUG
    std::cout << "Creating window..." << std::endl;
#endif
    GLFWwindow* window = glfwCreateWindow(1280, 720, "GUI Undirected Graph Editor", nullptr, nullptr);
    if (window == nullptr) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        const char* description;
        int code = glfwGetError(&description);
        if (description) {
            std::cerr << "GLFW Error " << code << ": " << description << std::endl;
        }
        glfwTerminate();
#ifdef _DEBUG
        std::cin.get(); // エラーメッセージを表示するため一時停止
#endif
        return -1;
    }
#ifdef _DEBUG
    std::cout << "Window created successfully" << std::endl;
#endif
    
#ifdef _WIN32
    // ウィンドウアイコンを設定
    setWindowIconFromResource(window);
#endif
    
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // VSync有効
#ifdef _DEBUG
    std::cout << "OpenGL context created successfully" << std::endl;
#endif

    // Dear ImGuiの初期化
#ifdef _DEBUG
    std::cout << "Initializing Dear ImGui..." << std::endl;
#endif
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // スタイル設定
    ImGui::StyleColorsDark();

    // バックエンドの初期化
#ifdef _DEBUG
    std::cout << "Initializing ImGui backends..." << std::endl;
#endif
    if (!ImGui_ImplGlfw_InitForOpenGL(window, true)) {
        std::cerr << "Failed to initialize ImGui GLFW backend" << std::endl;
#ifdef _DEBUG
        std::cin.get();
#endif
        return -1;
    }
    if (!ImGui_ImplOpenGL3_Init("#version 130")) {
        std::cerr << "Failed to initialize ImGui OpenGL3 backend" << std::endl;
#ifdef _DEBUG
        std::cin.get();
#endif
        return -1;
    }
#ifdef _DEBUG
    std::cout << "ImGui initialized successfully" << std::endl;
#endif

    // アプリケーションの初期化
#ifdef _DEBUG
    std::cout << "Initializing application..." << std::endl;
#endif
    GraphGUI gui;

#ifdef _DEBUG
    std::cout << "Starting main loop..." << std::endl;
#endif
    // メインループ
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // ImGuiフレーム開始
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // GUIの描画
        gui.render();

        // 描画
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // クリーンアップ
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
