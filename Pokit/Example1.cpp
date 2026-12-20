#include <iostream>
#include <pokit.h>

int main() {
    // Graph usage
    pokit::Graph<int> graph;

    pokit::node A = graph.addNode(10);
    pokit::node B = graph.addNode(7);
    pokit::node C = graph.addNode(10);
    pokit::node D = graph.addNode(-12);
    pokit::node E = graph.addNode(1);

    pokit::edge a = graph.addEdge(A, B);
    pokit::edge b = graph.addEdge(C, D);
    pokit::edge c = graph.addEdge(B, A);
    graph.addEdge(A, A);
    graph.addEdge(A, A);

    std::cout << graph.getValue(B) << std::endl;
    std::cout << graph.size() << std::endl;
    std::cout << graph.degree(E) << std::endl;



    // Digraph usage
    pokit::Digraph<char> digraph;

    pokit::node A1 = digraph.addNode('A');
    pokit::node B1 = digraph.addNode('d');
    pokit::node C1 = digraph.addNode('r');
    pokit::node D1 = digraph.addNode('e');

    pokit::edge a1 = digraph.addEdge(A1, B1);
    pokit::edge b1 = digraph.addEdge(B1, C1);
    pokit::edge c1 = digraph.addEdge(C1, D1);

    std::cout << digraph.indegree(A1) << std::endl;
}