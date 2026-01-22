#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <sstream>
#include <algorithm>
#include <utility>
#include <limits>
#include <functional>

using namespace std;

struct Node {
    long long value;
    Node* left;
    Node* right;
    explicit Node(long long v) : value(v), left(nullptr), right(nullptr) {}
};

static const long long INF = numeric_limits<long long>::max() / 4;
static const int MAX_EXACT_BONUS_REACHABLE = 20;      
static const char* UNREACHABLE_MSG = "IMPOSSIBLE";    


vector<string> tokenize(const string& line) {
    vector<string> tokens;
    string token;
    stringstream ss(line);
    while (ss >> token) tokens.push_back(token);
    return tokens;
}

static long long parseNonNegativeLL(const string& s) {
    size_t pos = 0;
    long long v = stoll(s, &pos);
    if (pos != s.size()) throw runtime_error("Invalid integer token");
    if (v < 0) throw runtime_error("Negative value not allowed");
    return v;
}

Node* parseTree(const vector<string>& tokens, size_t& index) {
    if (index >= tokens.size()) throw runtime_error("Unexpected end");

    const string& current = tokens[index++];

    if (current == "x" || current == "X") return nullptr;

    if (current != "(") throw runtime_error("Expected '(' or 'x'");

    if (index >= tokens.size()) throw runtime_error("Missing node value");
    long long value = parseNonNegativeLL(tokens[index++]);

    Node* root = new Node(value);
    root->left = parseTree(tokens, index);
    root->right = parseTree(tokens, index);

    if (index >= tokens.size() || tokens[index] != ")") throw runtime_error("Expected ')'");
    ++index;
    return root;
}

long long countApples(Node* root) {
    if (!root) return 0;
    long long here = (root->value > 0 ? 1LL : 0LL);
    return here + countApples(root->left) + countApples(root->right);
}


int treeHeightLevels(Node* root) {
    if (!root) return 0;
    return 1 + max(treeHeightLevels(root->left), treeHeightLevels(root->right));
}

void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}


struct DijkstraResult {
    vector<long long> dist;
    vector<int> parent; 
};

DijkstraResult dijkstraFrom(
    int source,
    const vector<vector<pair<int, long long>>>& graph
) {
    const int n = (int)graph.size();
    DijkstraResult res;
    res.dist.assign(n, INF);
    res.parent.assign(n, -1);

    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    res.dist[source] = 0;
    pq.push(make_pair(0LL, source));

    while (!pq.empty()) {
        pair<long long, int> top = pq.top(); pq.pop();
        long long curDist = top.first;
        int u = top.second;

        if (curDist != res.dist[u]) continue;

        for (const pair<int, long long>& edge : graph[u]) {
            int v = edge.first;
            long long w = edge.second;
            if (w < 0) throw runtime_error("Negative edge weight not allowed for Dijkstra");

            if (res.dist[u] + w < res.dist[v]) {
                res.dist[v] = res.dist[u] + w;
                res.parent[v] = u;
                pq.push(make_pair(res.dist[v], v));
            }
        }
    }

    return res;
}

vector<int> buildShortestPathNodes(int source, int target, const vector<int>& parent) {
    vector<int> path;
    int cur = target;
    while (cur != -1) {
        path.push_back(cur);
        if (cur == source) break;
        cur = parent[cur];
    }
    if (path.empty() || path.back() != source) return {};
    reverse(path.begin(), path.end());
    return path;
}


struct BonusSolution {
    long long travelTime;
    vector<int> route;
};

BonusSolution solveBonusExact(
    const vector<int>& reachableNodes,
    const vector<vector<pair<int, long long>>>& graph
) {
    const int k = (int)reachableNodes.size();
    if (k == 0) return { 0, {} };
    if (k == 1) return { 0, vector<int>(1, reachableNodes[0]) };

    
    int startIdx = -1;
    for (int i = 0; i < k; ++i) if (reachableNodes[i] == 0) { startIdx = i; break; }
    if (startIdx == -1) throw runtime_error("Start node 0 not reachableNodes");

    
    vector<vector<long long>> distK(k, vector<long long>(k, INF));
    vector<vector<int>> parentFromK(k); 

    for (int i = 0; i < k; ++i) {
        DijkstraResult dj = dijkstraFrom(reachableNodes[i], graph);
        parentFromK[i] = std::move(dj.parent);
        for (int j = 0; j < k; ++j) {
            distK[i][j] = dj.dist[reachableNodes[j]];
        }
    }

    
    const int FULL_MASK = (1 << k);
    vector<vector<long long>> dp(FULL_MASK, vector<long long>(k, INF));
    vector<vector<int>> prevLast(FULL_MASK, vector<int>(k, -1));

    const int startMask = (1 << startIdx);
    dp[startMask][startIdx] = 0;

    for (int mask = 0; mask < FULL_MASK; ++mask) {
        for (int last = 0; last < k; ++last) {
            if (!(mask & (1 << last))) continue;
            long long curCost = dp[mask][last];
            if (curCost >= INF) continue;

            for (int nxt = 0; nxt < k; ++nxt) {
                if (mask & (1 << nxt)) continue;
                long long w = distK[last][nxt];
                if (w >= INF) continue;

                int newMask = mask | (1 << nxt);
                long long newCost = curCost + w;
                if (newCost < dp[newMask][nxt]) {
                    dp[newMask][nxt] = newCost;
                    prevLast[newMask][nxt] = last;
                }
            }
        }
    }

    
    int allMask = FULL_MASK - 1;
    long long bestCost = INF;
    int bestEnd = -1;
    for (int last = 0; last < k; ++last) {
        if (dp[allMask][last] < bestCost) {
            bestCost = dp[allMask][last];
            bestEnd = last;
        }
    }
    if (bestEnd == -1 || bestCost >= INF) throw runtime_error("Bonus DP failed");

    
    vector<int> orderIdx;
    {
        int mask = allMask;
        int cur = bestEnd;
        while (cur != -1) {
            orderIdx.push_back(cur);
            int p = prevLast[mask][cur];
            mask ^= (1 << cur);
            cur = p;
        }
        reverse(orderIdx.begin(), orderIdx.end());
    }

    
    vector<int> fullRoute;
    fullRoute.push_back(reachableNodes[orderIdx[0]]);

    for (int t = 1; t < (int)orderIdx.size(); ++t) {
        int srcIdx = orderIdx[t - 1];
        int dstIdx = orderIdx[t];
        int srcNode = reachableNodes[srcIdx];
        int dstNode = reachableNodes[dstIdx];

        vector<int> segment = buildShortestPathNodes(srcNode, dstNode, parentFromK[srcIdx]);
        if (segment.empty()) throw runtime_error("Unreachable segment in bonus reconstruction");

        
        for (int i = 1; i < (int)segment.size(); ++i) fullRoute.push_back(segment[i]);
    }

    return { bestCost, fullRoute };
}


BonusSolution solveBonusGreedy(
    const vector<int>& reachableNodes,
    const vector<vector<pair<int, long long>>>& graph
) {
    const int n = (int)graph.size();
    vector<char> isReach(n, 0);
    for (int v : reachableNodes) isReach[v] = 1;

    vector<char> visited(n, 0);
    vector<int> route;
    route.push_back(0);
    visited[0] = 1;

    long long totalTravel = 0;
    int visitedCount = 1;
    int needVisit = (int)reachableNodes.size();
    int current = 0;

    while (visitedCount < needVisit) {
        DijkstraResult dj = dijkstraFrom(current, graph);

        int bestNext = -1;
        long long bestDist = INF;
        for (int v : reachableNodes) {
            if (!visited[v] && dj.dist[v] < bestDist) {
                bestDist = dj.dist[v];
                bestNext = v;
            }
        }
        if (bestNext == -1 || bestDist >= INF) break;

        vector<int> segment = buildShortestPathNodes(current, bestNext, dj.parent);
        if (segment.empty()) break;

        totalTravel += bestDist;
        for (int i = 1; i < (int)segment.size(); ++i) route.push_back(segment[i]);

        current = bestNext;
        visited[current] = 1;
        ++visitedCount;
    }

    return { totalTravel, route };
}

int main() {
    vector<Node*> forest; // so we can free in catch too
    try {
        int numberOfTrees = 0, numberOfPaths = 0;
        cin >> numberOfTrees >> numberOfPaths;
        cin.ignore();

        forest.assign(numberOfTrees, nullptr);

        
        for (int i = 0; i < numberOfTrees; ) {
            string line;
            getline(cin, line);
            if (line.find_first_not_of(" \t") == string::npos) continue;

            vector<string> tokens = tokenize(line);
            size_t index = 0;
            forest[i] = parseTree(tokens, index);
            ++i;
        }

        
        vector<vector<pair<int, long long>>> weightedAdjacencyList(numberOfTrees);
        for (int i = 0; i < numberOfPaths; ++i) {
            int u = 0, v = 0;
            long long travelTime = 0;
            cin >> u >> v >> travelTime;
            if (u < 0 || u >= numberOfTrees || v < 0 || v >= numberOfTrees)
                throw runtime_error("Edge out of range");

            weightedAdjacencyList[u].push_back(make_pair(v, travelTime));
            weightedAdjacencyList[v].push_back(make_pair(u, travelTime));
        }

       
        vector<char> reachable(numberOfTrees, 0);
        queue<int> bfsQueue;

        if (numberOfTrees > 0) {
            reachable[0] = 1;
            bfsQueue.push(0);

            while (!bfsQueue.empty()) {
                int current = bfsQueue.front(); bfsQueue.pop();
                for (const pair<int, long long>& edge : weightedAdjacencyList[current]) {
                    int neighbor = edge.first;
                    if (!reachable[neighbor]) {
                        reachable[neighbor] = 1;
                        bfsQueue.push(neighbor);
                    }
                }
            }
        }

       
        long long totalApples = 0;
        long long totalClimbTime = 0;
        bool hasUnreachableApples = false;

        for (int i = 0; i < numberOfTrees; ++i) {
            long long apples = countApples(forest[i]);
            int height = treeHeightLevels(forest[i]);
            long long timeForTree = 2LL * (long long)height;

            if (reachable[i]) {
                totalApples += apples;
                totalClimbTime += timeForTree;
            }
            else {
                if (apples > 0) hasUnreachableApples = true;
            }
        }

        if (hasUnreachableApples) {
            cout << UNREACHABLE_MSG << "\n";
            for (Node* t : forest) freeTree(t);
            return 0;
        }

        cout << totalApples << " " << totalClimbTime << "\n";

        
        vector<int> reachableNodes;
        reachableNodes.reserve(numberOfTrees);
        for (int i = 0; i < numberOfTrees; ++i) if (reachable[i]) reachableNodes.push_back(i);

        BonusSolution bonus;
        if ((int)reachableNodes.size() <= MAX_EXACT_BONUS_REACHABLE) {
            bonus = solveBonusExact(reachableNodes, weightedAdjacencyList);
        }
        else {
            bonus = solveBonusGreedy(reachableNodes, weightedAdjacencyList);
        }

        cout << bonus.travelTime << "\n";
        for (int i = 0; i < (int)bonus.route.size(); ++i) {
            if (i) cout << " -> ";
            cout << bonus.route[i];
        }
        cout << "\n";

        for (Node* t : forest) freeTree(t);
        return 0;
    }
    catch (...) {
        for (Node* t : forest) freeTree(t);
        return 0;
    }
}



