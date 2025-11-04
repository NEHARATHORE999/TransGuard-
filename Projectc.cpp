#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    double amount;
    string tx_id;
    string timestamp;
};

struct Transaction {
    string tx_id, from, to, timestamp;
    double amount;
};

class TransactionGraph {
public:
    unordered_map<string, int> acctToIndex;
    vector<string> indexToAcct;
    vector<vector<Edge>> adj, revAdj;
    int nextIndex = 0;

    int getIndex(const string &acct) {
        if (acctToIndex.count(acct)) return acctToIndex[acct];
        int idx = nextIndex++;
        acctToIndex[acct] = idx;
        indexToAcct.push_back(acct);
        adj.emplace_back();
        revAdj.emplace_back();
        return idx;
    }

    void addTransaction(const Transaction &t) {
        int u = getIndex(t.from);
        int v = getIndex(t.to);
        Edge e{v, t.amount, t.tx_id, t.timestamp};
        adj[u].push_back(e);
        Edge re{u, t.amount, t.tx_id, t.timestamp};
        revAdj[v].push_back(re);
    }

    int V() const { return nextIndex; }
};

// ---------- Kosaraju SCC ----------
void dfs1(int u, const vector<vector<Edge>> &adj, vector<int> &vis, vector<int> &order) {
    vis[u] = 1;
    for (auto &e : adj[u])
        if (!vis[e.to])
            dfs1(e.to, adj, vis, order);
    order.push_back(u);
}

void dfs2(int u, const vector<vector<Edge>> &revAdj, vector<int> &comp, int cid, vector<int> &compId) {
    comp.push_back(u);
    compId[u] = cid;
    for (auto &e : revAdj[u])
        if (compId[e.to] == -1)
            dfs2(e.to, revAdj, comp, cid, compId);
}

vector<vector<int>> kosarajuSCC(const TransactionGraph &G) {
    int n = G.V();
    vector<int> vis(n, 0), order;
    for (int i = 0; i < n; ++i)
        if (!vis[i])
            dfs1(i, G.adj, vis, order);
    reverse(order.begin(), order.end());

    vector<int> compId(n, -1);
    vector<vector<int>> comps;
    int cid = 0;
    for (int v : order)
        if (compId[v] == -1) {
            vector<int> comp;
            dfs2(v, G.revAdj, comp, cid, compId);
            comps.push_back(move(comp));
            cid++;
        }
    return comps;
}

// ---------- Analyze SCC ----------
pair<double, double> analyzeComponent(const TransactionGraph &G, const vector<int> &comp) {
    unordered_set<int> nodes(comp.begin(), comp.end());
    long long edgesCount = 0;
    double totalVolume = 0.0;
    for (int u : comp) {
        for (auto &e : G.adj[u]) {
            if (nodes.count(e.to)) {
                edgesCount++;
                totalVolume += e.amount;
            }
        }
    }
    int n = comp.size();
    double possibleEdges = (double)n * (n - 1);
    double density = possibleEdges > 0 ? (double)edgesCount / possibleEdges : 0.0;
    return make_pair(density, totalVolume);
}

// ---------- Cycle Detection ----------
void dfsCycles(int u, int start, const TransactionGraph &G, vector<int> &stack, vector<int> &inStack,
               vector<vector<int>> &cycles, int maxLen) {
    inStack[u] = 1;
    stack.push_back(u);

    if ((int)stack.size() > maxLen) {
        stack.pop_back();
        inStack[u] = 0;
        return;
    }

    for (auto &e : G.adj[u]) {
        int v = e.to;
        if (v == start && stack.size() >= 2) {
            cycles.push_back(stack);
        } else if (!inStack[v] && v > start) {
            dfsCycles(v, start, G, stack, inStack, cycles, maxLen);
        }
    }

    stack.pop_back();
    inStack[u] = 0;
}

vector<vector<int>> enumerateCycles(const TransactionGraph &G, int maxLen = 6) {
    int n = G.V();
    vector<vector<int>> allCycles;
    vector<int> inStack(n, 0), stack;
    for (int s = 0; s < n; ++s)
        dfsCycles(s, s, G, stack, inStack, allCycles, maxLen);
    return allCycles;
}

// ---------- BFS Shortest Path ----------
vector<int> bfsShortestPath(const TransactionGraph &G, int src, int tgt) {
    int n = G.V();
    vector<int> par(n, -1);
    queue<int> q;
    q.push(src);
    par[src] = src;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == tgt) break;
        for (auto &e : G.adj[u]) {
            int v = e.to;
            if (par[v] == -1) {
                par[v] = u;
                q.push(v);
            }
        }
    }

    if (par[tgt] == -1) return {};

    vector<int> path;
    for (int cur = tgt; cur != par[cur]; cur = par[cur]) path.push_back(cur);
    path.push_back(src);
    reverse(path.begin(), path.end());
    return path;
}

// ---------- Load CSV ----------
vector<Transaction> loadTransactionsFromCSV(const string &filename) {
    ifstream fin(filename);
    vector<Transaction> out;
    if (!fin.is_open()) {
        cerr << "Failed to open file: " << filename << "\n";
        return out;
    }

    string line;
    bool headerSkipped = false;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        if (!headerSkipped && (line.find("tx_id") != string::npos)) {
            headerSkipped = true;
            continue;
        }

        stringstream ss(line);
        vector<string> toks;
        string cur;
        while (getline(ss, cur, ',')) toks.push_back(cur);
        if (toks.size() < 5) continue;

        Transaction t;
        t.tx_id = toks[0];
        t.from = toks[1];
        t.to = toks[2];
        try { t.amount = stod(toks[3]); } catch (...) { t.amount = 0.0; }
        t.timestamp = toks[4];
        out.push_back(t);
    }

    fin.close();
    return out;
}

// ---------- MAIN ----------
int main(int argc, char **argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Transaction> transactions;
    if (argc >= 2)
        transactions = loadTransactionsFromCSV(argv[1]);
    else {
        cout << "Running demo dataset...\n";
        transactions = {
            {"t1","A","B","2025-10-01T10:00:00Z",1000.0},
            {"t2","B","C","2025-10-01T10:05:00Z",900.0},
            {"t3","C","A","2025-10-01T10:15:00Z",850.0},
            {"t4","D","E","2025-10-01T11:00:00Z",200.0},
            {"t5","E","F","2025-10-01T11:05:00Z",180.0},
            {"t6","F","D","2025-10-01T11:10:00Z",170.0},
            {"t7","X","Y","2025-10-02T09:00:00Z",10.0},
            {"t8","Y","Z","2025-10-02T09:30:00Z",10.0},
            {"t9","Z","X","2025-10-02T09:45:00Z",10.0},
            {"t10","A","G","2025-10-02T10:00:00Z",50.0},
            {"t11","B","G","2025-10-02T10:05:00Z",30.0},
        };
    }

    TransactionGraph G;
    for (auto &t : transactions)
        G.addTransaction(t);

    cout << "Graph built with " << G.V() << " accounts.\n";

    auto comps = kosarajuSCC(G);
    cout << "Found " << comps.size() << " strongly connected components.\n";

    double densityThreshold = 0.25, volumeThreshold = 500.0;
    vector<int> suspicious;

    for (int i = 0; i < (int)comps.size(); i++) {
        pair<double,double> result = analyzeComponent(G, comps[i]);
        double density = result.first;
        double totalVolume = result.second;
        cout << "SCC " << i << " | size=" << comps[i].size()
             << " | density=" << density
             << " | totalVolume=" << totalVolume << "\n";
        if (comps[i].size() >= 2 && (density >= densityThreshold || totalVolume >= volumeThreshold))
            suspicious.push_back(i);
    }

    auto cycles = enumerateCycles(G, 6);
    cout << "\nDetected " << cycles.size() << " cycles (max length 6).\n";

    vector<pair<int,int>> deg;
    for (int i = 0; i < G.V(); ++i)
        deg.push_back({(int)G.adj[i].size() + (int)G.revAdj[i].size(), i});
    sort(deg.rbegin(), deg.rend());

    cout << "\nTop hub accounts:\n";
    for (int i = 0; i < min(5, (int)deg.size()); ++i)
        cout << G.indexToAcct[deg[i].second] << " (degree=" << deg[i].first << ")\n";

    return 0;
}
