#include "Network.h"
#include <iostream>

// ===================== GIVEN HELPERS (do not change) =====================

// Reads the next line that is not blank.
// Spaces at the start of the line are removed.
// Returns false when the file has no more lines.
bool Network::nextLine(std::ifstream& in, std::string& line) {
    std::string raw;
    while (std::getline(in, raw)) {
        int start = 0;
        while (start < (int)raw.size() && (raw[start] == ' ' || raw[start] == '\t')) {
            start++;
        }
        line = raw.substr(start);
        // Files saved on Windows can end each line with an extra '\r'.
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line = line.substr(0, line.size() - 1);
        }
        if (!line.empty()) {
            return true;
        }
    }
    return false;
}

// Splits a line at its first space.
// splitFirst("FRIENDS Ava Ben", first, rest) gives first = "FRIENDS", rest = "Ava Ben".
// If there is no space, rest is "".
void Network::splitFirst(const std::string& line, std::string& first, std::string& rest) const {
    int space = (int)line.find(' ');
    if (space < 0) {
        first = line;
        rest = "";
        return;
    }
    first = line.substr(0, space);
    rest = line.substr(space + 1);
}

// The vertex number for name, or -1 if name is not in the network.
// Uses count and at, not [], because [] would ADD name if it is missing.
int Network::indexOf(const std::string& name) const {
    if (index_.count(name) == 0) {
        return -1;
    }
    return index_.at(name);
}

// ===================== SETUP =====================

// TODO 6: make people_ an array of MAX_PEOPLE pointers, all nullptr.             --------------------DONE------------------------
// graph_ needs room for MAX_PEOPLE vertices.
Network::Network() : people_(nullptr), graph_(MAX_PEOPLE) {
    people_ = new Person*[MAX_PEOPLE]{}; //create array of size MAX_PEOPLE, the {} sets all slots to nullptr
}

// TODO 7: free every Person and the people_ array.                                  --------------------DONE------------------------
// (graph_ and index_ clean up after themselves.)
Network::~Network() {
    for (int i = 0; i < MAX_PEOPLE; i++) {
        if (people_[i] != nullptr) {
            delete people_[i];
        }
    }
    delete[] people_;
}

// TODO 8: open the network file and build the network.                                    --------------------DONE------------------------
//   The file has two kinds of lines:
//     PERSON <name> <bio>     name is one word. bio is the rest of the line.
//     FRIENDS <name> <name>
//   - If the file will not open, print exactly:
//       Error: could not open file <fileName>
//   - For PERSON: if the name is already in the network, print exactly:
//       Error: <name> is listed twice.
//     Otherwise add a vertex, make the Person, and store name -> vertex in index_.          --------------------DONE------------------------
//   - For FRIENDS: if either name is not in the network, print exactly:
//       Error: <name> is not in the network.
//     If the friendship is to yourself or is listed twice, print exactly:
//       Error: bad friendship <name> <name>.
//   - Any other line: print exactly:
//       Error: unknown line: <line>
//   - Return false right after printing any error. Return true at the end.                      --------------------DONE------------------------
bool Network::load(const std::string& fileName) {
    std::ifstream file_in(fileName);
    if (!file_in.is_open()) { //check file is open
        std::cout << "Error: could not open file " << fileName << std::endl;
        return false;
    }
    std::string newLine;
    std::string firstHalf;
    std::string secondHalf;
    while (nextLine(file_in, newLine)) {                                        //reads next line, returns false if theres no line
        splitFirst(newLine, firstHalf, secondHalf);                         //split first word off
        if (firstHalf == "PERSON") {                                                  //person to add
            splitFirst(secondHalf, firstHalf, secondHalf);              //firstHalf = name  secondHalf = bio
            if (indexOf(firstHalf) != -1) {                                           //already in network
                std::cout << "Error: " << firstHalf << " is listed twice." << std::endl;
                return false;
            }
            int newVertexIndx = graph_.addVertex();
            if (newVertexIndx == -1) {                                                //network is full
                return false;
            }
            index_[firstHalf] = newVertexIndx;                                       //add to index map
            people_[newVertexIndx] = new Person(firstHalf, secondHalf);     //add to network
        }
        else if (firstHalf == "FRIENDS") {                                              //edge to add
            splitFirst(secondHalf, firstHalf, secondHalf);                //split the friends name's in 2
            if (indexOf(firstHalf) == -1) {                                            //check if 1st name is in network
                std::cout << "Error: " << firstHalf << " is not in the network." << std::endl;
                return false;
            }
            if (indexOf(secondHalf) == -1) {                                            //check if 2nd name is in network
                std::cout << "Error: " << secondHalf << " is not in the network." << std::endl;
                return false;
            }
            if (!graph_.addEdge(indexOf(firstHalf), indexOf(secondHalf))) {         //attempt edge add and catch errors
                std::cout << "Error: bad friendship " << firstHalf << " " << secondHalf << "." << std::endl;
                return false;
            }
        }
        else {                                                                          //unknown line
            std::cout << "Error: unknown line: " << newLine << std::endl;
            return false;
        }
    }
    return true;
}

// ===================== SEARCHING =====================

// TODO 9: breadth-first search from start.                                                   --------------------DONE------------------------
//   When it finishes:
//     dist[v]   is the fewest friendships from start to v, or -1 if v cannot be reached.
//     parent[v] is the vertex BFS came from to reach v, or -1 for start and unreached vertices.
//   - Use Queue<int>. enqueue(new int(v)). Every pointer you dequeue, you delete.
//   - Visit neighbors in the order neighbors() gives them.                                    --------------------DONE------------------------
void Network::bfs(int start, int* parent, int* dist) const {
    for (int v = 0; v < graph_.numVertices(); v++) {                //set initial values to -1 so untouched ones are -1 at the end
        parent[v] = -1;
        dist[v] = -1;
    }
    int* startV = new int(start);
    Queue<int> bfsQueue;                                      //create the queue
    bfsQueue.enqueue(startV);                                     //add start vertex
    dist[start] = 0;
    while (!bfsQueue.isEmpty()) {                                   //loop until done
        int* v = bfsQueue.dequeue();                                //remove front from the queue
        Node<int>* neighbors = graph_.neighbors(*v);               //get the neighbors

        while (neighbors != nullptr) {                           //loop through until were out of neighbors
            int neighborData = *(neighbors->data);
            if (dist[neighborData] == -1) {                         //make sure the new neighbor in unvisited
                int* neighborV = new int(neighborData);
                bfsQueue.enqueue(neighborV);                   //add to queue
                parent[neighborData] = *v;                          //set parent
                dist[neighborData] = dist[parent[neighborData]] + 1;   //set distance relative to parent
            }
            neighbors = neighbors->next;                         //move to next neighbor
        }
        delete v;                                               //clean up pointer
    }
}

// TODO 10: print how a and b are connected.                                                --------------------DONE------------------------
//   - If a name is not in the network, print exactly (check a first):
//       Error: <name> is not in the network.
//   - If a and b are the same person, print exactly:
//       That is the same person.
//   - If there is no path, print exactly:
//       <a> and <b> are not connected.
//   - Otherwise print exactly two lines:
//       Degrees of separation: <d>
//       Path: <a> -> <name> -> ... -> <b>
//   Hint: parent[] walks the path BACKWARD, from b to a.                                  --------------------DONE------------------------
void Network::degreesOfSeparation(const std::string& a, const std::string& b) const {
    if (indexOf(a) == -1) {
        std::cout << "Error: " << a << " is not in the network." << std::endl;
    }
    else if (indexOf(b) == -1) {
        std::cout << "Error: " << b << " is not in the network." << std::endl;
    }
    else if (a == b) {
        std::cout << "That is the same person." << std::endl;
    }
    else {
        int* parent = new int[graph_.numVertices()];
        int* dist = new int[graph_.numVertices()];
        bfs(indexOf(a), parent, dist);
        if (dist[indexOf(b)] == -1) {
            std::cout << a << " and " << b << " are not connected." << std::endl;
        }
        else {
            std::cout << "Degrees of separation: " << dist[indexOf(b)] << std::endl;
            std::cout << "Path: ";
            int tempIdx = indexOf(b);
            int* tempArr = new int[dist[indexOf(b)]];
            for (int i = dist[indexOf(b)]-1; i >= 0; i--) {
                tempArr[i] = parent[tempIdx];
                tempIdx = parent[tempIdx];
            }
            for (int i = 0; i < dist[indexOf(b)]; i++) {
                std::cout << people_[ tempArr[i]]->getName() << " -> ";
            }
            std::cout << b << std::endl;
            delete[] tempArr;
        }
        delete[] parent;
        delete[] dist;
    }
}

// TODO 11: suggest new friends for name: friends of friends who are not                 --------------------DONE------------------------
// already friends with name, and are not name.
//   - If name is not in the network, print exactly:
//       Error: <name> is not in the network.
//   - Otherwise print:
//       Friend suggestions for <name>:
//     then one line per suggestion, in vertex order (the order people appear in the file):
//         <suggestion> (<k> mutual)
//     where k is how many friends they share with name.
//     If there are none, print:
//         (none)
void Network::suggestFriends(const std::string& name) const {
    if (indexOf(name) == -1) {
        std::cout << "Error: " << name << " is not in the network." << std::endl;
        return;
    }
    int host = indexOf(name);
    Node<int> *hostNeighbors = graph_.neighbors(host);
    int* mutualCount = new int[graph_.numVertices()]{0};                     //to track how many mutuals there are

    std::cout << "Friend suggestions for " << name << ":" << std::endl;
    while (hostNeighbors != nullptr) {                                      //loop through hosts friends
        int currentFriend = *(hostNeighbors->data);
        Node<int> *friendNeighbors = graph_.neighbors(currentFriend);
        while (friendNeighbors != nullptr) {
            int friendOfFriend = *(friendNeighbors->data);                  //loop through current friend's friends
            if (!graph_.hasEdge(host, friendOfFriend)) {                //check for unshared friends
                mutualCount[friendOfFriend]++;
            }
            friendNeighbors = friendNeighbors->next;
        }
        hostNeighbors = hostNeighbors->next;
    }
    int blanks = 0;                                                     //to track if no suggested were found
    for (int i = 0; i < graph_.numVertices(); i++) {                    //print suggested and their mutual count
        if (mutualCount[i] > 0 && i != indexOf(name)) {
            std::cout << "  " << people_[i]->getName() << " (" << mutualCount[i] << " mutual)" << std::endl;
            blanks++;
        }
    }
    if (blanks == 0) {                                                   //no suggested
        std::cout << "  " << "(none)" << std::endl;
    }
    delete[] mutualCount;          //memory cleanup
}

// ===================== GROUPS =====================

// TODO 12: depth-first search. Give v and everyone reachable from v the same groupNumber.          --------------------DONE------------------------
//   - Must be recursive.
//   - group[w] is 0 if w has not been given a group yet.
void Network::markGroup(int v, int* group, int groupNumber) const {
    if (group[v] != 0) {   //base case
        return;
    }
    group[v] = groupNumber;
    Node<int> *vNeighbors = graph_.neighbors(v);
    while (vNeighbors != nullptr) {
        int neighbor = *(vNeighbors->data);
        markGroup(neighbor, group, groupNumber);
        vNeighbors = vNeighbors->next;
    }
}

// TODO 13: print every friend group.
//   - Groups are numbered 1, 2, 3, ... Start a new group at the first person,
//     in vertex order, who does not have a group yet.
//   - Print exactly:
//       Friend groups: <count>
//     then one line per group:
//       Group <g> (<size>): <name>, <name>, ...
//     with names in vertex order.
void Network::friendGroups() const {
    int* group = new int[graph_.numVertices()]{0};
    int groupNumber = 1;
    for (int v = 0; v < graph_.numVertices(); v++) {
        if ( group[v] != 0) {                               //already has a group
            continue;
        }
        else {                                         //make group for vertex and all it's neighbors
            markGroup(v, group, groupNumber);
            groupNumber++;
        }
    }
    std::cout << "Friend groups: " << groupNumber-1 << std::endl;

    int* size = new int[groupNumber]{0};          //size of groups
    for (int v = 0; v < graph_.numVertices(); v++) {                //set sizes
        size[group[v]]++;
    }

    for (int i = 1; i < groupNumber; i++) {
        std::cout << "Group " << i << " (" << size[i] <<"): ";
        int sizeCheck = 0;
        for (int v = 0; v < graph_.numVertices(); v++) {
            if ( group[v] == i) {                                 //check if the person is in the group
                std::cout << people_[v]->getName();
                sizeCheck++;
                if (sizeCheck == size[i]) {
                    std::cout << std::endl;
                }
                else {
                    std::cout << ", ";
                }
            }
        }
    }
    delete[] size;
    delete[] group;
}

// ===================== STATS =====================

// GIVEN. Uses your Graph.
void Network::printStats() const {
    int n = graph_.numVertices();
    std::cout << "People: " << n << std::endl;
    std::cout << "Friendships: " << graph_.numEdges() << std::endl;
    int best = -1;
    for (int v = 0; v < n; v++) {
        if (best == -1 || graph_.degree(v) > graph_.degree(best)) {
            best = v;
        }
    }
    if (best != -1) {
        std::cout << "Most friends: " << *people_[best] << " with " << graph_.degree(best) << std::endl;
    }
    std::cout << "Names in index: " << index_.size() << std::endl;
}

// EXTRA CREDIT. Replace the line below. See the assignment PDF, Section 9.
void Network::hashReport() const {
    std::cout << "Buckets: " << index_.bucket_count() << std::endl;
    std::cout << "Load factor: " << index_.load_factor() << std::endl;
    std::cout << "Alex is in bucket " << index_.bucket("Alex") << std::endl;
    std::cout << "That bucket holds " << index_.bucket_size(index_.bucket("Ava")) << std::endl;
}
