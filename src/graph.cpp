#include "graph.h"
#include <algorithm>
#include <fstream>
#include <iostream>

void Graph::saveState() {
    GraphState state;
    state.nodes = nodes;
    state.edges = edges;
    state.nextNodeId = nextNodeId;
    
    undoStack.push_back(state);
    
    // 最大Undo数を超えた場合、古い状態を削除
    if (undoStack.size() > MAX_UNDO_LEVELS) {
        undoStack.pop_front();
    }
}

int Graph::addNode(const std::string& label) {
    saveState(); // 操作前の状態を保存
    
    Node node;
    node.id = nextNodeId++;
    node.label = label;
    nodes.push_back(node);
    return node.id;
}

bool Graph::removeNode(int id) {
    saveState(); // 操作前の状態を保存
    
    // エッジを先に削除
    edges.erase(std::remove_if(edges.begin(), edges.end(),
        [id](const Edge& edge) {
            return edge.from == id || edge.to == id;
        }), edges.end());
    
    // ノードを削除
    auto it = std::find_if(nodes.begin(), nodes.end(),
        [id](const Node& node) {
            return node.id == id;
        });
    
    if (it != nodes.end()) {
        nodes.erase(it);
        return true;
    }
    return false;
}

Node* Graph::getNode(int id) {
    auto it = std::find_if(nodes.begin(), nodes.end(),
        [id](const Node& node) {
            return node.id == id;
        });
    
    return (it != nodes.end()) ? &(*it) : nullptr;
}

bool Graph::addEdge(int from, int to) {
    // 自己ループチェック
    if (from == to) {
        return false;
    }
    
    // 既存エッジチェック（無向グラフなので両方向チェック）
    if (edgeExists(from, to) || edgeExists(to, from)) {
        return false;
    }
    
    // ノードの存在チェック
    if (!getNode(from) || !getNode(to)) {
        return false;
    }
    
    saveState(); // 操作前の状態を保存
    edges.push_back({from, to});
    return true;
}

bool Graph::removeEdge(int from, int to) {
    auto it = std::find_if(edges.begin(), edges.end(),
        [from, to](const Edge& edge) {
            return (edge.from == from && edge.to == to) ||
                   (edge.from == to && edge.to == from);  // 無向グラフなので両方向
        });
    
    if (it != edges.end()) {
        saveState(); // 操作前の状態を保存
        edges.erase(it);
        return true;
    }
    return false;
}

bool Graph::setNodeInfo(int id, const std::string& key, const json& value) {
    Node* node = getNode(id);
    if (node) {
        saveState(); // 操作前の状態を保存
        node->info[key] = value;
        return true;
    }
    return false;
}

bool Graph::removeNodeInfo(int id, const std::string& key) {
    Node* node = getNode(id);
    if (node && node->info.contains(key)) {
        saveState(); // 操作前の状態を保存
        node->info.erase(key);
        return true;
    }
    return false;
}

bool Graph::setNodeLabel(int id, const std::string& label) {
    Node* node = getNode(id);
    if (node && node->label != label) {
        saveState(); // 操作前の状態を保存
        node->label = label;
        return true;
    }
    return false;
}

bool Graph::renameNodeInfoKey(int id, const std::string& oldKey, const std::string& newKey) {
    Node* node = getNode(id);
    if (node && oldKey != newKey && !newKey.empty() && node->info.contains(oldKey)) {
        saveState(); // 操作前の状態を保存
        json value = node->info[oldKey];
        node->info.erase(oldKey);
        node->info[newKey] = value;
        return true;
    }
    return false;
}

json* Graph::getNodeInfo(int id, const std::string& key) {
    Node* node = getNode(id);
    if (node && node->info.contains(key)) {
        return &(node->info[key]);
    }
    return nullptr;
}

json Graph::toJson() const {
    json j;
    
    // ノード情報をJSONに変換
    j["nodes"] = json::array();
    for (const auto& node : nodes) {
        json nodeJson;
        nodeJson["id"] = node.id;
        nodeJson["label"] = node.label;
        if (!node.info.empty()) {
            nodeJson["info"] = node.info;
        }
        j["nodes"].push_back(nodeJson);
    }
    
    // エッジ情報をJSONに変換
    j["edges"] = json::array();
    for (const auto& edge : edges) {
        json edgeJson;
        edgeJson["from"] = edge.from;
        edgeJson["to"] = edge.to;
        j["edges"].push_back(edgeJson);
    }
    
    return j;
}

bool Graph::fromJson(const json& j) {
    try {
        clear();
        
        // ノードの読み込み
        if (j.contains("nodes") && j["nodes"].is_array()) {
            for (const auto& nodeJson : j["nodes"]) {
                Node node;
                node.id = nodeJson["id"];
                node.label = nodeJson["label"];
                
                if (nodeJson.contains("info")) {
                    node.info = nodeJson["info"];  // JSON型なので直接代入
                }
                
                nodes.push_back(node);
                nextNodeId = std::max(nextNodeId, node.id + 1);
            }
        }
        
        // エッジの読み込み
        if (j.contains("edges") && j["edges"].is_array()) {
            for (const auto& edgeJson : j["edges"]) {
                Edge edge;
                edge.from = edgeJson["from"];
                edge.to = edgeJson["to"];
                edges.push_back(edge);
            }
        }
        
        // ロード後はUndoスタックをクリア
        clearUndoHistory();
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "JSON parsing error: " << e.what() << std::endl;
        return false;
    }
}

bool Graph::saveToFile(const std::string& filename) const {
    try {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }
        
        json j = toJson();
        file << j.dump(2);  // インデント付きで出力
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "File save error: " << e.what() << std::endl;
        return false;
    }
}

bool Graph::loadFromFile(const std::string& filename) {
    try {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }
        
        json j;
        file >> j;
        file.close();
        
        return fromJson(j);
    } catch (const std::exception& e) {
        std::cerr << "File load error: " << e.what() << std::endl;
        return false;
    }
}

bool Graph::edgeExists(int from, int to) const {
    return std::find_if(edges.begin(), edges.end(),
        [from, to](const Edge& edge) {
            return edge.from == from && edge.to == to;
        }) != edges.end();
}

void Graph::clear() {
    nodes.clear();
    edges.clear();
    nextNodeId = 1;
    undoStack.clear(); // Undoスタックもクリア
}

bool Graph::undo() {
    if (undoStack.empty()) {
        return false;
    }
    
    // 最新の状態を取得して復元
    GraphState state = undoStack.back();
    undoStack.pop_back();
    
    nodes = state.nodes;
    edges = state.edges;
    nextNodeId = state.nextNodeId;
    
    return true;
}

bool Graph::canUndo() const {
    return !undoStack.empty();
}

void Graph::clearUndoHistory() {
    undoStack.clear();
}
