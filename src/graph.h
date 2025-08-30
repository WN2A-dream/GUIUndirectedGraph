#pragma once
#include <vector>
#include <map>
#include <string>
#include <deque>
#include <json.hpp>

using json = nlohmann::json;

struct Node {
    int id;
    std::string label;
    json info;  // JSON型に変更して再帰的なデータ構造をサポート
    
    // GUI用の一時的な位置情報（保存されない）
    float x = 0.0f;
    float y = 0.0f;
    bool selected = false;
};

struct Edge {
    int from;
    int to;
};

class Graph {
private:
    std::vector<Node> nodes;
    std::vector<Edge> edges;
    int nextNodeId = 1;
    
    // Undo機能用
    struct GraphState {
        std::vector<Node> nodes;
        std::vector<Edge> edges;
        int nextNodeId;
    };
    
    std::deque<GraphState> undoStack;
    static const size_t MAX_UNDO_LEVELS = 100;
    
    void saveState();
    
public:
    Graph() = default;
    
    // ノード操作
    int addNode(const std::string& label);
    bool removeNode(int id);
    Node* getNode(int id);
    const std::vector<Node>& getNodes() const { return nodes; }
    
    // エッジ操作
    bool addEdge(int from, int to);
    bool removeEdge(int from, int to);
    const std::vector<Edge>& getEdges() const { return edges; }
    
    // ノード情報操作
    bool setNodeInfo(int id, const std::string& key, const json& value);
    bool removeNodeInfo(int id, const std::string& key);
    bool setNodeLabel(int id, const std::string& label);
    bool renameNodeInfoKey(int id, const std::string& oldKey, const std::string& newKey);
    json* getNodeInfo(int id, const std::string& key);  // 特定キーの値を取得
    
    // JSON操作
    json toJson() const;
    bool fromJson(const json& j);
    
    // ファイル操作
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    
    // Undo機能
    bool undo();
    bool canUndo() const;
    void clearUndoHistory();
    
    // ユーティリティ
    bool edgeExists(int from, int to) const;
    void clear();
};
