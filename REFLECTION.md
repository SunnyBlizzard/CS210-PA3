1. The [] trap. indexOf uses count and at. Say someone changed it to return index [name];.
   What would your program do when a user types a name that is not in the network? Be specific
   about what happens to index .
- If we used index_[name] where name is NOT a user in the network, we would accidentally insert that name into the 
 array. It would return 0 like normal but 0 already belongs to Ava (in the sdsu network). So now if you try to run any methods
on this incorrect name, it will return results as though they were Ava. 

2. Two shortest paths. Kai and Nia have two different shortest paths in the sample network.
   Which one does your program print? Explain why, using what you know about addEdge and
   BFS.
- My program prints Kai->Luz->Milo->Nia as opposed to the other path Kai->Jade->Milo->Nia. My program chose
the first option because the jade->kai edge is added first so it's later in Kai's neighbor chain since new edges are 
added to the front. BFS goes  through neighbors by working down the chain so it checks Luz before Jade. 

3. BFS or DFS. Why does degrees of separation use BFS and not DFS? Describe a network
   where DFS would print a longer path.
- Since BFS searches by distance BFS is the correct choice. DFS follows a single path as deep as it
can before doubling back so DFS may return a path that connects the nodes but is not shorter or the true
number of jumps required to get there. An example would be a network that is a cycle of 4 nodes. DFS would go 
all the way around from start to finish even through the start and finish nodes were already connected and 
are a single jump away. 

4. Big O. With V people and E friendships, what is the Big O of one call to degreesOfSeparation?
- O(V+E) because degreesOfSeparation uses BFS so in a connected graph it would have to walk every edge and check every
vertex individually. 
   Your load looks up two names in index for every FRIENDS line. With P people and F friendships, what is the Big O of load on average? 
- O(P+F) because addEdge calls hadEdge to check for duplicates and hasEdge would need to walk each neighbor chain. 
   What would it be if every name landed in the same bucket?
- O(P) because every lookup would have to go down the whole chain containing P people. At this point its not really a hash table
its just a linkedlist hiding in a hash table. 

5. Double pointers. adj is a Node<int>**. In PA2, choices was a Scene<T>**. What is
   the same about them, and what is different? Why is adj sized to capacity and not to the
   number of friendships?
- Both have similar constructors with new[] and default values set as nullptrs. Both are deconstructed similarly
as well by iterating down the array freeing the contents and then the array itself with delete[]. They are different because
the choices array was a small array for the next choices only where as adj is an array for the ENTIRE graph. adj is sized to
capacity so each person has their own slot and friend ships are stored in chains withing those slots. 

6. Your network. Describe your network in two or three sentences. Run all three questions on it. What did the program tell you that you did not expect?
- My network was meant to be a few groups of friends from all walks of life. I tried to give people unique and interesting jobs, but
they are not based on anyone specific. I drew out my network as a graph before creating my network txt file so I could verify the conditions. When i actually
ran the network however, I was surprised by some of the results. For example Most Friends produces Alex with 3, but I had expected Mark.
This is because when I created the actual txt file, I put the people in a different order than my nodes were in my graph so the tie for 
most friends went to Alex since he was inserted first, but on my original grpah I had expected Mark. This is just because of the order I
have the people insert in. 
- 3 Qs:
- Degrees of separation: 4
  Path: Milo -> Priya -> Dani -> Gus -> Omar
- Friend suggestions for Kai:
  Alex (2 mutual)
  Priya (1 mutual)
  Gus (1 mutual)
- Friend groups: 3
  Group 1 (8): Alex, Kai, Mark, Omar, Priya, Dani, Milo, Gus
  Group 2 (4): Emilio, Adam, Luz, Fatima
  Group 3 (3): Luis, Nia, Josh

