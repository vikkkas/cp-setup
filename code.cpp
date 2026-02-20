#include <bits/stdc++.h>
using namespace std;

void print_graph(vector<vector<int>> adjacencyMatrix)
{
    for (int i = 1; i <= 4; i++)
    {
        cout << "Node : " << i << ", Neighbors: ";
        for (int j = 0; j <= 4; j++)
        {
            if (adjacencyMatrix[i][j] == 1)
            {
                cout << j << " ";
            }
        }
        cout << endl;
    }
}

void print_print_map(unordered_map<int, vector<int>> graph)
{
    for (auto node : graph)
    {
        cout << "Node: " << node.first << ", Neighbors: ";
        for (auto neighbor : node.second)
        {   
            cout << neighbor << " ";
        }
        cout << endl;
    }
}

vector<vector<int>> makeAdjacencyMatrix(vector<vector<int>> edgeList)
{
    vector<vector<int>> adjacencyMatrix(5, vector<int>(5, 0));

    for (int i = 0; i < edgeList.size(); i++)
    {
        int a = edgeList[i][0];
        int b = edgeList[i][1];

        adjacencyMatrix[a][b] = 1;
        adjacencyMatrix[b][a] = 1;
    }

    return adjacencyMatrix;
}

vector<vector<int>> makeAdjacencyList(vector<vector<int>> edgeList, int n)
{
    vector<vector<int>> adjacencyList(n);

    for (int i = 0; i < edgeList.size(); i++)
    {
        int a = edgeList[i][0];
        int b = edgeList[i][1];

        adjacencyList[a].push_back(b);
        // adjacencyList[b].push_back(a);  // Only for Undirected Graph
    }

    return adjacencyList;
}

void bfs(int source, vector<vector<int>> graph, int n)
{
    queue<int> q;
    vector<int> visited(n + 1, 0);

    q.push(source);
    visited[source] = 1;

    while (!q.empty())
    {
        int f = q.front();
        q.pop();
        cout << f << " ";

        for (int nbr : graph[f])
        {
            if (!visited[nbr])
            {
                visited[nbr] = 1;
                q.push(nbr);
            }
        }
    }
}

void dfs(int source, vector<vector<int>> graph, vector<int> &visited)
{
    cout << source << " ";
    visited[source] = 1;
    for (auto nbr : graph[source])
    {
        if (!visited[nbr])
        {
            visited[nbr] = 1;
            dfs(nbr, graph, visited);
        }
    }
}

bool cycleDetectionDFS(int source, int parent, unordered_map<int, vector<int>> &graph, vector<int> &visited)
{
    visited[source] = 1;
    for (int nbr : graph[source])
    {
        if (!visited[nbr])
        {
            if (cycleDetectionDFS(nbr, source, graph, visited))
                return true;
        }
        else if (nbr != parent)
        {
            return true;
        }
    }
    return false;
}

bool cycleDetectionBFS(int source, unordered_map<int, vector<int>> &graph, vector<int> &parent, vector<int> &visited)
{
    queue<int> q;

    q.push(source);
    visited[source] = 1;
    while (!q.empty())
    {
        int f = q.front();
        q.pop();
        for (int nbr : graph[f])
        {
            if (!visited[nbr])
            {
                q.push(nbr);
                visited[nbr] = 1;
                parent[nbr] = f;
            }
            else if (parent[f] != nbr)
            {
                return true;
            }
        }
    }
    return false;
}

bool cycleDAGDFS(int source, unordered_map<int, vector<int>> &graph, vector<int> &visited, vector<int> &currentPath)
{
    visited[source] = 1;
    currentPath[source] = 1;
    for (int nbr : graph[source])
    {
        if (!visited[nbr])
        {
            if (cycleDAGDFS(nbr, graph, visited, currentPath))
            {
                return true;
            }
        }
        else if (currentPath[nbr])
        {
            return true;
        }
    }
    currentPath[source] = 0;
    return false;
}

void topologicalSortBFS(vector<vector<int>> &graph)
{
    int n = graph.size();
    vector<int> indegree(n);
    vector<int> ans;
    queue<int> q;

    for (int i = 0; i < n; i++)
    {
        for (int &x : graph[i])
        {
            indegree[x]++;
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (indegree[i] == 0)
        {
            q.push(i);
        }
    }

    while (!q.empty())
    {
        int f = q.front();
        q.pop();
        cout << f << " ";
        for (int x : graph[f])
        {
            indegree[x]--;
            if (indegree[x] == 0)
            {
                q.push(x);
            }
        }
    }
}

void topologicalSortDFS(vector<vector<int>> &graph, int source, vector<int> &visited, deque<int> &ans)
{
    visited[source] = 1;

    for (int nbr : graph[source])
    {
        if (!visited[nbr])
        {
            topologicalSortDFS(graph, nbr, visited, ans);
        }
    }
    ans.push_front(source);
}

int main()
{
    vector<vector<int>> edgeList = {{0, 1}, {1, 2}, {2, 3}, {4, 5}, {5, 1}, {5, 2}};
    vector<vector<int>> graph = makeAdjacencyList(edgeList, 6);
    vector<int> visited(6,0);
    // vector<int> visited(4);
    // cout << cycleDetectionDFS(0,-1,graph,visited);

    // vector<int> visited(4);
    // vector<int> parent(4);

    // for(int i = 0; i < 4; i++){ // disconnected - nodes
    //     if(!visited[i]){
    //         if(cycleDetectionBFS(i,graph,visited,parent)) return true;
    //     }
    // }

    // topologicalSortBFS(graph);
    // cout << endl;

    // vector<int> visited(6);
    // deque<int> ans;
    // // topologicalSortDFS(graph, 0, visited, ans);
    // for (int i = 0; i < 6; i++) {
    //     if (!visited[i]) {
    //         topologicalSortDFS(graph, i, visited, ans);
    //     }
    // }
    // for (int a : ans)
    // {
    //     cout << a << " ";
    // }

    dfs(0,graph,visited);
    return 0;
}