#include "gui.h"
#include <imgui.h>
#include <cmath>
#include <algorithm>
#include <cstring>
#include <iostream>
#include <chrono>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void GraphGUI::render() {
    setupDarkTheme();
    
    // アニメーションの更新（フレーム時間を計算）
    static auto lastTime = std::chrono::steady_clock::now();
    auto currentTime = std::chrono::steady_clock::now();
    float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
    lastTime = currentTime;
    
    updateAnimations(deltaTime);
    
    // Ctrl+Z（Undo）のハンドリング
    if (ImGui::IsKeyDown(ImGuiKey_LeftCtrl) && ImGui::IsKeyPressed(ImGuiKey_Z)) {
        if (graph.undo()) {
            markAsModified();
        }
    }
    
    renderMenuBar();
    renderMainCanvas();
    
    if (showNodeEditor) {
        renderNodeEditor();
    }
    
    // ステータスメッセージの表示（簡潔に）
    if (!statusMessage.empty()) {
        ImVec2 center = ImGui::GetMainViewport()->GetCenter();
        ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(300, 80));
        
        if (ImGui::Begin("##Status", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar)) {
            ImGui::Text("%s", statusMessage.c_str());
            if (ImGui::Button("OK") || ImGui::IsKeyPressed(ImGuiKey_Enter) || ImGui::IsKeyPressed(ImGuiKey_Escape)) {
                statusMessage.clear();
            }
        }
        ImGui::End();
    }
}

void GraphGUI::setupDarkTheme() {
    // 一度だけ実行するフラグ
    static bool initialized = false;
    if (initialized) return;
    
    ImGuiStyle& style = ImGui::GetStyle();
    
    // 基本スタイル設定
    style.WindowRounding = 8.0f;
    style.FrameRounding = 6.0f;
    style.PopupRounding = 6.0f;
    style.ScrollbarRounding = 5.0f;
    style.GrabRounding = 5.0f;
    style.TabRounding = 6.0f;
    style.ChildRounding = 6.0f;
    style.WindowPadding = ImVec2(15, 15);
    style.FramePadding = ImVec2(8, 6);
    style.ItemSpacing = ImVec2(8, 8);
    style.ItemInnerSpacing = ImVec2(6, 6);
    style.IndentSpacing = 20.0f;
    style.ScrollbarSize = 16.0f;
    style.GrabMinSize = 12.0f;
    
    // ダークテーマカラー設定（薄い青ベース + マゼンタオレンジアクセント）
    ImVec4* colors = style.Colors;
    
    // ベースカラー（薄い青系）
    colors[ImGuiCol_WindowBg] = ImVec4(0.12f, 0.14f, 0.18f, 1.0f);          // 濃い青グレー背景
    colors[ImGuiCol_ChildBg] = ImVec4(0.10f, 0.12f, 0.16f, 1.0f);           // 子ウィンドウ背景
    colors[ImGuiCol_PopupBg] = ImVec4(0.15f, 0.17f, 0.21f, 1.0f);           // ポップアップ背景
    colors[ImGuiCol_Border] = ImVec4(0.25f, 0.30f, 0.40f, 0.6f);            // ボーダー
    colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);         // ボーダー影
    
    // フレーム（入力フィールドなど）
    colors[ImGuiCol_FrameBg] = ImVec4(0.18f, 0.22f, 0.28f, 1.0f);           // フレーム背景
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.22f, 0.26f, 0.32f, 1.0f);    // ホバー時
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.25f, 0.30f, 0.38f, 1.0f);     // アクティブ時
    
    // タイトルバー
    colors[ImGuiCol_TitleBg] = ImVec4(0.15f, 0.18f, 0.25f, 1.0f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.20f, 0.25f, 0.35f, 1.0f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.12f, 0.15f, 0.20f, 1.0f);
    
    // メニューバー
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.16f, 0.19f, 0.26f, 1.0f);
    
    // ボタン（アクセントカラー：マゼンタオレンジ）
    colors[ImGuiCol_Button] = ImVec4(0.85f, 0.45f, 0.25f, 1.0f);            // マゼンタオレンジ
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.90f, 0.55f, 0.35f, 1.0f);     // ホバー時明るく
    colors[ImGuiCol_ButtonActive] = ImVec4(0.80f, 0.40f, 0.20f, 1.0f);      // アクティブ時暗く
    
    // ヘッダー（選択可能項目）
    colors[ImGuiCol_Header] = ImVec4(0.22f, 0.27f, 0.35f, 1.0f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.85f, 0.45f, 0.25f, 0.8f);     // アクセントカラー
    colors[ImGuiCol_HeaderActive] = ImVec4(0.85f, 0.45f, 0.25f, 1.0f);
    
    // 選択・チェックボックスなど
    colors[ImGuiCol_CheckMark] = ImVec4(0.85f, 0.45f, 0.25f, 1.0f);         // アクセントカラー
    
    // テキスト
    colors[ImGuiCol_Text] = ImVec4(0.92f, 0.92f, 0.92f, 1.0f);              // ほぼ白
    colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.0f);      // グレー
    
    // スクロールバー
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0.10f, 0.12f, 0.16f, 1.0f);
    colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.25f, 0.30f, 0.40f, 1.0f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.30f, 0.35f, 0.45f, 1.0f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.85f, 0.45f, 0.25f, 1.0f); // アクセント
    
    // セパレータ
    colors[ImGuiCol_Separator] = ImVec4(0.25f, 0.30f, 0.40f, 1.0f);
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.85f, 0.45f, 0.25f, 0.8f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(0.85f, 0.45f, 0.25f, 1.0f);
    
    setupFonts(); // フォント設定を別関数に分離
    
    initialized = true;
}

void GraphGUI::setupFonts() {
    // フォント設定は一度だけ実行
    static bool fontInitialized = false;
    if (fontInitialized) return;
    
    // フォント設定（日本語対応）
    ImGuiIO& io = ImGui::GetIO();
    
    // 日本語文字範囲を含むグリフ範囲を設定
    static const ImWchar japanese_ranges[] = {
        0x0020, 0x00FF, // Basic Latin + Latin Supplement
        0x2000, 0x206F, // General Punctuation
        0x3000, 0x30FF, // CJK Symbols and Punctuations, Hiragana, Katakana
        0x31F0, 0x31FF, // Katakana Phonetic Extensions
        0xFF00, 0xFFEF, // Half-width characters
        0x4e00, 0x9FAF, // CJK Ideograms (一般的な漢字)
        0
    };
    
    ImFontConfig fontConfig;
    fontConfig.MergeMode = false;
    fontConfig.PixelSnapH = true;
    
    ImFont* font = nullptr;
    
    // 最初にConsolasを試す（英語部分用）
    font = io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/consola.ttf", 16.0f, &fontConfig);
    if (font) {
        std::cout << "Consolas font loaded for Latin characters" << std::endl;
        
        // Consolasに日本語文字をマージ
        fontConfig.MergeMode = true;  // マージモードに変更
        
        // 日本語フォントをマージする順序
        const char* japanese_fonts[] = {
            "C:/Windows/Fonts/meiryo.ttc",       // メイリオ
            "C:/Windows/Fonts/BIZ-UDGothicR.ttc", // BIZ UDゴシック
            "C:/Windows/Fonts/msgothic.ttc",     // MS Gothic (フォールバック)
        };
        
        for (const char* jp_font : japanese_fonts) {
            ImFont* jp_font_ptr = io.Fonts->AddFontFromFileTTF(jp_font, 16.0f, &fontConfig, japanese_ranges);
            if (jp_font_ptr) {
                std::cout << "Japanese font merged: " << jp_font << std::endl;
                break;  // 最初に成功したものを使用
            }
        }
        
        io.FontDefault = font;
    } else {
        // Consolasが使えない場合、日本語フォントから選択
        fontConfig.MergeMode = false;  // マージしない
        
        // メイリオ、UD系フォントを試行
        const char* fallback_fonts[] = {
            "C:/Windows/Fonts/meiryo.ttc",       // メイリオ
            "C:/Windows/Fonts/meiryob.ttf",      // メイリオ Bold
            "C:/Windows/Fonts/BIZ-UDGothicR.ttc", // BIZ UDゴシック Regular
            "C:/Windows/Fonts/BIZ-UDPGothicR.ttc", // BIZ UDPゴシック Regular
            "C:/Windows/Fonts/UDDigiKyokashoN-R.ttc", // UD デジタル教科書体
            "C:/Windows/Fonts/msgothic.ttc",     // MS Gothic (最終フォールバック)
        };
        
        for (const char* font_path : fallback_fonts) {
            font = io.Fonts->AddFontFromFileTTF(font_path, 16.0f, &fontConfig, japanese_ranges);
            if (font) {
                std::cout << "Font loaded: " << font_path << std::endl;
                io.FontDefault = font;
                break;
            }
        }
        
        // すべて失敗した場合はデフォルトフォント
        if (!font) {
            io.Fonts->AddFontDefault();
            std::cout << "Using default font" << std::endl;
        }
    }
    
    // フォントアトラスを構築
    io.Fonts->Build();
    
    fontInitialized = true;
}

bool GraphGUI::isRunning() const {
    return true;  // ウィンドウが閉じられるまで動作
}

void GraphGUI::renderMenuBar() {
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Save (Ctrl+S)")) {
                std::string savePath;
                if (filename.empty()) {
                    savePath = saveFileDialog();
                } else {
                    savePath = filename;
                }
                
                if (!savePath.empty()) {
                    if (graph.saveToFile(savePath)) {
                        filename = savePath;
                        markAsSaved();  // 変更状態をリセット
                    } else {
                        showStatus("Failed to save file!");
                    }
                }
            }
            
            if (ImGui::MenuItem("Save As...")) {
                std::string savePath = saveFileDialog();
                if (!savePath.empty()) {
                    if (graph.saveToFile(savePath)) {
                        filename = savePath;
                        markAsSaved();  // 変更状態をリセット
                    } else {
                        showStatus("Failed to save file!");
                    }
                }
            }
            
            if (ImGui::MenuItem("Load")) {
                std::string loadPath = openFileDialog();
                if (!loadPath.empty()) {
                    if (graph.loadFromFile(loadPath)) {
                        arrangeNodesInCircle();
                        filename = loadPath;
                        markAsSaved();  // ロード後は変更なし状態
                    } else {
                        showStatus("Failed to load file!");
                    }
                }
            }
            
            ImGui::Separator();
            if (ImGui::MenuItem("Clear")) {
                graph.clear();
                filename = "";  // ファイル名もクリア
                markAsModified();  // クリア時は変更状態にする
            }
            
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Edit")) {
            bool canUndo = graph.canUndo();
            if (ImGui::MenuItem("Undo (Ctrl+Z)", nullptr, false, canUndo)) {
                if (graph.undo()) {
                    markAsModified();
                }
            }
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("Instructions")) {
                showStatus("Right-click: Add node | Right-click node: Edit | Drag: Create edge");
            }
            ImGui::EndMenu();
        }
        
        // 統計情報を表示
        ImGui::Text("Nodes: %zu | Edges: %zu", graph.getNodes().size(), graph.getEdges().size());
        
        // 現在のファイル名を表示（変更状態のアスタリスク付き）
        if (!filename.empty()) {
            // ファイル名のみ表示（フルパスから抽出）
            size_t lastSlash = filename.find_last_of("\\/");
            std::string displayName = (lastSlash != std::string::npos) ? filename.substr(lastSlash + 1) : filename;
            
            // 変更状態に応じてアスタリスクを表示
            if (isModified) {
                ImGui::Text("| File: *%s", displayName.c_str());
            } else {
                ImGui::Text("| File: %s", displayName.c_str());
            }
        } else {
            // ファイル名が設定されていない場合
            if (isModified) {
                ImGui::Text("| File: *Untitled");
            } else {
                ImGui::Text("| File: Untitled");
            }
        }
        
        ImGui::EndMainMenuBar();
    }
    
    // Ctrl+S でセーブ
    if (ImGui::GetIO().KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_S)) {
        std::string savePath;
        if (filename.empty()) {
            savePath = saveFileDialog();
        } else {
            savePath = filename;
        }
        
        if (!savePath.empty()) {
            if (graph.saveToFile(savePath)) {
                filename = savePath;
                markAsSaved();  // 変更状態をリセット
            } else {
                showStatus("Failed to save file!");
            }
        }
    }
}

void GraphGUI::renderMainCanvas() {
    // 丸い角のスタイルを適用
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 8.0f);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.12f, 0.14f, 0.18f, 1.0f));
    
    ImGui::Begin("Graph Canvas", nullptr, ImGuiWindowFlags_NoScrollbar);
    
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(2);
    
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    canvasPos = ImGui::GetCursorScreenPos();  // クラスメンバーに保存
    ImVec2 canvasSize = ImGui::GetContentRegionAvail();
    
    // 最小サイズを保証
    if (canvasSize.x <= 0) canvasSize.x = 800.0f;
    if (canvasSize.y <= 0) canvasSize.y = 600.0f;
    
    // グラデーション背景を丸い角で描画
    ImU32 col_a = IM_COL32(20, 25, 30, 255);
    ImU32 col_b = IM_COL32(30, 35, 40, 255);
    
    // 丸い角の矩形を描画
    drawList->AddRectFilled(canvasPos, 
                           ImVec2(canvasPos.x + canvasSize.x, canvasPos.y + canvasSize.y),
                           col_a, 6.0f);  // 角の丸みを設定
    
    // グラデーション効果のために、少し透明な第二の層を追加
    drawList->AddRectFilled(canvasPos, 
                           ImVec2(canvasPos.x + canvasSize.x, canvasPos.y + canvasSize.y * 0.5f),
                           IM_COL32(35, 40, 45, 100), 6.0f);
    
    // グリッドを描画（オプション）
    float gridStep = 50.0f;
    ImU32 gridColor = IM_COL32(255, 255, 255, 20);
    for (float x = fmodf(canvasPos.x, gridStep); x < canvasSize.x; x += gridStep) {
        drawList->AddLine(ImVec2(canvasPos.x + x, canvasPos.y), 
                         ImVec2(canvasPos.x + x, canvasPos.y + canvasSize.y), gridColor);
    }
    for (float y = fmodf(canvasPos.y, gridStep); y < canvasSize.y; y += gridStep) {
        drawList->AddLine(ImVec2(canvasPos.x, canvasPos.y + y), 
                         ImVec2(canvasPos.x + canvasSize.x, canvasPos.y + y), gridColor);
    }

    ImGui::InvisibleButton("canvas", canvasSize);
    bool isCanvasHovered = ImGui::IsItemHovered();
    bool isCanvasActive = ImGui::IsItemActive();
    
    // マウス操作の処理
    ImVec2 mousePos = ImGui::GetMousePos();
    
    // 右クリック処理（ドラッグ中は無効）
    if (isCanvasHovered && !isDragging && ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
        int nodeId = getNodeAtPosition(mousePos);
        std::cout << "Right click at (" << mousePos.x << ", " << mousePos.y << "), node found: " << nodeId << std::endl;
        if (nodeId == -1) {
            // 空の場所での右クリック：新しいノードを作成
            selectedNodeId = -1;
            showNodeEditor = true;
        } else {
            // ノード上での右クリック：ノードを編集
            selectedNodeId = nodeId;
            showNodeEditor = true;
        }
    }
    
    // ドラッグ開始
    if (isCanvasHovered && !isDragging && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        int nodeId = getNodeAtPosition(mousePos);
        std::cout << "Left click at (" << mousePos.x << ", " << mousePos.y << "), node found: " << nodeId << std::endl;
        if (nodeId != -1) {
            isDragging = true;
            dragFromNodeId = nodeId;
            dragStartPos = mousePos;
            dragEndPos = mousePos;
            std::cout << "Started dragging from node " << nodeId << std::endl;
        }
    }
    
    // ドラッグ中
    if (isDragging) {
        dragEndPos = ImGui::GetMousePos();
        
        // ドラッグ線を描画（より視覚的に）
        drawList->AddLine(dragStartPos, dragEndPos, IM_COL32(100, 200, 255, 200), 3.0f);
        
        // 矢印を描画
        ImVec2 dir = ImVec2(dragEndPos.x - dragStartPos.x, dragEndPos.y - dragStartPos.y);
        float length = sqrt(dir.x * dir.x + dir.y * dir.y);
        if (length > 0) {
            dir.x /= length;
            dir.y /= length;
            ImVec2 arrowHead1 = ImVec2(dragEndPos.x - dir.x * 15 + dir.y * 8, dragEndPos.y - dir.y * 15 - dir.x * 8);
            ImVec2 arrowHead2 = ImVec2(dragEndPos.x - dir.x * 15 - dir.y * 8, dragEndPos.y - dir.y * 15 + dir.x * 8);
            drawList->AddTriangleFilled(dragEndPos, arrowHead1, arrowHead2, IM_COL32(100, 200, 255, 200));
        }
        
        // マウスリリースでドラッグ終了
        if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            ImVec2 releasePos = ImGui::GetMousePos();
            int toNodeId = getNodeAtPosition(releasePos);
            if (toNodeId != -1 && toNodeId != dragFromNodeId) {
                if (graph.addEdge(dragFromNodeId, toNodeId)) {
                    markAsModified();  // エッジ作成時は変更状態にする
                    // エッジ作成成功（メッセージは表示しない）
                } else {
                    showStatus("❌ Edge already exists!");
                }
            }
            isDragging = false;
            dragFromNodeId = -1;
        }
    }
    
    // ノードが配置されていない場合は円形に配置
    static bool firstArrange = true;
    if (firstArrange && !graph.getNodes().empty()) {
        arrangeNodesInCircle();
        firstArrange = false;
    }
    
    // エッジを先に描画（ノードの下に表示）
    for (const auto& edge : graph.getEdges()) {
        drawEdge(edge);
    }
    
    // ノードを描画
    for (auto& node : const_cast<std::vector<Node>&>(graph.getNodes())) {
        ImVec2 nodeScreenPos = ImVec2(canvasPos.x + node.x, canvasPos.y + node.y);
        bool isHovered = isPointInNode(mousePos, nodeScreenPos);
        drawNode(node, nodeScreenPos, isHovered);
        
        // デバッグ：ノードの位置情報を出力（最初の数回のみ）
        static int debugCount = 0;
        if (debugCount < 3) {
            std::cout << "Drawing node " << node.id << " at canvas(" << node.x << "," << node.y 
                      << ") -> screen(" << nodeScreenPos.x << "," << nodeScreenPos.y << ")" << std::endl;
            debugCount++;
        }
    }
    
    ImGui::End();
}

void GraphGUI::renderNodeEditor() {
    if (!showNodeEditor) return;
    
    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(600, 500), ImGuiCond_Appearing); // 可変サイズ、初期値設定
    ImGui::SetNextWindowSizeConstraints(ImVec2(400, 300), ImVec2(800, 700)); // サイズ制約
    
    if (!ImGui::Begin("Node Editor##NodeEditor", &showNodeEditor, ImGuiWindowFlags_None)) { // スクロール・リサイズ可能
        ImGui::End();
        return;
    }
    
    if (selectedNodeId == -1) {
        // 新しいノード作成
        ImGui::Text("Create New Node");
        ImGui::Separator();
        
        static char labelBuffer[256] = "";
        static bool firstTime = true;
        static bool inputActive = false;
        
        // 初回表示時にフォーカスを設定
        if (firstTime) {
            ImGui::SetKeyboardFocusHere();
            firstTime = false;
            inputActive = true;
        }
        
        ImGui::Text("Label:");
        bool enterPressed = ImGui::InputText("##label", labelBuffer, sizeof(labelBuffer), ImGuiInputTextFlags_EnterReturnsTrue);
        
        // 入力フィールドがアクティブかどうかを追跡
        bool wasActive = inputActive;
        inputActive = ImGui::IsItemActive();
        
        // フォーカスを失った場合の処理（ただし、入力が進行中は保持）
        bool shouldClose = ImGui::IsKeyPressed(ImGuiKey_Escape) || 
                          (!inputActive && !wasActive && strlen(labelBuffer) == 0 && !firstTime);
        
        // Enterキーで作成
        if (enterPressed && strlen(labelBuffer) > 0) {
            int nodeId = graph.addNode(labelBuffer);
            markAsModified();  // ノード作成時は変更状態にする
            
            // ノード作成アニメーションを追加
            NodeCreationAnimation creationAnim;
            creationAnim.nodeId = nodeId;
            creationAnim.animationTime = 0.0f;
            creationAnim.duration = 0.6f;
            creationAnim.isActive = true;
            creationAnimations.push_back(creationAnim);
            
            arrangeNodesInCircle();
            showNodeEditor = false;
            memset(labelBuffer, 0, sizeof(labelBuffer));
            firstTime = true;
            inputActive = false;
        } else if (shouldClose || (enterPressed && strlen(labelBuffer) == 0)) {
            showNodeEditor = false;
            memset(labelBuffer, 0, sizeof(labelBuffer));
            firstTime = true;
            inputActive = false;
        }
        
        ImGui::Text("💡 Tip: Press Enter to create, Escape to cancel");
        
    } else {
        // 既存ノードの編集
        Node* node = graph.getNode(selectedNodeId);
        if (node) {
            ImGui::Text("Edit Node (ID: %d)", selectedNodeId);
            ImGui::Separator();
            
            // ラベル編集
            char labelBuffer[256];
            strcpy_s(labelBuffer, sizeof(labelBuffer), node->label.c_str());
            ImGui::Text("Label:");
            if (ImGui::InputText("##editlabel", labelBuffer, sizeof(labelBuffer))) {
                // 実際にラベルが変更された場合のみUndo状態を保存
                std::string newLabel = labelBuffer;
                if (graph.setNodeLabel(selectedNodeId, newLabel)) {
                    markAsModified();  // ラベル変更時は変更状態にする
                }
            }
            
            ImGui::Spacing();
            ImGui::Text("Node Information:");
            ImGui::Separator();
            
            // JSON編集エディタを使用
            if (renderJsonEditor(node->info)) {
                markAsModified();
            }
            
            ImGui::Spacing();
            ImGui::Separator();
            
            // アクションボタン
            if (ImGui::Button("Delete Node")) {
                graph.removeNode(selectedNodeId);
                markAsModified();  // ノード削除時は変更状態にする
                arrangeNodesInCircle();
                showNodeEditor = false;
            }
            
            // Escapeキーで閉じる（自動保存）
            if (ImGui::IsKeyPressed(ImGuiKey_Escape)) {
                showNodeEditor = false;
            }
        }
    }
    
    ImGui::End();
}

void GraphGUI::arrangeNodesInCircle() {
    const auto& nodes = graph.getNodes();
    if (nodes.empty()) return;
    
    float centerX = 400.0f;
    float centerY = 300.0f;
    float radius = 200.0f;
    
    std::cout << "Arranging " << nodes.size() << " nodes in circle" << std::endl;
    
    // 既存のアニメーションをクリア
    nodeAnimations.clear();
    
    for (size_t i = 0; i < nodes.size(); ++i) {
        float angle = 2.0f * M_PI * i / nodes.size();
        float newX = centerX + radius * cos(angle);
        float newY = centerY + radius * sin(angle);
        
        // アニメーションを設定
        NodeAnimation anim;
        anim.nodeId = nodes[i].id;
        anim.startPos = ImVec2(nodes[i].x, nodes[i].y);
        anim.targetPos = ImVec2(newX, newY);
        anim.animationTime = 0.0f;
        anim.duration = 0.8f;  // 0.8秒でアニメーション
        anim.isActive = true;
        
        nodeAnimations.push_back(anim);
        
        std::cout << "Node " << nodes[i].id << " (" << nodes[i].label << ") animating from (" 
                  << anim.startPos.x << ", " << anim.startPos.y << ") to (" 
                  << newX << ", " << newY << ")" << std::endl;
    }
}

void GraphGUI::updateAnimations(float deltaTime) {
    // ノード移動アニメーション
    for (auto& anim : nodeAnimations) {
        if (anim.isActive) {
            anim.animationTime += deltaTime;
            float t = anim.animationTime / anim.duration;
            
            if (t >= 1.0f) {
                t = 1.0f;
                anim.isActive = false;
            }
            
            // イージング関数（スムーズな動き）
            float easedT = t * t * (3.0f - 2.0f * t);  // smoothstep
            
            // ノードの位置を更新
            for (auto& node : const_cast<std::vector<Node>&>(graph.getNodes())) {
                if (node.id == anim.nodeId) {
                    node.x = anim.startPos.x + (anim.targetPos.x - anim.startPos.x) * easedT;
                    node.y = anim.startPos.y + (anim.targetPos.y - anim.startPos.y) * easedT;
                    break;
                }
            }
        }
    }
    
    // ノード作成アニメーション
    for (auto& anim : creationAnimations) {
        if (anim.isActive) {
            anim.animationTime += deltaTime;
            if (anim.animationTime >= anim.duration) {
                anim.isActive = false;
            }
        }
    }
    
    // 非アクティブなアニメーションを削除
    nodeAnimations.erase(
        std::remove_if(nodeAnimations.begin(), nodeAnimations.end(),
                      [](const NodeAnimation& anim) { return !anim.isActive; }),
        nodeAnimations.end());
    
    creationAnimations.erase(
        std::remove_if(creationAnimations.begin(), creationAnimations.end(),
                      [](const NodeCreationAnimation& anim) { return !anim.isActive; }),
        creationAnimations.end());
}

void GraphGUI::drawNode(Node& node, ImVec2 pos, bool isHovered) {
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    float radius = 35.0f;
    
    // ノード作成アニメーション効果
    float scale = 1.0f;
    for (const auto& anim : creationAnimations) {
        if (anim.nodeId == node.id && anim.isActive) {
            float t = anim.animationTime / anim.duration;
            scale = t * t * (3.0f - 2.0f * t);  // smoothstep for creation animation
            break;
        }
    }
    
    float animatedRadius = radius * scale;
    
    if (isHovered) {
        // ホバー時のソフトグロー効果（マゼンタオレンジ）
        for (int i = 0; i < 8; i++) {
            float alpha = 30 - i * 3;
            drawList->AddCircleFilled(pos, animatedRadius + i * 3, IM_COL32(255, 140, 100, alpha), 32);
        }
    }
    
    // ノードの影（ソフト）
    drawList->AddCircleFilled(ImVec2(pos.x + 2, pos.y + 2), animatedRadius, IM_COL32(0, 0, 0, 60), 32);
    
    // メインのノード円（ほぼ黒背景）
    ImU32 nodeBackgroundColor = IM_COL32(25, 25, 25, 255);
    if (isHovered) {
        nodeBackgroundColor = IM_COL32(35, 35, 35, 255);
    }
    drawList->AddCircleFilled(pos, animatedRadius, nodeBackgroundColor, 32);
    
    // 白い境界線
    ImU32 borderColor = IM_COL32(255, 255, 255, 200);
    if (isHovered) {
        borderColor = IM_COL32(255, 140, 100, 255);  // ホバー時はアクセントカラー
    }
    drawList->AddCircle(pos, animatedRadius, borderColor, 32, 2.5f);
    
    // 内側の微細な白いハイライト
    drawList->AddCircle(pos, animatedRadius - 1.5f, IM_COL32(255, 255, 255, 80), 32, 1.0f);
    
    // テキスト（ほぼ白のグレー）
    ImVec2 textSize = ImGui::CalcTextSize(node.label.c_str());
    ImVec2 textPos = ImVec2(pos.x - textSize.x * 0.5f, pos.y - textSize.y * 0.5f);
    
    // テキストの影
    drawList->AddText(ImVec2(textPos.x + 1, textPos.y + 1), IM_COL32(0, 0, 0, 120), node.label.c_str());
    // メインテキスト（ほぼ白のグレー）
    drawList->AddText(textPos, IM_COL32(235, 235, 235, 255), node.label.c_str());
    
    // 情報アイコン（情報がある場合）
    if (!node.info.empty()) {
        ImVec2 iconPos = ImVec2(pos.x + animatedRadius * 0.6f, pos.y - animatedRadius * 0.6f);
        // アイコンの背景円
        drawList->AddCircleFilled(iconPos, 10.0f, IM_COL32(255, 140, 100, 220), 16);
        drawList->AddCircle(iconPos, 10.0f, IM_COL32(255, 255, 255, 150), 16, 1.5f);
        // "i" アイコン
        drawList->AddText(ImVec2(iconPos.x - 4, iconPos.y - 8), IM_COL32(25, 25, 25, 255), "i");
    }
}

void GraphGUI::drawEdge(const Edge& edge) {
    Node* fromNode = graph.getNode(edge.from);
    Node* toNode = graph.getNode(edge.to);
    
    if (!fromNode || !toNode) return;
    
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    
    // クラスメンバーのcanvasPosを使用（座標変換の一貫性を保つため）
    ImVec2 fromPos = ImVec2(canvasPos.x + fromNode->x, canvasPos.y + fromNode->y);
    ImVec2 toPos = ImVec2(canvasPos.x + toNode->x, canvasPos.y + toNode->y);
    
    // エッジの方向ベクトルを計算
    ImVec2 dir = ImVec2(toPos.x - fromPos.x, toPos.y - fromPos.y);
    float length = sqrt(dir.x * dir.x + dir.y * dir.y);
    
    if (length > 0) {
        dir.x /= length;
        dir.y /= length;
        
        // ノードの境界から開始・終了するように調整
        float nodeRadius = 35.0f;
        ImVec2 adjustedFromPos = ImVec2(fromPos.x + dir.x * nodeRadius, fromPos.y + dir.y * nodeRadius);
        ImVec2 adjustedToPos = ImVec2(toPos.x - dir.x * nodeRadius, toPos.y - dir.y * nodeRadius);
        
        // グラデーション効果付きの線（柔らかい印象）
        drawList->AddLine(adjustedFromPos, adjustedToPos, IM_COL32(180, 180, 180, 160), 4.0f);
        drawList->AddLine(adjustedFromPos, adjustedToPos, IM_COL32(220, 220, 220, 120), 2.0f);
        drawList->AddLine(adjustedFromPos, adjustedToPos, IM_COL32(255, 255, 255, 80), 1.0f);
        
        // 無向グラフなので中央に小さな円（ソフトなデザイン）
        ImVec2 midPoint = ImVec2((adjustedFromPos.x + adjustedToPos.x) * 0.5f, 
                                (adjustedFromPos.y + adjustedToPos.y) * 0.5f);
        drawList->AddCircleFilled(midPoint, 5.0f, IM_COL32(255, 255, 255, 180), 12);
        drawList->AddCircle(midPoint, 5.0f, IM_COL32(200, 200, 200, 200), 12, 1.5f);
    }
}

bool GraphGUI::isPointInNode(ImVec2 point, ImVec2 nodePos, float nodeRadius) {
    float dx = point.x - nodePos.x;
    float dy = point.y - nodePos.y;
    return (dx * dx + dy * dy) <= (nodeRadius * nodeRadius);
}

int GraphGUI::getNodeAtPosition(ImVec2 pos) {
    for (const auto& node : graph.getNodes()) {
        ImVec2 nodeScreenPos = ImVec2(canvasPos.x + node.x, canvasPos.y + node.y);
        if (isPointInNode(pos, nodeScreenPos)) {
            return node.id;
        }
    }
    return -1;
}

void GraphGUI::showStatus(const std::string& message) {
    statusMessage = message;
}

#ifdef _WIN32
std::string GraphGUI::openFileDialog() {
    OPENFILENAMEA ofn;
    char szFile[260] = {0};
    
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    ofn.lpstrFilter = "JSON Files\0*.json\0All Files\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = NULL;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
    
    if (GetOpenFileNameA(&ofn)) {
        return std::string(szFile);
    }
    return "";
}

std::string GraphGUI::saveFileDialog() {
    OPENFILENAMEA ofn;
    char szFile[260] = {0};
    strcpy_s(szFile, sizeof(szFile), "graph.json");
    
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    ofn.lpstrFilter = "JSON Files\0*.json\0All Files\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = NULL;
    ofn.lpstrDefExt = "json";
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;
    
    if (GetSaveFileNameA(&ofn)) {
        return std::string(szFile);
    }
    return "";
}
#else
std::string GraphGUI::openFileDialog() {
    // Unix/Linuxの場合はコンソール入力
    std::cout << "Enter file path to load: ";
    std::string path;
    std::getline(std::cin, path);
    return path;
}

std::string GraphGUI::saveFileDialog() {
    std::cout << "Enter file path to save: ";
    std::string path;
    std::getline(std::cin, path);
    return path;
}
#endif

// ファイル変更状態管理メソッド
void GraphGUI::markAsModified() {
    isModified = true;
}

void GraphGUI::markAsSaved() {
    isModified = false;
}

// JSON編集機能の実装
bool GraphGUI::renderJsonEditor(json& jsonValue, const std::string& key, int depth) {
    bool changed = false;
    
    // 新しいプロパティ追加用のUI
    static char newKeyBuffer[256] = "";
    static char newValueBuffer[1024] = "";
    static int selectedValueType = 0; // 0: string, 1: number, 2: bool, 3: object, 4: array
    static int selectedTarget = 0; // 追加先のターゲット選択
    
    ImGui::PushID(("json_editor_" + key).c_str());
    
    // 追加可能な場所を収集（最初に行う）
    std::vector<std::pair<std::string, json*>> addTargets;
    collectAddTargets(jsonValue, addTargets, key.empty() ? "Root" : key, &jsonValue);
    
    // 既存のプロパティを表示・編集
    if (jsonValue.is_object()) {
        changed |= renderJsonValue(jsonValue, key.empty() ? "Root Object" : key, depth, &addTargets, &selectedTarget);
    } else if (jsonValue.is_array()) {
        changed |= renderJsonValue(jsonValue, key.empty() ? "Root Array" : key, depth, &addTargets, &selectedTarget);
    } else if (jsonValue.empty()) {
        // 空の場合は初期化選択肢を提供
        ImGui::Text("Initialize as:");
        if (ImGui::Button("Object")) {
            jsonValue = json::object();
            changed = true;
        }
        ImGui::SameLine();
        if (ImGui::Button("Array")) {
            jsonValue = json::array();
            changed = true;
        }
    } else {
        changed |= renderJsonValue(jsonValue, key, depth, &addTargets, &selectedTarget);
    }
    
    // 追加UIを表示（追加可能な場所がある場合のみ）
    if (!addTargets.empty()) {
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Text("Add New Element:");
        
        // 選択中のターゲットを表示
        if (selectedTarget < (int)addTargets.size() && selectedTarget >= 0) {
            ImGui::Text("Add to: %s", addTargets[selectedTarget].first.c_str());
        } else {
            ImGui::Text("Add to: (none selected)");
            selectedTarget = 0; // デフォルトで最初のターゲットを選択
        }
        
        if (selectedTarget < (int)addTargets.size()) {
            json* targetJson = addTargets[selectedTarget].second;
            std::string targetName = addTargets[selectedTarget].first;
            
            if (targetJson->is_object()) {
                // オブジェクトへの追加
                ImGui::Columns(3, nullptr, false);
                ImGui::SetColumnWidth(0, 120);
                ImGui::SetColumnWidth(1, 120);
                ImGui::SetColumnWidth(2, 80);
                
                bool enterPressed = ImGui::InputText("Key##newkey", newKeyBuffer, sizeof(newKeyBuffer), ImGuiInputTextFlags_EnterReturnsTrue);
                ImGui::NextColumn();
                
                const char* valueTypes[] = {"String", "Number", "Boolean", "Object", "Array"};
                ImGui::Combo("Type##valuetype", &selectedValueType, valueTypes, 5);
                ImGui::NextColumn();
                
                bool shouldAdd = ImGui::Button("Add##addobject") || enterPressed;
                ImGui::NextColumn();
                ImGui::Columns(1);
                
                // 値入力UI（型に応じて変更）
                if (handleValueInput(targetJson, newKeyBuffer, selectedValueType, shouldAdd, true)) {
                    changed = true;
                    // 要素が追加された場合、該当するTreeNodeを展開
                    expandTreeNodePath(targetName);
                }
                
            } else if (targetJson->is_array()) {
                // 配列への追加
                ImGui::Columns(2, nullptr, false);
                ImGui::SetColumnWidth(0, 120);
                ImGui::SetColumnWidth(1, 80);
                
                const char* valueTypes[] = {"String", "Number", "Boolean", "Object", "Array"};
                ImGui::Combo("Type##arrayvaluetype", &selectedValueType, valueTypes, 5);
                ImGui::NextColumn();
                
                bool shouldAdd = ImGui::Button("Add##addarray");
                // 配列の場合、Enterキーでも追加（フォーカスがComboにある場合）
                if (ImGui::IsKeyPressed(ImGuiKey_Enter)) {
                    shouldAdd = true;
                }
                ImGui::NextColumn();
                ImGui::Columns(1);
                
                // 値入力UI（配列用）
                if (handleValueInput(targetJson, "", selectedValueType, shouldAdd, false)) {
                    changed = true;
                    // 要素が追加された場合、該当するTreeNodeを展開
                    expandTreeNodePath(targetName);
                }
            }
        }
    }
    
    ImGui::PopID();
    return changed;
}

bool GraphGUI::renderJsonValue(json& value, const std::string& label, int depth, 
                               std::vector<std::pair<std::string, json*>>* targets, 
                               int* selectedTarget) {
    bool changed = false;
    
    ImGui::PushID((label + "_" + std::to_string(depth)).c_str());
    
    // インデントを追加
    for (int i = 0; i < depth; i++) {
        ImGui::Indent(20.0f);
    }
    
    if (value.is_object()) {
        // TreeNodeでオブジェクトを表示（開閉無効化）
        std::string nodeLabel = label + " (Object)";
        
        // 常に展開状態を維持し、三角アイコンを非表示
        bool nodeOpen = ImGui::TreeNodeEx(nodeLabel.c_str(), 
            ImGuiTreeNodeFlags_DefaultOpen | 
            ImGuiTreeNodeFlags_OpenOnArrow | 
            ImGuiTreeNodeFlags_OpenOnDoubleClick |
            ImGuiTreeNodeFlags_SpanAvailWidth);
        
        // クリック処理（選択用）
        if (ImGui::IsItemClicked() && targets && selectedTarget) {
            // このターゲットのインデックスを見つける
            for (size_t i = 0; i < targets->size(); ++i) {
                if ((*targets)[i].second == &value) {
                    *selectedTarget = (int)i;
                    break;
                }
            }
        }
        
        // DeleteボタンとTreeNode処理は元のまま
        if (depth > 0) {
            ImGui::SameLine();
            if (ImGui::SmallButton(("Delete##" + label + std::to_string(depth)).c_str())) {
                value = json();
                changed = true;
            }
        }
        
        if (nodeOpen) {
            renderJsonObject(value, depth + 1, targets, selectedTarget);
            ImGui::TreePop();
        }
        
    } else if (value.is_array()) {
        // TreeNodeで配列を表示（開閉無効化）
        std::string nodeLabel = label + " (Array)";
        
        // 常に展開状態を維持し、三角アイコンを非表示
        bool nodeOpen = ImGui::TreeNodeEx(nodeLabel.c_str(), 
            ImGuiTreeNodeFlags_DefaultOpen | 
            ImGuiTreeNodeFlags_OpenOnArrow | 
            ImGuiTreeNodeFlags_OpenOnDoubleClick |
            ImGuiTreeNodeFlags_SpanAvailWidth);
        
        // クリック処理（選択用）
        if (ImGui::IsItemClicked() && targets && selectedTarget) {
            // このターゲットのインデックスを見つける
            for (size_t i = 0; i < targets->size(); ++i) {
                if ((*targets)[i].second == &value) {
                    *selectedTarget = (int)i;
                    break;
                }
            }
        }
        
        // DeleteボタンとTreeNode処理は元のまま
        if (depth > 0) {
            ImGui::SameLine();
            if (ImGui::SmallButton(("Delete##" + label + std::to_string(depth)).c_str())) {
                value = json();
                changed = true;
            }
        }
        
        if (nodeOpen) {
            renderJsonArray(value, depth + 1, targets, selectedTarget);
            ImGui::TreePop();
        }
        
    } else {
        // プリミティブ値の編集（表示構成を統一）
        // インデントを追加してTreeNodeと同じ見た目にする
        std::string typeLabel;
        if (value.is_string()) {
            typeLabel = label + " (String)";
        } else if (value.is_number()) {
            typeLabel = label + " (Number)";
        } else if (value.is_boolean()) {
            typeLabel = label + " (Boolean)";
        } else {
            typeLabel = label + " (null)";
        }
        
        ImGui::Text("%s", typeLabel.c_str());
        
        if (depth > 0) {
            ImGui::SameLine();
            if (ImGui::SmallButton(("Delete##" + label + std::to_string(depth)).c_str())) {
                value = json();
                changed = true;
            }
        }
        
        // 値編集UI
        ImGui::Indent(20.0f);
        static char editBuffer[1024];
        if (value.is_string()) {
            strcpy_s(editBuffer, sizeof(editBuffer), value.get<std::string>().c_str());
            if (ImGui::InputText("##edit", editBuffer, sizeof(editBuffer))) {
                value = std::string(editBuffer);
                changed = true;
            }
        } else if (value.is_number()) {
            snprintf(editBuffer, sizeof(editBuffer), "%.6g", value.get<double>());
            if (ImGui::InputText("##edit", editBuffer, sizeof(editBuffer))) {
                try {
                    value = std::stod(editBuffer);
                    changed = true;
                } catch (...) {
                    // 無効な場合は文字列として扱う
                    value = std::string(editBuffer);
                    changed = true;
                }
            }
        } else if (value.is_boolean()) {
            bool boolVal = value.get<bool>();
            if (ImGui::Checkbox("##edit", &boolVal)) {
                value = boolVal;
                changed = true;
            }
        } else {
            ImGui::Text("(null)");
        }
        ImGui::Unindent(20.0f);
    }
    
    // インデントを元に戻す
    for (int i = 0; i < depth; i++) {
        ImGui::Unindent(20.0f);
    }
    
    ImGui::PopID();
    return changed;
}

void GraphGUI::renderJsonObject(json& obj, int depth, 
                                std::vector<std::pair<std::string, json*>>* targets, 
                                int* selectedTarget) {
    std::vector<std::string> keysToDelete;
    
    for (auto& [key, value] : obj.items()) {
        if (renderJsonValue(value, key, depth, targets, selectedTarget)) {
            // 値が変更された場合、nullになった値は削除
            if (value.is_null()) {
                keysToDelete.push_back(key);
            }
        }
    }
    
    // null値のキーを削除
    for (const auto& keyToDelete : keysToDelete) {
        obj.erase(keyToDelete);
    }
}

void GraphGUI::renderJsonArray(json& arr, int depth, 
                               std::vector<std::pair<std::string, json*>>* targets, 
                               int* selectedTarget) {
    std::vector<int> indicesToDelete;
    
    for (size_t i = 0; i < arr.size(); ++i) {
        if (renderJsonValue(arr[i], "[" + std::to_string(i) + "]", depth, targets, selectedTarget)) {
            // 値が変更された場合、nullになった値は削除対象に
            if (arr[i].is_null()) {
                indicesToDelete.push_back(i);
            }
        }
    }
    
    // null値のインデックスを削除（逆順で削除）
    for (auto it = indicesToDelete.rbegin(); it != indicesToDelete.rend(); ++it) {
        arr.erase(arr.begin() + *it);
    }
}

void GraphGUI::collectAddTargets(const json& value, std::vector<std::pair<std::string, json*>>& targets, const std::string& path, json* parentPtr) {
    // 渡されたポインタを使用（編集のため）
    json* mutableValue = parentPtr;
    
    if (value.is_object()) {
        targets.push_back({path + " (Object)", mutableValue});
        
        // オブジェクトの子要素も再帰的に処理
        for (const auto& [key, childValue] : value.items()) {
            json* childPtr = &((*mutableValue)[key]);
            collectAddTargets(childValue, targets, path + "." + key, childPtr);
        }
    } else if (value.is_array()) {
        targets.push_back({path + " (Array)", mutableValue});
        
        // 配列の子要素も再帰的に処理
        for (size_t i = 0; i < value.size(); ++i) {
            json* childPtr = &((*mutableValue)[i]);
            collectAddTargets(value[i], targets, path + "[" + std::to_string(i) + "]", childPtr);
        }
    }
}

bool GraphGUI::handleValueInput(json* targetJson, const char* keyBuffer, int valueType, bool shouldAdd, bool isObject) {
    static char valueBuffer[1024] = "";
    static bool boolValue = false;
    bool changed = false;
    
    // 値入力UI（型に応じて変更）
    switch (valueType) {
        case 0: // String
            ImGui::InputText("Value##input", valueBuffer, sizeof(valueBuffer));
            if (shouldAdd) {
                if (isObject && strlen(keyBuffer) > 0) {
                    (*targetJson)[keyBuffer] = std::string(valueBuffer);
                    changed = true;
                } else if (!isObject) {
                    targetJson->push_back(std::string(valueBuffer));
                    changed = true;
                }
            }
            break;
            
        case 1: // Number
            ImGui::InputText("Value (number)##input", valueBuffer, sizeof(valueBuffer));
            if (shouldAdd) {
                try {
                    double num = std::stod(valueBuffer);
                    if (isObject && strlen(keyBuffer) > 0) {
                        (*targetJson)[keyBuffer] = num;
                        changed = true;
                    } else if (!isObject) {
                        targetJson->push_back(num);
                        changed = true;
                    }
                } catch (...) {
                    // 無効な数値の場合は文字列として扱う
                    if (isObject && strlen(keyBuffer) > 0) {
                        (*targetJson)[keyBuffer] = std::string(valueBuffer);
                        changed = true;
                    } else if (!isObject) {
                        targetJson->push_back(std::string(valueBuffer));
                        changed = true;
                    }
                }
            }
            break;
            
        case 2: // Boolean
            ImGui::Checkbox("Value##boolInput", &boolValue);
            if (shouldAdd) {
                if (isObject && strlen(keyBuffer) > 0) {
                    (*targetJson)[keyBuffer] = boolValue;
                    changed = true;
                } else if (!isObject) {
                    targetJson->push_back(boolValue);
                    changed = true;
                }
            }
            break;
            
        case 3: // Object
            if (shouldAdd) {
                if (isObject && strlen(keyBuffer) > 0) {
                    (*targetJson)[keyBuffer] = json::object();
                    changed = true;
                } else if (!isObject) {
                    targetJson->push_back(json::object());
                    changed = true;
                }
            }
            break;
            
        case 4: // Array
            if (shouldAdd) {
                if (isObject && strlen(keyBuffer) > 0) {
                    (*targetJson)[keyBuffer] = json::array();
                    changed = true;
                } else if (!isObject) {
                    targetJson->push_back(json::array());
                    changed = true;
                }
            }
            break;
    }
    
    if (changed) {
        memset(valueBuffer, 0, sizeof(valueBuffer));
        boolValue = false;
    }
    
    return changed;
}

void GraphGUI::expandTreeNodePath(const std::string& targetName) {
    // TreeNodeが常に展開されているため、この機能は不要
    // 将来的に開閉機能を復活させる場合のために関数は残しておく
}
