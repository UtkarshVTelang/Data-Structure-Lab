
#include <iostream>
using namespace std;

int graph[10][10];
int visited[10];
int n;

struct Edge
{
    int u, v, w;
};

Edge edges[50];
Edge temp[50];
int edgeCount = 0;

// BFS Traversal
void BFS(int start)
{
    int queue[10];
    int front = 0, rear = 0;

    for(int i = 1; i <= n; i++)
        visited[i] = 0;

    queue[rear++] = start;
    visited[start] = 1;

    cout << "BFS: ";

    while(front < rear)
    {
        int v = queue[front++];
        cout << v << " ";

        for(int i = 1; i <= n; i++)
        {
            if(graph[v][i] != 0 && visited[i] == 0)
            {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }
    }

    cout << endl;
}

// DFS Traversal
void DFS(int v)
{
    visited[v] = 1;
    cout << v << " ";

    for(int i = 1; i <= n; i++)
    {
        if(graph[v][i] != 0 && visited[i] == 0)
        {
            DFS(i);
        }
    }
}

// Dijkstra's Algorithm
void Dijkstra(int start, int end)
{
    int dist[10], used[10], parent[10];

    for(int i = 1; i <= n; i++)
    {
        dist[i] = 9999;
        used[i] = 0;
        parent[i] = -1;
    }

    dist[start] = 0;

    for(int i = 1; i <= n; i++)
    {
        int min = 9999;
        int u = -1;

        for(int j = 1; j <= n; j++)
        {
            if(used[j] == 0 && dist[j] < min)
            {
                min = dist[j];
                u = j;
            }
        }

        if(u == -1)
            break;

        used[u] = 1;

        for(int v = 1; v <= n; v++)
        {
            if(graph[u][v] != 0 && used[v] == 0)
            {
                if(dist[u] + graph[u][v] < dist[v])
                {
                    dist[v] = dist[u] + graph[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    if(dist[end] == 9999)
    {
        cout << "No delivery route available" << endl;
        return;
    }

    cout << "Shortest Delivery Distance: " << dist[end] << endl;

    cout << "Shortest Delivery Route: ";

    int path[10], count = 0;
    int v = end;

    while(v != -1)
    {
        path[count++] = v;
        v = parent[v];
    }

    for(int i = count - 1; i >= 0; i--)
        cout << path[i] << " ";

    cout << endl;
}

// Prim's Algorithm
void Prim()
{
    int selected[10] = {0};
    int total = 0;

    selected[1] = 1;

    cout << "Prim's Minimum Cost Network:" << endl;

    for(int i = 1; i < n; i++)
    {
        int min = 9999;
        int x = -1, y = -1;

        for(int j = 1; j <= n; j++)
        {
            if(selected[j] == 1)
            {
                for(int k = 1; k <= n; k++)
                {
                    if(graph[j][k] != 0 &&
                       selected[k] == 0 &&
                       graph[j][k] < min)
                    {
                        min = graph[j][k];
                        x = j;
                        y = k;
                    }
                }
            }
        }

        if(x == -1)
        {
            cout << "Network is disconnected" << endl;
            return;
        }

        cout << x << " - " << y << " : " << min << endl;

        selected[y] = 1;
        total = total + min;
    }

    cout << "Minimum Transportation Cost: " << total << endl;
}

// Merge Sort
void merge(int low, int mid, int high)
{
    int i = low;
    int j = mid + 1;
    int k = low;

    while(i <= mid && j <= high)
    {
        if(edges[i].w < edges[j].w)
            temp[k++] = edges[i++];
        else
            temp[k++] = edges[j++];
    }

    while(i <= mid)
        temp[k++] = edges[i++];

    while(j <= high)
        temp[k++] = edges[j++];

    for(int i = low; i <= high; i++)
        edges[i] = temp[i];
}

void mergeSort(int low, int high)
{
    if(low < high)
    {
        int mid = (low + high) / 2;

        mergeSort(low, mid);
        mergeSort(mid + 1, high);

        merge(low, mid, high);
    }
}

// Find function
int findRoot(int parent[], int i)
{
    while(parent[i] != i)
        i = parent[i];

    return i;
}

// Kruskal's Algorithm
void Kruskal()
{
    int parent[10];

    for(int i = 1; i <= n; i++)
        parent[i] = i;

    mergeSort(0, edgeCount - 1);

    int total = 0;
    int count = 0;

    cout << "Kruskal's Minimum Cost Network:" << endl;

    for(int i = 0; i < edgeCount; i++)
    {
        int a = findRoot(parent, edges[i].u);
        int b = findRoot(parent, edges[i].v);

        if(a != b)
        {
            cout << edges[i].u << " - "
                 << edges[i].v << " : "
                 << edges[i].w << endl;

            parent[a] = b;

            total = total + edges[i].w;
            count++;
        }

        if(count == n - 1)
            break;
    }

    if(count != n - 1)
    {
        cout << "Network is disconnected" << endl;
        return;
    }

    cout << "Minimum Transportation Cost: " << total << endl;
}

int main()
{
    int start, end;

    cout << "Enter number of delivery locations: ";
    cin >> n;

    cout << "Enter number of road connections: ";
    int m;
    cin >> m;

    // Initialize graph
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
            graph[i][j] = 0;
    }

    // Input road connections
    cout << "Enter source, destination and distance:" << endl;

    for(int i = 0; i < m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;

        graph[u][v] = w;
        graph[v][u] = w;
    }

    // Create edge list
    for(int i = 1; i <= n; i++)
    {
        for(int j = i + 1; j <= n; j++)
        {
            if(graph[i][j] != 0)
            {
                edges[edgeCount].u = i;
                edges[edgeCount].v = j;
                edges[edgeCount].w = graph[i][j];
                edgeCount++;
            }
        }
    }

    cout << "Enter starting warehouse: ";
    cin >> start;

    cout << "Enter destination delivery center: ";
    cin >> end;

    // BFS
    BFS(start);

    // DFS
    for(int i = 1; i <= n; i++)
        visited[i] = 0;

    cout << "DFS: ";
    DFS(start);
    cout << endl;

    // Shortest delivery route
    Dijkstra(start, end);

    // Minimum cost network
    Prim();

    Kruskal();

    return 0;
}
