1. The [] trap. indexOf uses count and at. Say someone changed it to return index [name];.
   What would your program do when a user types a name that is not in the network? Be specific
   about what happens to index .
- 

2. Two shortest paths. Kai and Nia have two different shortest paths in the sample network.
   Which one does your program print? Explain why, using what you know about addEdge and
   BFS.


3. BFS or DFS. Why does degrees of separation use BFS and not DFS? Describe a network
   where DFS would print a longer path.


4. Big O. With V people and E friendships, what is the Big O of one call to degreesOfSeparation?
- 
   Your load looks up two names in index for every FRIENDS line. With P people and F friendships, what is the Big O of load on average? 
- 
   What would it be if every name landed in the same bucket?
- 

5. Double pointers. adj is a Node<int>**. In PA2, choices was a Scene<T>**. What is
   the same about them, and what is different? Why is adj sized to capacity and not to the
   number of friendships?


6. Your network. Describe your network in two or three sentences. Run all three questions
   on it. What did the program tell you that you did not expect?


