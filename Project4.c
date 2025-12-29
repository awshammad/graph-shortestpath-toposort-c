// Aws Hammad - 1221697 - sec 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmath>

#define INFINITY INT_MAX

typedef struct BNode {
    int vertex;// the index of the building in the array
    int weight;// weight of the edge (distance)
    struct BNode* next;// pointer to the next node in the list
} BNode;
typedef struct {
    char name[50];// name of the building
    BNode* head;// pointer to the head node of the adjacency list for this building
} Building;
Building* buildings[50];// array of buildings
int Bdist[50];// array of distances
int BCount = 0;// counter for the number of buildings added to the graph

typedef struct CNode {
    int vertex;// the index of the course in the array
    struct CNode* next;// pointer to the next node in the list
} CNode;
typedef struct {
    char name[50];// name of the course
    CNode* head;// pointer to the head node of the adjacency list for this course
    int inDegree;
} Course;
Course* courses[50];// array of courses
int Cdist[50];// array of distances
int CCount = 0;// counter for the number of courses added to the graph
int Sorted[50];
int SCCount = 0;

typedef struct {
    int vertex;// index of the vertex in the graph.
    int distance;// distance value with this vertex
} minNode;
typedef minNode* MinNode;
typedef struct {
    int size;// number of elements in the heap
    int capacity;// max capacity of the heap
    int* pos;// array to hold the positions (indexes) of vertexes in the heap
    MinNode* array;// pointer to array of pointers to MinHeapNode (this is the heap)
} MinHeap;

int main () {
    for (int i = 0; i < 50; i++) {// move through all the buildings array
        buildings[i] = NULL;// initialize all the indexes to null
    }
    for (int i = 0; i < 50; i++) {// move through all the courses array
        courses[i] = NULL;// initialize all the indexes to null
    }
    int op=0;
    while (op!=6) {
        printMenu();
        scanf("%d",&op);
        switch(op) {
        case 1:
            loadBGraph();// load the buildings file to the buildings graph
            loadCGraph();// load the courses file to the courses graph
            break;
        case 2:
            ShortestPath();
            break;
        case 3:
            printShortestRoute();
            break;
        case 4:
            topologicalSort();
            break;
        case 5:
            printSortedCourses();
            break;
        case 6:
            printf("\nExiting the program...\nThanks for your time , Bye!\n");
            break;
        default:
            printf("\nERROR! Please enter a number between 1 and 6.\n");
        }
    }
}
// function to display the program menu
void printMenu() {
    printf("\nProgram Menu:\n");
    printf("-------------\n");
    printf("1. Load the two files.\n");
    printf("2. Calculate the shortest distance between two buildings.\n");
    printf("3. Print the shortest route between two buildings and the total distance.\n");
    printf("4. Sort the courses using the topological sort.\n");
    printf("5. Print the sorted courses.\n");
    printf("6. Exit. \n");
    printf("\nselect an option by entering its number: ");
}
// function to read the information from the input file
void loadBGraph() {
    FILE* in = fopen("input_buildings.txt", "r");
    char line[100];// a line string to go through the file line by line
    while (fgets(line, sizeof(line), in)) {// read lines from the file until we reach the end of file
        char *b1 = strtok(line, "#");// split the line at the first '#' to get the building 1 name
        char *b2 = strtok(NULL, "#");// split the line at the second '#' to get the building 2 name
        int distance = atoi(strtok(NULL, "#"));// get the rest of the line to get the distance and convert it to an integer by using atoi
        // check if the 1st building is in the graph
        int i1 = getBIndex(b1);
        if (i1 == -1) { // if not found
            addBuilding(b1);// add it
            i1 = BCount - 1; // index of the added building
        }
        // check if the 2nd building is already in the graph
        int i2 = getBIndex(b2);
        if (i2 == -1) { // if not found
            addBuilding(b2);// add it
            i2 = BCount - 1;// index of the added building
        }
        // add an edge from the first to the second building
        addBEdge(i1, i2, distance);
    }
    fclose(in);// close the file after reading all lines
}
int getBIndex(char* name) {
    for (int i = 0; i < BCount; i++) {// to go through all the buildings
        if (strcmp(buildings[i]->name, name) == 0) {// found
            return i;// return its index
        }
    }
    return -1;// not found
}
void addBuilding(char* name) {
    if (BCount < 50) {// if not full
        buildings[BCount] = malloc(sizeof(Building));// make a new building node
        strcpy(buildings[BCount]->name, name);// put the name into the node
        buildings[BCount]->head = NULL;// put the head to null
        BCount++;// add 1 to the count
    } else {// full
        printf("The graph is full.\n");
        return;
    }
}
void addBEdge(int s, int d, int weight) {
    BNode* n = malloc(sizeof(BNode));// make a new node
    n->vertex = d;// put the destination building index to the vertex of the new node
    n->weight = weight;// set the weight of the edge
    n->next = buildings[s]->head; // insert the new node at the beginning of the adjacency list for the source vertex.
    buildings[s]->head = n;// set the new node as the new head of the adjacency list for the source vertex.
}
/*void printBGraph() {
    for (int i = 0; i < buildingCount; i++) {
        BNode* temp = buildings[i]->head;
        printf("%s: ", buildings[i]->name);
        while (temp) {
            printf("(%d, %d) ", temp->vertex, temp->weight);
            temp = temp->next;
        }
        printf("\n");
    }
}
void printCGraph() {
    for (int i = 0; i < courseCount; i++) {
        CNode* temp = courses[i]->head;
        printf("%s : ", courses[i]->name);
        while (temp) {
            printf("(%d) ", temp->vertex);
            temp = temp->next;
        }
        printf("\n");
    }
}*/
// function to create a new min heap node
MinNode newMHeapNode(int v, int dist) {
    MinNode Hnode = (minNode*)malloc(sizeof(minNode));// create new node
    Hnode->vertex = v;// set the vertex index
    Hnode->distance = dist;// set the distance associated with this vertex
    return Hnode;// return the newly created node
}
MinHeap* createMHeap(int capacity) {
    MinHeap* mHeap = (MinHeap*)malloc(sizeof(MinHeap));// create new min node
    mHeap->pos = (int*)malloc(capacity * sizeof(int));// create the position array
    mHeap->size = 0;// set size as 0
    mHeap->capacity = capacity;// set the capacity of the heap
    mHeap->array = (MinNode*)malloc(capacity * sizeof(MinNode));// make the array of pointers to nodes
    return mHeap;
}
// to swap two nodes in the min heap
void swapMHeapNode(MinNode* x, MinNode* y) {
    MinNode t = *x; // have the first node in t
    *x = *y;// swap the first node with the second node
    *y = t;// move the stored node in t to second node's position
}
// to heapify at given index i
void minHeapify(MinHeap* minHeap, int i) {
    int smallest, left, right;
    smallest = i;// start with the current index as the smallest ones
    left = 2 * i + 1;// calculate index of left child
    right = 2 * i + 2;// calculate index of right child
    if (left < minHeap->size && minHeap->array[left]->distance < minHeap->array[smallest]->distance)// if left child is smaller than root
        smallest = left;
    if (right < minHeap->size && minHeap->array[right]->distance < minHeap->array[smallest]->distance) // if right child is smaller than smallest so far
        smallest = right;
    if (smallest != i) {// if the smallest is not the root
        MinNode smallestNode = minHeap->array[smallest];
        MinNode iNode = minHeap->array[i];
        minHeap->pos[smallestNode->vertex] = i; // swap positions in positions array
        minHeap->pos[iNode->vertex] = smallest;
        swapMHeapNode(&minHeap->array[smallest], &minHeap->array[i]);// swap nodes by calling swapMinHeapNode()
        minHeapify(minHeap, smallest);// heapify the affected sub-tree
    }
}
// function to remove min node from the heap
MinNode extractMin(MinHeap* minHeap) {
    if (minHeap->size == 0)
        return NULL;// return NULL if the heap is empty
    MinNode r = minHeap->array[0];// store the root node
    MinNode lastNode = minHeap->array[minHeap->size - 1];
    minHeap->array[0] = lastNode;// replace it with the last node
    minHeap->pos[r->vertex] = minHeap->size - 1;// update the position of the last node
    minHeap->pos[lastNode->vertex] = 0;
    --minHeap->size;// reduce the size by 1
    minHeapify(minHeap, 0);// heapify the heap at index 0
    return r;// return the min node
}
// function to decrease distance value of a given vertex v.
void decreaseKey(MinHeap* minHeap, int v, int dist) {
    int i = minHeap->pos[v];// get the index of v in the heap array
    minHeap->array[i]->distance = dist;// set the new distance value
    while (i && dist < minHeap->array[(i - 1) / 2]->distance) {// while the complete tree is not heapified
        minHeap->pos[minHeap->array[i]->vertex] = (i - 1) / 2;// swap this node with its parent
        minHeap->pos[minHeap->array[(i - 1) / 2]->vertex] = i;
        swapMHeapNode(&minHeap->array[i], &minHeap->array[(i - 1) / 2]);
        i = (i - 1) / 2;// move to the parent index
    }
}
int isInMinHeap(MinHeap* minHeap, int v) {
    return minHeap->pos[v] < minHeap->size;
}
// Dijkstra's Algorithm to find the shortest path from a source vertex to all other vertices in the graph
void dijkstra(int S) {
    int V = BCount;// number of vertices in the graph
    MinHeap* minHeap = createMHeap(V);// create a MinHeap of size = to the number of vertices
    for (int v = 0; v < V; ++v) { // go through all vertices
        Bdist[v] = INFINITY;// Initialize all distances to infinity
        minHeap->array[v] = newMHeapNode(v, Bdist[v]);// create min heap nodes for all vertices
        minHeap->pos[v] = v;// the position of each vertex in the heap is its index
    }
    minHeap->array[S] = newMHeapNode(S, Bdist[S]);// initialize the min heap with the source vertex
    minHeap->pos[S] = S;// set the position of the source vertex in the heap
    Bdist[S] = 0;// set the source vertex distance to 0
    decreaseKey(minHeap, S, Bdist[S]);// update the distance in the heap for the source vertex
    minHeap->size = V;// set the size of the heap equal to the number of vertices
    while (minHeap->size != 0) {// loop until the heap is empty
        MinNode n = extractMin(minHeap);// get the vertex with the minimum distance
        int u = n->vertex;// store the extracted vertex's index
        BNode* ad = buildings[u]->head;// to traverse the adjacency list of vertex 'u'
        while (ad != NULL) {// loop to know all adjacent vertices of the extracted vertex
            int v = ad->vertex;// vertex's index of the current adjacent vertex
            // if the vertex 'v' is still in the heap and the path through 'u' gives a shorter path to 'v'
            if (isInMinHeap(minHeap, v) && Bdist[u] != INFINITY && ad->weight + Bdist[u] < Bdist[v]) {
                Bdist[v] = Bdist[u] + ad->weight;// update the distance to the new lower value
                decreaseKey(minHeap, v, Bdist[v]);// update the distance of vertex 'v' in the heap
            }
            ad = ad->next;// move to the next adjacent vertex
        }
    }
}
// to calculate and display the shortest path between two buildings.
void ShortestPath() {
    char b1[50], b2[50];
    printf("Enter the name of the first building : ");// ask the user to enter the source building
    while (getchar() != '\n');
    scanf("%49[^\n]", b1);// read the first building
    printf("Enter the name of the second building : ");// ask the user to enter the destination
    while (getchar() != '\n');
    scanf("%49[^\n]", b2);// read the second building
    int s = getBIndex(b1);// have the first building index in s
    int d = getBIndex(b2);// have the second building index in d
    if (s == -1 || d == -1) {// if the 1st or 2nd building does not exist
        if (s == -1) printf("(%s) not found in the graph.\n", b1);
        if (d == -1) printf("(%s) not found in the graph.\n", b2);
        return;
    }
    dijkstra(s);  // do Dijkstra's algorithm starting from the first building
    // display the shortest distance from the 1st to the 2nd
    if (Bdist[d] == INFINITY) {
        printf("There is no path from %s to %s.\n", b1, b2);
    } else {
        printf("The shortest path from %s to %s is %d \n", b1, b2, Bdist[d]);
    }
}
void printShortestRoute() {
    char b1[50], b2[50];
    printf("Enter the name of the first building: ");// ask the user to enter the source building
    while (getchar() != '\n');
    scanf("%49[^\n]", b1);// read the first building
    printf("Enter the name of the second building: ");// ask the user to enter the destination
    while (getchar() != '\n');
    scanf("%49[^\n]", b2);// read the second building
    int s = getBIndex(b1);// have the first building index in s
    int d = getBIndex(b2);// have the second building index in d
    if (s == -1 || d == -1) {// if the 1st or 2nd building does not exist
        if (s == -1) printf("(%s) not found in the graph.\n", b1);
        if (d == -1) printf("(%s) not found in the graph.\n", b2);
        return;
    }
    dijkstra(s); // do Dijkstra's algorithm starting from the first building
    // display the shortest distance from the 1st to the 2nd
    if (Bdist[d] == INFINITY) {
        printf("There is no path from %s to %s.\n", b1, b2);
    } else {
        printf("The shortest path from %s to %s is %d\n", b1, b2, Bdist[d]);
        // print the route
        printf("Route: %s", b1);
        printRoute(d);// print the route
        printf("\nTotal distance: %d units\n", Bdist[d]);
    }
}
// to print the route to a destination building
void printRoute(int dest) {
    if (Bdist[dest] == 0) return;// Base : if the destination is the starting point return
    for (int i = 0; i < BCount; i++) {// to go through all buildings to find the rout (the array)
        for (BNode* temp = buildings[i]->head; temp != NULL; temp = temp->next) {// to go through all buildings to find the rout (the list)
            if (temp->vertex == dest && Bdist[dest] - temp->weight == Bdist[i]) {// if the current node leads directly to the destination by the shortest path
                printRoute(i);// print the preceding building in the route
                printf(" -> %s", buildings[dest]->name);// print the current building in the rout
                return;
            }
        }
    }
}

void loadCGraph() {
    FILE* in = fopen("input_courses.txt", "r");// open a file to read from it
    char line[100];// a line to move through all the words in the file
    while (fgets(line, sizeof(line), in) != NULL) {
        char *c1 = strtok(line, "#");// always have the first word in c1
        if (*c1 == '\0') continue;// if there is no name move to the next line
        removeSpaces(c1);// remove spaces from the beginning and ending of the word
        int i1 = getCourseIndex(c1);// have the first course index in i1
        if (i1 == -1) {
            addCourse(c1);// if not found in the graph, add it
        }
    }
    rewind(in);// reset the file pointer to the beginning of the file for the next line
    while (fgets(line, sizeof(line), in) != NULL) {// read each line again to put the prerequisites of it
        char *c1 = strtok(line, "#");// always have the first word in c1
        if (*c1 == '\0') continue;// if there is no name move to the next line
        removeSpaces(c1);// remove spaces from the beginning and ending of the word
        int i1 = getCourseIndex(c1);// have the first course index in i1
        char *c2;// to have the prerequisites
        while ((c2 = strtok(NULL, "#")) != NULL) {
            removeSpaces(c2);// remove spaces from the beginning and ending of the word
            if (*c2 == '\0') continue;// if there is no name move to the next line
            int i2 = getCourseIndex(c2);// have the second course index in i2
            if (i2 == -1) {// if not found
                continue;
            }
            addCEdge(i2, i1);// add edge from the second word to the first
        }
    }
    fclose(in);
}
void removeSpaces(char *name) {
    if (name == NULL || *name == '\0') return;
    char *start = name, *end;
    while (*start == ' ' || *start == '\t') start++;// make the start pointer moves forward over the spaces
    if (*start == '\0') {// if only spaces was found set the original string to empty and return
        *name = '\0';
        return;
    }
    end = start + strlen(start) - 1;// set the end pointer to the last character of the string
    while (end > start && (*end == ' ' || *end == '\t')) end--;// make the end pointer moves backwards over the spaces
    *(end + 1) = '\0';// set the character after the last non-space character to '\0' to end the string
    if (start > name) {// if any space in the start was skipped move the non-space part of the string to the beginning
        char *temp = start;
        while (*temp) {// copy characters from 'start' to the beginning of the string
            *name++ = *temp++;
        }
        *name = '\0';// set the character after the last non-space character to '\0' to end the string
    }
}
int getCourseIndex(char* name) {
    for (int i = 0; i < CCount; i++) {// go through all courses in the graph
        if (strcmp(courses[i]->name, name) == 0) {// compare the course name with the given name
            return i;// if found return the index of the course
        }
    }
    return -1;// not found
}
void addCourse(char* name) {
    if (CCount < 50) {// check if there is space for more courses
        courses[CCount] = malloc(sizeof(Course));
        strcpy(courses[CCount]->name, name);// copy the course name into the new course
        courses[CCount]->head = NULL;// pot the head of the adjacency list to NULL
        courses[CCount]->inDegree = 0;// put the in-degree of the course to 0
        CCount++;// increase the count of courses by 1
    } else {
        printf("The graph is full.\n");
    }
}
void addCEdge(int s, int d) {
    CNode* newNode = malloc(sizeof(CNode));
    newNode->vertex = d;// set the vertex index of the node to the destination course index
    newNode->next = courses[s]->head;// add the new node to the current head of the list
    courses[s]->head = newNode;// make the head point to the new node
    courses[d]->inDegree++;// increase the inDegree of the destination course
}
void topologicalSort() {
    int inDegree[50];// array to store in-degree of each course
    int queue[50], front = 0, rear = 0;// queue for topological
    int visited[50] = {0};// if visited state of each course
    int added[50] = {0};// see if a course is added to the sorted list
    for (int i = 0; i < CCount; i++) {// put in-degree array and add courses with zero in-degree to the queue
        inDegree[i] = courses[i]->inDegree;
        if (inDegree[i] == 0) {
            queue[rear++] = i;// enqueue course index
            visited[i] = 1;// set as visited
        }
    }
    SCCount = 0;// set count of sorted courses as 0
    while (front != rear) {// loop until the queue is empty
        int v = queue[front++];// dequeue a course
        if (!added[v]) {// if not added to sorted
            Sorted[SCCount++] = v;// add to sorted list
            added[v] = 1;// set as added
        }
        for (CNode* node = courses[v]->head; node != NULL; node = node->next) {// reduce the in-degree of visited courses and enqueue if in-degree becomes zero
            if (--inDegree[node->vertex] == 0 && !visited[node->vertex]) {
                queue[rear++] = node->vertex;// enqueue the course index
                visited[node->vertex] = 1;// set as visited
            }
        }
    }
    if (SCCount != CCount) {// if the topological sort did NOT success
        printf("\nGraph has a cycle, or there are disconnected components with no in-degree zero.\n");
    } else {
        printf("Courses sorted successfully.\n");
    }
}
void printSortedCourses() {
    printf("Sorted courses:\n");
    for (int i = 0; i < SCCount; i++) {// go through all sorted courses
        printf("%s\n", courses[Sorted[i]]->name);// print each course
    }
}