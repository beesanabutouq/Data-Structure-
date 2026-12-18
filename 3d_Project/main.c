// Beesan Azmi Abotouq
//1230819
//sec 1
//Dr. Alaa Hasheesh

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_CITIES 60
#define MAX_NAME 50
#define INF 1000000

int bfsDist[MAX_CITIES + 1];
int dijkstraDist[MAX_CITIES + 1];

int bfsParent[MAX_CITIES + 1];
int dijkstraParent[MAX_CITIES + 1];

int sourceIndex = 0;
double bfsTime = 0;
double dijkstraTime = 0;

typedef struct Edge  //the structer of the edge
{
    int dest;
    int weight;
    struct Edge* next;
} Edge;

typedef struct Vertex  //the structer of vertex
{
    char name[MAX_NAME];
    Edge* head;
} Vertex;
typedef struct Graph  //the structure of Graph
{
    int numVertices;
    Vertex vertices[MAX_CITIES];// max number of cities = 60 which is the size of the graph
} Graph;

Graph* createGraph()  //fun to creation the graph
{
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->numVertices = 0;

    for (int i = 0; i < MAX_CITIES; i++)
    {
        graph->vertices[i].head = NULL;
    }

    return graph;
}
int findCity(Graph* graph, char* name)  //function to find city
{
    for (int i = 1; i <= graph->numVertices; i++)
    {
        if (strcmp(graph->vertices[i].name, name) == 0)
            return i;
    }
    return -1;
}
int addCity(Graph* graph, char* name)  //adding city to the graph
{
    int index = findCity(graph, name);
    if (index != -1)
        return index;

    graph->numVertices++;
    strcpy(graph->vertices[graph->numVertices].name, name);
    graph->vertices[graph->numVertices].head = NULL;

    return graph->numVertices;
}
void addEdge(Graph* graph, char* city_1, char* dest, int weight)  // to adding edge on the graph
{
//to find the city if it found but if it not found i'll add it and return it's index
    int city_1Index = addCity(graph, city_1);
    int destIndex = addCity(graph, dest);

    Edge* newEdge = (Edge*)malloc(sizeof(Edge));
    newEdge->dest = destIndex;// to reserving the index not the name
    newEdge->weight = weight;
    newEdge->next = graph->vertices[city_1Index].head;
    graph->vertices[city_1Index].head = newEdge;
//adding edge to seconed time since we dealing with undirected graph
    newEdge = (Edge*)malloc(sizeof(Edge));
    newEdge->dest = city_1Index;
    newEdge->weight = weight;
    newEdge->next = graph->vertices[destIndex].head;
    graph->vertices[destIndex].head = newEdge;
}
void printGraph(Graph* graph)  // to print the graph
{
    for (int i = 1; i <= graph->numVertices; i++)
    {
        printf("%s:", graph->vertices[i].name);
        Edge* temp = graph->vertices[i].head;
        while (temp != NULL)
        {
            printf(" -> %s (%d)",
            graph->vertices[temp->dest].name,temp->weight);
            temp = temp->next;
        }
        printf("\n");
    }
}
void loadCitiesFromFile(Graph* graph)  // to read cities from file
{
    FILE* file = fopen("cities.txt", "r");
    if (!file)
    {
        printf("Cannot open file \n");
        return;
    }

    char line[150];
    while (fgets(line, sizeof(line), file))
    {
        line[strcspn(line, "\n")] = 0;

        char* src = strtok(line, "#");
        char* dest = strtok(NULL, "#");
        char* weightStr = strtok(NULL, "#");

        if (src && dest && weightStr)
        {
            int weight = atoi(weightStr);
            addEdge(graph, src, dest, weight);
        }
    }

    fclose(file);
    printf("Cities loaded successfully! Total cities: %d\n", graph->numVertices);
    printf("\n**********************\n");
}
void BFS(Graph* graph, int src)  // function to find BFS
{
    clock_t start = clock();

    int visited[MAX_CITIES + 1];//to avoid visiting same city more than one time
    int queue[MAX_CITIES + 1];
    int front = 0, rear = 0;

    for (int i = 1; i <= graph->numVertices; i++){
        visited[i] = 0;
        bfsDist[i] = INF;
        bfsParent[i] = -1;
    }

    visited[src] = 1;
    bfsDist[src] = 0;
    queue[rear++] = src;

    while (front < rear)
    {
        int u = queue[front++];

        Edge* temp = graph->vertices[u].head;
        while (temp)
        {
            int v = temp->dest;

            if (!visited[v])
            {
                visited[v] = 1;
                bfsDist[v] = bfsDist[u] + 1;
                bfsParent[v] = u;
                queue[rear++] = v;
            }
            temp = temp->next;
        }
    }

    clock_t end = clock();
    bfsTime = (double)(end - start) / CLOCKS_PER_SEC;//to find the time on the second
}
int minDistance(int visited[], int dist[], int n)  // to find the min distance due to index
{
    int min = INF, index = -1;

    for (int i = 1; i <= n; i++)
    {
        if (!visited[i] && dist[i] < min)  // to find the city wich not visited
        {
            min = dist[i];
            index = i;
        }
    }
    return index;
}
void Dijkstra(Graph* graph, int src)
{
    clock_t start = clock();// find the time(sec)

    int visited[MAX_CITIES + 1];

    for (int i = 1; i <= graph->numVertices; i++)
    {
        dijkstraDist[i] = INF;
        dijkstraParent[i] = -1;
        visited[i] = 0;
    }

    dijkstraDist[src] = 0;

    for (int count = 1; count <= graph->numVertices; count++)
    {
        int u = minDistance(visited, dijkstraDist, graph->numVertices);
        if (u == -1) break;

        visited[u] = 1;

        Edge* temp = graph->vertices[u].head;
        while (temp)
        {
            int v = temp->dest;
            int w = temp->weight;

            if (!visited[v] && dijkstraDist[u] + w < dijkstraDist[v])  // to relaxation
            {
                dijkstraDist[v] = dijkstraDist[u] + w;
                dijkstraParent[v] = u;
            }
            temp = temp->next;
        }
    }

    clock_t end = clock();
    dijkstraTime = (double)(end - start) / CLOCKS_PER_SEC;
}
void enterSourceCity(Graph* graph){
    char sourceName[MAX_NAME];

    printf("Enter source city: ");
    fgets(sourceName, sizeof(sourceName), stdin);
    sourceName[strcspn(sourceName, "\n")] = '\0';

    sourceIndex = findCity(graph, sourceName);
    if (sourceIndex == -1){
        printf("City not found!\n");
        return;
    }
    BFS(graph, sourceIndex);
    Dijkstra(graph, sourceIndex);
    printf("Algorithms executed successfully.\n");
    printf("BFS Time: %f seconds\n", bfsTime);
    printf("Dijkstra Time: %f seconds\n", dijkstraTime);
}
void printPath(int parent[], Graph* graph, int dest)  // function to print path
{
    if (dest == -1)
    {
        printf("No path found.\n");
        return;
    }

    int path[MAX_CITIES + 1];
    int count = 0;

    int current = dest;
    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    printf("\n Path:\n ");
    for (int i = count - 1; i >= 0; i--)
    {
        printf("%s", graph->vertices[path[i]].name);
        if (i != 0) printf(" -> ");
    }
    printf("\n");
}

int getEdgeWeight(Graph* graph, int from, int to)   // function to find the distance between 2 cities
{
    Edge* temp = graph->vertices[from].head;
    while (temp)
    {
        if (temp->dest == to) return temp->weight;
        temp = temp->next;
    }
    return -1;
}

void printPathWithDistances(int parent[], int dist[], Graph* graph, int dest)  // function to implementation the distance between 2 cities
{
    if (dest == -1)
    {
        printf("No path found.\n");
        return;
    }

    int path[MAX_CITIES + 1];
    int count = 0;
    int current = dest;
    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    printf("Path with distances:\n");
    int totalDistance = 0;
    for (int i = count - 1; i > 0; i--)
    {
        int weight = getEdgeWeight(graph, path[i], path[i - 1]);
        printf("%s -> %s : %d km\n", graph->vertices[path[i]].name,
               graph->vertices[path[i - 1]].name,
               weight);
        totalDistance += weight;
    }
    printf("Total distance: %d km\n", totalDistance);
}
void savePathToFile(int parent[], Graph* graph, int dest)
{
    // save paths directly to "shortest_path.txt"
    FILE* file = fopen("shortest_path.txt", "w");
    if (!file)
    {
        printf("Cannot open this file for writing.\n");
        return;
    }

    if (dest == -1)
    {
        fprintf(file, "No path found.\n");
        fclose(file);
        return;
    }

    int path[MAX_CITIES + 1];
    int count = 0;
    int current = dest;
    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    int totalDistance = 0;
    fprintf(file, "Path with distances:\n");
    for (int i = count - 1; i > 0; i--)
    {
        int weight = getEdgeWeight(graph, path[i], path[i - 1]);
        fprintf(file, "%s -> %s : %d km\n", graph->vertices[path[i]].name,
                graph->vertices[path[i - 1]].name,
                weight);
        totalDistance += weight;
    }
    fprintf(file, "Total distance: %d km\n", totalDistance);
    fclose(file);

    printf("Results saved to the shortest_path file \n");
}
void printMenu()  // fun to print menu
{
    printf("\n========== MENU ==========\n");
    printf("1. Load cities\n");
    printf("2. Enter source city\n");
    printf("3. Enter destination city\n");
    printf("4. Exit\n");
    printf("==========================\n");
    printf("Enter your choice: ");
}

int main()
{
    Graph* graph = createGraph();
    int choice;
    int citiesLoaded = 0;

    do
    {
        printMenu();
        scanf("%d", &choice);
        getchar();

        switch (choice)
        {

        case 1:
            if (citiesLoaded)
            {
                printf("Cities already loaded.\n");
            }
            else
            {
                loadCitiesFromFile(graph);
                citiesLoaded = 1;
            }
            break;

        case 2:
            if (!citiesLoaded)
            {
                printf("Please load cities first (Option 1).\n");
            }
            else
            {
                enterSourceCity(graph);
            }
            break;

        case 3:
        {
            if (!citiesLoaded)
            {
                printf("Please load cities first (Option 1).\n");
                break;
            }
            if (sourceIndex == 0)
            {
                printf("Please enter source city first (Option 2).\n");
                break;
            }

            char destName[MAX_NAME];
            printf("Enter destination city: ");
            fgets(destName, sizeof(destName), stdin);
            destName[strcspn(destName, "\n")] = '\0';

            int destIndex = findCity(graph, destName);
            if (destIndex == -1)
            {
                printf("City not found!\n");
                break;
            }

            printf("\n===== BFS Result =====\n");
            printPathWithDistances(bfsParent, bfsDist, graph, destIndex);
            savePathToFile(bfsParent, graph, destIndex);

            printf("\n===== Dijkstra Result =====\n");
            printPathWithDistances(dijkstraParent, dijkstraDist, graph, destIndex);
            savePathToFile(dijkstraParent, graph, destIndex);

            break;
        }
        case 4:
        {


            if (sourceIndex == 0)
            {
                printf("Source city not entered. No paths to save.\n");
            }
            else
            {
                char destName[MAX_NAME];
                printf("Enter destination city to save final paths: ");
                fgets(destName, sizeof(destName), stdin);
                destName[strcspn(destName, "\n")] = '\0';

                int destIndex = findCity(graph, destName);
                if (destIndex == -1)
                {
                    printf("City not found. No paths saved.\n");
                }
                else
                {
                    FILE* file = fopen("shortest_path.txt", "w");
                    if (!file)
                    {
                        printf("Cannot open shortest_path.txt for writing.\n");
                    }
                    else
                    {
                        // BFS
                        fprintf(file, "===== BFS Result =====\n");
                        int path[MAX_CITIES + 1];
                        int count = 0;
                        int current = destIndex;
                        while (current != -1)
                        {
                            path[count++] = current;
                            current = bfsParent[current];
                        }
                        int totalDistance = 0;
                        for (int i = count - 1; i > 0; i--)
                        {
                            int weight = getEdgeWeight(graph, path[i], path[i - 1]);
                            fprintf(file, "%s -> %s : %d km\n",
                                    graph->vertices[path[i]].name,
                                    graph->vertices[path[i - 1]].name,
                                    weight);
                            totalDistance += weight;
                        }
                        fprintf(file, "Total distance: %d km\n\n", totalDistance);

                        // Dijkstra
                        fprintf(file, "===== Dijkstra Result =====\n");
                        count = 0;
                        current = destIndex;
                        while (current != -1)
                        {
                            path[count++] = current;
                            current = dijkstraParent[current];
                        }
                        totalDistance = 0;
                        for (int i = count - 1; i > 0; i--)
                        {
                            int weight = getEdgeWeight(graph, path[i], path[i - 1]);
                            fprintf(file, "%s -> %s : %d km\n",
                                    graph->vertices[path[i]].name,
                                    graph->vertices[path[i - 1]].name,
                                    weight);
                            totalDistance += weight;
                        }
                        fprintf(file, "Total distance: %d km\n", totalDistance);

                        fclose(file);
                        printf("Final paths saved to shortest_path.txt\n");
                    }
                }
            }
            printf("\nExiting program...\n");
            break;
        }

        default:
            printf("Invalid choice. Please try again.\n");
        }

    }
    while (choice != 4);
    for (int i = 1; i <= graph->numVertices; i++)
    {
        Edge* temp = graph->vertices[i].head;
        while (temp)
        {
            Edge* next = temp->next;
            free(temp);
            temp = next;
        }
    }
    free(graph);

    return 0;
}
