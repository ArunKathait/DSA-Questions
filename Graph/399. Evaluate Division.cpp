***********************************************APPROACH 1st(DFS)*********************************************************

class Solution {// TIME COMPLEXITY: O(V + E)                SPACE COMPLEXITY: O(V + E)
public:
    void dfs(string source, string destination, unordered_map<string,vector<pair<string,double>>>& adj, unordered_set<string>& visited, double product, double &ans)
    {
        // If we have already visited this node,
        // return to avoid getting stuck in a cycle.
        if(visited.find(source) != visited.end())
        {
            return;
        }

        // If source and destination are same,
        // we have successfully found our destination.
        // The current product is our final answer.
        if(source == destination)
        {
            ans = product;
            return;
        }

        // Mark the current node as visited
        // so that we don't visit it again.
        visited.insert(source);

        // Explore all the neighboring nodes
        // connected to the current source.
        for(auto &neighbor : adj[source])
        {
            string next = neighbor.first; // Next variable
            double cost = neighbor.second; // Edge weight

            // Move to the next node.
            // Multiply the current product with edge weight
            // to maintain the division result along the path.
            dfs(next, destination, adj, visited, product * cost, ans);
        }
    }

    vector<double> calcEquation(vector<vector<string>>& equations,vector<double>& values,
        vector<vector<string>>& queries)
    {
        int n = equations.size();

        // Adjacency list:
        // Each node stores its neighboring node
        // along with the corresponding division value.
        unordered_map<string,vector<pair<string,double>>> adj;

        // Build the weighted graph.
        for(int i = 0; i < n; i++)
        {
            string u = equations[i][0];
            string v = equations[i][1];
            double cost = values[i];

            // If u / v = cost
            // Add edge u -> v with weight cost.
            adj[u].push_back({v, cost});

            // Reverse edge:
            // v / u = 1 / cost.
            adj[v].push_back({u, 1.0 / cost});
        }

        vector<double> result;

        // Process each query independently.
        for(auto &x : queries)
        {
            string source = x[0];
            string destination = x[1];

            // Initially, no division has been performed.
            // Therefore, product starts with 1.
            double product = 1.0;

            // Default answer:
            // -1 means destination is unreachable
            // or one of the variables is unknown.
            double ans = -1.0;

            // Each query needs a fresh visited set.
            unordered_set<string> visited;

            // Check whether source exists in the graph.
            if(adj.find(source) != adj.end() && adj.find(destination) != adj.end())
            {
                // Start DFS from source to destination.
                dfs(source, destination, adj,visited, product, ans);
            }

            // Store the answer for the current query.
            result.push_back(ans);
        }

        return result;
    }
};

/*

┌────────────────────────────────────────────────┐
│           399. EVALUATE DIVISION               │
├────────────────────────────────────────────────┤
│ PATTERN: Weighted Graph + DFS                  │
│                                                │
│ 1. GRAPH CONSTRUCTION                          │
│    If a / b = 2                                │
│                                                │
│    a -> b (2.0)                                │
│    b -> a (1.0 / 2.0 = 0.5)                    │
│                                                │
│    Store graph using:                          │
│    unordered_map<string,                       │
│       vector<pair<string,double>>> adj;        │
│                                                │
│ 2. DFS PARAMETERS                              │
│    source, destination -> Current and target   │
│    visited -> Avoid revisiting nodes           │
│    product -> Running multiplication           │
│    ans -> Final division result                │
│                                                │
│ 3. INITIAL VALUES                              │
│    product = 1.0                               │
│    ans = -1.0                                  │
│                                                │
│ 4. DFS LOGIC                                   │
│    a. If source already visited -> return      │
│    b. If source == destination:                │
│          ans = product                         │
│          return                                │
│    c. Mark source as visited                   │
│    d. Explore every neighbor                   │
│    e. Multiply product * edge cost             │
│    f. If ans != -1.0 -> stop further DFS       │
│                                                │
│ 5. WHY MULTIPLICATION?                         │
│    a / b = 2                                   │
│    b / c = 3                                   │
│                                                │
│    a / c = (a / b) * (b / c)                   │
│          = 2 * 3 = 6                           │
│                                                │
│ 6. EDGE CASES                                  │
│    Unknown source/destination -> -1.0          │
│    source == destination -> 1.0                │
│    No connecting path -> -1.0                  │
│                                                │
│ 7. COMPLEXITY                                  │
│    Graph construction : O(E)                   │
│    Each query         : O(V + E)               │
│    Space              : O(V + E)               │
└────────────────────────────────────────────────┘

*/

*****************************************APPROACH 2nd(BFS)**************************************************************

class Solution {// // TIME COMPLEXITY: O(V + E)                SPACE COMPLEXITY: O(V + E)
public:
    void bfs(string source, string destination, unordered_map<string,vector<pair<string,double>>>& adj, unordered_set<string>& visited, double product, double &ans)
    {
        // Queue stores:
        // first  -> Current node
        // second -> Product calculated from source to current node
        queue<pair<string,double>> q;

        // Initially, we are at the source node.
        // No edge has been traversed, so product = 1.0.
        q.push({source, product});

        // Mark source as visited to avoid revisiting it.
        visited.insert(source);

        // Continue BFS until the queue becomes empty.
        while(!q.empty())
        {
            // Get the front element from the queue.
            auto curr = q.front();
            q.pop();

            // Extract current node and its accumulated product.
            string node = curr.first;
            double product = curr.second;

            // If current node is the destination,
            // we have found the required division result.
            if(node == destination)
            {
                ans = product;
                return;
            }

            // Explore all neighbors of the current node.
            for(auto &neighbor : adj[node])
            {
                // Get the neighboring variable.
                string next = neighbor.first;

                // Get the division value of current node / next node.
                double cost = neighbor.second;

                // Visit only those neighbors that are not visited.
                if(visited.find(next) == visited.end())
                {
                    // Mark neighbor as visited before adding it to queue.
                    visited.insert(next);

                    // Calculate the new product for this path.
                    // Previous product * current edge weight.
                    double newProduct = product * cost;

                    // Push the next node along with its updated product.
                    q.push({next, newProduct});
                }
            }
        }

        // If destination is not found, ans remains -1.0.
    }

    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values,
        vector<vector<string>>& queries)
    {
        // Number of given equations.
        int n = equations.size();

        // Adjacency list:
        // Key   -> Variable
        // Value -> Neighboring variable and its division weight.
        unordered_map<string,vector<pair<string,double>>> adj;

        // Construct the weighted graph using given equations.
        for(int i = 0; i < n; i++)
        {
            string u = equations[i][0];
            string v = equations[i][1];
            double cost = values[i];

            // If u / v = cost,
            // create a directed edge from u to v with weight cost.
            adj[u].push_back({v, cost});

            // Reverse relationship:
            // v / u = 1.0 / cost.
            // Create the reverse directed edge.
            adj[v].push_back({u, 1.0 / cost});
        }

        // Stores the answer for every query.
        vector<double> result;

        // Process each query independently.
        for(auto &x : queries)
        {
            // Extract source and destination from the query.
            string source = x[0];
            string destination = x[1];

            // Initially, product is 1 because no edge is traversed.
            double product = 1.0;

            // Default answer is -1.0.
            // It remains -1 if no valid path exists.
            double ans = -1.0;

            // Every query needs its own visited set.
            unordered_set<string> visited;

            // Check whether both variables exist in the graph.
            if(adj.find(source) != adj.end() && adj.find(destination) != adj.end())
            {
                // Start BFS from source to destination.
                bfs(source, destination, adj, visited, product, ans);
            }

            // Store the answer of the current query.
            result.push_back(ans);
        }

        // Return answers of all queries.
        return result;
    }
};

/*

┌──────────────────────────────────────────────────┐
│           399. EVALUATE DIVISION                 │
├──────────────────────────────────────────────────┤
│ PATTERN       : Weighted Graph                   │
│ APPROACH      : BFS                              │
│ DATA STRUCTURE: Adjacency List + Queue           │
│                                                  │
│ 1. GRAPH CONSTRUCTION                            │
│    Given: a / b = 2                              │
│                                                  │
│    a -> b : 2.0                                  │
│    b -> a : 1.0 / 2.0 = 0.5                      │
│                                                  │
│    Store: adj[u] = {v, cost}                     │
│                                                  │
│ 2. BFS INITIALIZATION                            │
│    Queue stores:                                 │
│    {currentNode, accumulatedProduct}             │
│                                                  │
│    queue<pair<string,double>> q;                 │
│    q.push({source, 1.0});                        │
│    visited.insert(source);                       │
│                                                  │
│    product = 1.0  -> No edge traversed yet       │
│    ans = -1.0     -> Default if no path exists   │
│                                                  │
│ 3. BFS TRAVERSAL                                 │
│    a. Extract front node and product.            │
│    b. Remove it from the queue.                  │
│    c. Check if node == destination.              │
│       If yes, ans = product and return.          │
│    d. Explore all neighboring nodes.             │
│    e. Skip already visited neighbors.            │
│    f. Mark next node as visited.                 │
│    g. Calculate updated product:                 │
│                                                  │
│       newProduct = product * cost                │
│                                                  │
│    h. Push {next, newProduct} into queue.        │
│                                                  │
│ 4. WHY MULTIPLICATION?                           │
│    Given:                                        │
│    a / b = 2                                     │
│    b / c = 3                                     │
│    c / d = 4                                     │
│                                                  │
│    a / d = 2 * 3 * 4 = 24                        │
│                                                  │
│ 5. EDGE CASES                                    │
│    Unknown source      -> -1.0                   │
│    Unknown destination -> -1.0                   │
│    source == destination -> 1.0                  │
│    No connecting path  -> -1.0                   │
│                                                  │
│ 6. COMPLEXITY                                    │
│    Graph construction : O(E)                     │
│    Each BFS query     : O(V + E)                 │
│    Graph space        : O(V + E)                 │
│    BFS auxiliary space: O(V)                     │
├──────────────────────────────────────────────────┤
│ KEY IDEA:                                        │
│ BFS finds a path from source to destination.     │
│ Each queue entry carries its own accumulated     │
│ product. Multiply edge weights while traversing  │
│ to calculate the division result.                │
└──────────────────────────────────────────────────┘

*/
