# dsa-transit-model-cpp
A C++ transit simulation using Doubly, Circular, and Singly Linked Lists to model urban bus routes. Features dual-tier routing (Standard/Express), dynamic passenger queuing, fare calculation, and a predictive commuter meet-up algorithm.

Project Description: Smart Transit Simulation System (STSS)

Overview : 
  The Smart Transit Simulation System (STSS) is a sophisticated C++ backend application designed to model and optimize urban mass transit networks. By leveraging a multi-layered data structure architecture, the system simulates real-time interactions between transit stations, commuter flow, and multi-tier bus routes. The project serves as a practical demonstration of how complex, real-world logistics—such as bus scheduling, fare calculation, and route optimization—can be efficiently managed using fundamental computer science principles.

Technical Architecture & Data Structures
    The core of the simulation is built upon three distinct linked-list implementations, each chosen for its specific performance characteristics:Doubly 
      
  Linked Lists (Station Network): The primary infrastructure (Standard Route SR-02) is modeled as a Doubly Linked List. This allows for seamless bi-directional navigation, enabling the system to simulate both "forward" and "backward" commuter paths while maintaining the integrity of station sequences.
  
  Circular Doubly Linked Lists (Bus Fleet): To simulate the continuous loop of a city transit cycle, the bus fleet is implemented using a Circular Doubly Linked List. This ensures that when a bus reaches the terminal station, it naturally resets to the start of the route, mimicking real-world "round-robin" scheduling.
  
  Singly Linked Lists (Commuter Queues): Each station node contains a nested Singly Linked List that manages a dynamic queue of passengers. This allows for efficient O(1) insertion of new commuters as they "arrive" at the station.Key Functionalities

 Key Functionalities:- 
 Dynamic Route Management: 
  Users can programmatically add or remove stations. The system includes logic to automatically transfer passenger queues to adjacent stations if a midpoint stop is decommissioned.
  
  Dual-Tier Routing (Express vs. Standard): 
  The system distinguishes between "Standard" stops and "Express" hubs. The Express Route (ER-01) logic automatically identifies high-traffic hubs to skip minor stations, significantly reducing simulated travel time.
  
  Algorithmic Optimization:Fare Engine: 
  Calculates proportional costs based on the distance between $n$ stations.Meet-Up Algorithm: A predictive function that calculates where and when two commuters on different routes will cross paths, accounting for variable speeds and station delays.

  Impact
STSS demonstrates a clean code approach to systems design, prioritizing memory management through pointer manipulation and modular object oriented programming. It transforms abstract data structures into a functional model of urban mobility.
