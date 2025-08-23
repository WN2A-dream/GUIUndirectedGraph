#pragma once
#include "graph.h"
#include <imgui.h>
#include <string>

#ifdef _WIN32
#include <windows.h>
#include <commdlg.h>
#endif

class GraphGUI {
private:
    Graph graph;
    bool showNodeEditor = false;
    int selectedNodeId = -1;
    std::string filename = "";  // 初期状態は空文字列
    std::string statusMessage = "";
    bool isModified = false;  // ファイルの変更状態を追跡
    
    // ドラッグ&ドロップ用
    bool isDragging = false;
    int dragFromNodeId = -1;
    ImVec2 dragStartPos;
    ImVec2 dragEndPos;
    
    // キャンバス位置管理
    ImVec2 canvasPos = ImVec2(0, 0);
    
    // アニメーション用
    struct NodeAnimation {
        int nodeId;
        ImVec2 startPos;
        ImVec2 targetPos;
        float animationTime;
        float duration;
        bool isActive;
    };
    
    struct NodeCreationAnimation {
        int nodeId;
        float animationTime;
        float duration;
        bool isActive;
    };
    
    std::vector<NodeAnimation> nodeAnimations;
    std::vector<NodeCreationAnimation> creationAnimations;
    
    // ノードのレイアウト管理
    void arrangeNodesInCircle();
    void updateAnimations(float deltaTime);
    void setupDarkTheme();
    void setupFonts();
    void drawNode(Node& node, ImVec2 pos, bool isHovered = false);
    void drawEdge(const Edge& edge);
    bool isPointInNode(ImVec2 point, ImVec2 nodePos, float nodeRadius = 35.0f);
    int getNodeAtPosition(ImVec2 pos);
    
    // ファイルダイアログ
    std::string openFileDialog();
    std::string saveFileDialog();
    
    // ファイル変更状態管理
    void markAsModified();
    void markAsSaved();
    
public:
    GraphGUI() = default;
    
    void render();
    bool isRunning() const;
    
private:
    void renderMainCanvas();
    void renderNodeEditor();
    void renderMenuBar();
    void showStatus(const std::string& message);
};
