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
    
    // JSON編集用の選択状態
    int selectedJsonTarget = -1;
    std::string selectedJsonTargetName = "";
    
    // TreeNode展開状態管理用
    std::vector<std::string> treeNodesToExpand;
    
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
    
    // JSON編集ヘルパー関数
    bool renderJsonEditor(json& jsonValue, const std::string& key = "", int depth = 0);
    bool renderJsonValue(json& value, const std::string& label, int depth = 0, 
                        std::vector<std::pair<std::string, json*>>* targets = nullptr, 
                        int* selectedTarget = nullptr);
    void renderJsonObject(json& obj, int depth = 0, 
                         std::vector<std::pair<std::string, json*>>* targets = nullptr, 
                         int* selectedTarget = nullptr);
    void renderJsonArray(json& arr, int depth = 0, 
                        std::vector<std::pair<std::string, json*>>* targets = nullptr, 
                        int* selectedTarget = nullptr);
    void collectAddTargets(const json& value, std::vector<std::pair<std::string, json*>>& targets, const std::string& path, json* parentPtr = nullptr);
    bool handleValueInput(json* targetJson, const char* keyBuffer, int valueType, bool shouldAdd, bool isObject);
    void expandTreeNodePath(const std::string& targetName);  // TreeNode展開用
    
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
