#ifndef EMMA_POKIT_H
#define EMMA_POKIT_H

#include <vector>
#include <unordered_set>
#include <utility>
#include <unordered_map>
#include <string>
#include <array>
#include <bitset>
#include <assert.h>


namespace pokit {
    // SparseSet
    template<typename T>
    class SparseSet {
        private:
        size_t page_size;
        std::vector<std::vector<size_t>> sparse;
        std::vector<T> dense;
        std::vector<size_t> compact;

        inline size_t& paginated_index(size_t id) {
            size_t page_index = id/page_size;
            size_t index = id%page_size;

            if(page_index >= sparse.size()) sparse.resize(page_index+1);
            if(index >= sparse[page_index].size()) sparse[page_index].resize(index+1, -1);
            return sparse[page_index][index];
        }

        public:
        SparseSet(size_t page_size) {
            this->page_size = page_size;
        }

        inline void insert(size_t index, T&& element) {
            if(!has(index)) {
                paginated_index(index) = dense.size();
                dense.push_back(std::move(element));
                compact.push_back(index);
            } else {
                dense[paginated_index(index)] = element;
            }
        }

        inline void del(size_t index) {
            if(has(index)) {
                dense[paginated_index(index)] = dense.back();
                paginated_index(compact.back()) = paginated_index(index);
                compact[paginated_index(index)] = compact.back();
                (index%page_size == sparse[index/page_size].size()-1) ? sparse[index/page_size].pop_back() : paginated_index(index) = -1;
                dense.pop_back();
                compact.pop_back();
            }
        }

        inline T* search(size_t index) {
            return has(index) ? &dense[paginated_index(index)] : nullptr;
        }

        inline bool has(size_t index) {
            size_t page_index = index/page_size;
            size_t indexe = index%page_size;
            return ((page_index < sparse.size()) && (indexe < sparse[page_index].size()) && (sparse[page_index][indexe] != -1));
        }

        inline void clear() {
            sparse.clear();
            dense.clear();
            compact.clear();
        }
    };


    /*
    ##############
    GRAPH FEATURES
    ##############
    */

    using node = size_t;
    using edge = size_t;


    template<typename T>
    class IGraph {
        public:
        virtual ~IGraph() = default;

        virtual node addNode(T&& value) = 0;
        virtual edge addEdge(node A, node B) = 0;
        
        virtual edge getEdge(node A, node B) const = 0;

        virtual T& getValue(node Node) = 0;
        virtual const node* getEndpoints(edge Edge) const = 0;

        virtual void removeNode(node Node) = 0;
        virtual void removeEdge(edge Edge) = 0;
        virtual void removeEdge(node A, node B) = 0;

        virtual bool hasNode(node Node) const = 0;
        virtual bool hasEdge(edge Edge) const = 0;

        virtual bool hasEdge(node A, node B) const = 0;

        virtual std::unordered_set<node> getNeighbors(node Node) const = 0;

        virtual size_t degree(node Node) const = 0;
        virtual size_t order() const = 0;
        virtual size_t size() const = 0;
    };

    template<typename T>
    class Graph : IGraph<T> {
        private:
        size_t n_nodes = 0;
        size_t n_edges = 0;

        std::unordered_map<node, T> nodes;
        std::unordered_map<node, std::unordered_set<node>> adjacency_list;
        std::unordered_map<edge, std::array<node, 2>> edges;
        std::unordered_map<std::bitset<2*(sizeof(node))*8>, std::unordered_set<edge>> pair_to_edges;

        std::bitset<2*(sizeof(node))*8> pair(node A, node B) const {
            std::bitset<2*(sizeof(node))*8> ret(A);
            if(A > B) {
                ret <<= (sizeof(node))*8;
                ret |= std::bitset<2*(sizeof(node))*8>(B);
            } else {
                std::bitset<2*(sizeof(node))*8> high(B);
                high <<= (sizeof(node))*8;
                ret |= high;
            }
            return ret;
        }

        public:
        /*
            Adds a new node to the graph.
            @param value: the inner value of the node.
            @return A node id (a numerical id).
        */
        node addNode(T&& value) override {
            nodes.emplace(n_nodes, value);
            return n_nodes++;
        }
        /*
            Adds a new edge to the graph.
            @param A: a node id.
            @param B: another node id.
            @return An edge id (a numerical id).
        */
        edge addEdge(node A, node B) override {
            assert("Node A or B don't exist!" && hasNode(A) && hasNode(B));
            adjacency_list[A].insert(B);
            adjacency_list[B].insert(A);
            edges.emplace(n_edges, std::array<node, 2>{A, B});
            pair_to_edges[pair(A, B)].insert(n_edges);

            return n_edges++;
        }
        
        /*
            Gets access to an edge's id.
            @param A: a node id.
            @param B: another node id.
            @return An edge id, from the edge that links A and B.
        */
        edge getEdge(node A, node B) const override {
            assert("An edge between node A and B don't exist!" && hasEdge(A, B));
            return *pair_to_edges.at(pair(A, B)).begin();
        }

        /*
            Gets access to the value of a node from the graph.
            @param Node: the node id.
            @return A reference to the value owned by the node id provided.
        */
        T& getValue(node Node) override {
            assert("The node doesn't exist!" && hasNode(Node));
            return nodes[Node];
        }
        /*
            Gets access to a pair of nodes linked by that edge.
            @param Edge: the edge id.
            @return A raw const pointer to an array of two nodes.
        */
        const node* getEndpoints(edge Edge) const {
            assert("The edge doesn't exist!" && hasEdge(Edge));
            return edges.at(Edge).data();
        }

        /*
            Removes a node from the graph.
            @param Node: the node id for removal.
        */
        void removeNode(node Node) override {
            assert("The node doesn't exist!" && hasNode(Node));
            for(node n : getNeighbors(Node)) {
                removeEdge(Node, n);
            }
            nodes.erase(Node);
        }
        /*
            Removes an edge from the graph.
            @param Edge: the edge id for removal.
        */
        void removeEdge(edge Edge) override {
            assert("The edge doesn't exists!" && hasEdge(Edge));
            const node *ends = getEndpoints(Edge);
            pair_to_edges[pair(ends[0], ends[1])].erase(Edge);
            adjacency_list[ends[0]].erase(ends[1]);
            adjacency_list[ends[1]].erase(ends[0]);
            edges.erase(Edge);
        }
        /*
            Removes an edge from the graph.
            @param A: a node id.
            @param B: another node id.
        */
        void removeEdge(node A, node B) override {
            assert("The edge doesn't exists!" && hasEdge(A, B));
            adjacency_list[A].erase(B);
            adjacency_list[B].erase(A);
            edge e = getEdge(A, B);
            edges.erase(e);
            pair_to_edges[pair(A, B)].erase(e);
        }

        /*
            @return True: if the graph has the specified node.
            @return False: otherwise.
        */
        bool hasNode(node Node) const override {
            return (nodes.find(Node) != nodes.end());
        }
        /*
            @return True: if the graph has the specified edge.
            @return False: otherwise.
        */
        bool hasEdge(edge Edge) const override {
            return (edges.find(Edge) != edges.end());
        }

        /*
            @return True: if the graph has the specified edge.
            @return False: otherwise.
        */
        bool hasEdge(node A, node B) const override {
            if(pair_to_edges.find(pair(A, B)) != pair_to_edges.end()) {
                return !(pair_to_edges.at(pair(A, B)).empty());
            }
            return false;
        }

        /*
            Gets access to a copy of all the nodes that are adjacent to a specific node.
            @param Node: the node id.
            @return An unordered_set with all the nodes adjacent to the node.
        */
        std::unordered_set<node> getNeighbors(node Node) const override {
            assert("The node doesn't exist!" && hasNode(Node));
            if(adjacency_list.find(Node) == adjacency_list.end()) return std::unordered_set<node>();
            return adjacency_list.at(Node);
        }

        /*
            Gets the number of edges linked to a node.
            @param Node: the node id.
            @return The degree of the node.
        */
        size_t degree(node Node) const override {
            assert("The node doesn't exist!" && hasNode(Node));
            size_t deg = 0;
            for(node n : getNeighbors(Node)) {
                if(Node == n) deg += pair_to_edges.at(pair(Node, n)).size();
                deg += pair_to_edges.at(pair(Node, n)).size();
            }
            return deg;
        }
        /*
            @return The total number of nodes in the graph.
        */
        size_t order() const override {
            return nodes.size();
        }
        /*
            @return The total number of edges in the graph.
        */
        size_t size() const override {
            return edges.size();
        }
    };

    template<typename T>
    class Digraph : IGraph<T> {
        private:
        size_t n_nodes = 0;
        size_t n_edges = 0;

        std::unordered_map<node, T> nodes;
        std::unordered_map<node, std::unordered_set<node>> predecessors;
        std::unordered_map<node, std::unordered_set<node>> successors;
        std::unordered_map<edge, std::array<node, 2>> edges;
        std::unordered_map<std::bitset<2*(sizeof(node))*8>, std::unordered_set<edge>> pair_to_edges;

        std::bitset<2*(sizeof(node))*8> pair(node A, node B) const {
            std::bitset<2*(sizeof(node))*8> ret(A);
            ret <<= (sizeof(node))*8;
            ret |= std::bitset<2*(sizeof(node))*8>(B);
            return ret;
        }

        public:
        /*
            Adds a new node to the graph.
            @param value: the inner value of the node.
            @return A node id (a numerical id).
        */
        node addNode(T&& value) override {
            nodes.emplace(n_nodes, value);
            return n_nodes++;
        }
        /*
            Adds a new edge to the graph.
            @param A: a node id.
            @param B: another node id.
            @return An edge id (a numerical id).
        */
        edge addEdge(node A, node B) override {
            assert("Node A or B don't exist!" && hasNode(A) && hasNode(B));
            edges.emplace(n_edges, std::array<node, 2>{A, B});
            pair_to_edges[pair(A, B)].insert(n_edges);
            successors[A].insert(B);
            predecessors[B].insert(A);
            return n_edges++;
        }
        
        /*
            Gets access to an edge's id.
            @param A: a node id.
            @param B: another node id.
            @return An edge id, from the edge that links A and B.
        */
        edge getEdge(node A, node B) const override {
            assert("An edge between node A and B don't exist!" && hasEdge(A, B));
            return *pair_to_edges.at(pair(A, B)).begin();
        }

        /*
            Gets access to the value of a node from the graph.
            @param Node: the node id.
            @return A reference to the value owned by the node id provided.
        */
        T& getValue(node Node) override {
            assert("The node doesn't exist!" && hasNode(Node));
            return nodes[Node];
        }
        /*
            Gets access to a pair of nodes linked by that edge.
            @param Edge: the edge id.
            @return A raw const pointer to an array of two nodes (the first index stores the predecessor, and the second index stores the successor).
        */
        const node* getEndpoints(edge Edge) const override {
            assert("The edge doesn't exist!" && hasEdge(Edge));
            return edges.at(Edge).data();
        }

        /*
            Removes a node from the graph.
            @param Node: the node id for removal.
        */
        void removeNode(node Node) override {
            assert("The node doesn't exist!" && hasNode(Node));
            for(node n : getSuccessors(Node)) {
                removeEdge(Node, n);
            }
            for(node n : getPredecessors(Node)) {
                if(Node != n) removeEdge(n, Node);
            }
            nodes.erase(Node);
        }
        /*
            Removes an edge from the graph.
            @param Edge: the edge id for removal.
        */
        void removeEdge(edge Edge) override {
            assert("The edge doesn't exists!" && hasEdge(Edge));
            const node *ends = getEndpoints(Edge);
            pair_to_edges[pair(ends[0], ends[1])].erase(Edge);
            successors[ends[0]].erase(ends[1]);
            predecessors[ends[1]].erase(ends[0]);
            edges.erase(Edge);
        }
        /*
            Removes an edge from the graph.
            @param A: a node id.
            @param B: another node id.
        */
        void removeEdge(node A, node B) override {
            assert("The edge doesn't exists!" && hasEdge(A, B));
            successors[A].erase(B);
            predecessors[B].erase(A);
            edge e = getEdge(A, B);
            edges.erase(e);
            pair_to_edges[pair(A, B)].erase(e);
        }

        /*
            @return True: if the graph has the specified node.
            @return False: otherwise.
        */
        bool hasNode(node Node) const override {
            return (nodes.find(Node) != nodes.end());
        }
        /*
            @return True: if the graph has the specified edge.
            @return False: otherwise.
        */
        bool hasEdge(edge Edge) const override {
            return (edges.find(Edge) != edges.end());
        }

        /*
            @return True: if the graph has the specified edge.
            @return False: otherwise.
        */
        bool hasEdge(node A, node B) const override {
            if(pair_to_edges.find(pair(A, B)) != pair_to_edges.end()) {
                return !(pair_to_edges.at(pair(A, B)).empty());
            }
            return false;
        }

        /*
            Gets access to a copy of all the nodes that are adjacent to a specific node.
            @param Node: the node id.
            @return An unordered_set with all the nodes adjacent to the node.
        */
        std::unordered_set<node> getNeighbors(node Node) const override {
            assert("The node doesn't exist!" && hasNode(Node));
            std::unordered_set<node> ret = getPredecessors(Node);
            ret.insert(getSuccessors(Node).begin(), getSuccessors(Node).end());
            return ret;
        }
        /*
            Gets access to a copy of all the nodes that point to a specific node.
            @param Node: the node id.
            @return An unordered_set with all the predecessors of the node.
        */
        std::unordered_set<node> getPredecessors(node Node) const {
            assert("The node doesn't exist!" && hasNode(Node));
            if(predecessors.find(Node) == predecessors.end()) return std::unordered_set<node>();
            return predecessors.at(Node);
        }
        /*
            Gets access to a copy of all the nodes pointed from a specific node.
            @param Node: the node id.
            @return An unordered_set with all the successors of the node.
        */
        std::unordered_set<node> getSuccessors(node Node) const {
            assert("The node doesn't exist!" && hasNode(Node));
            if(successors.find(Node) == successors.end()) return std::unordered_set<node>();
            return successors.at(Node);
        }

        /*
            Gets the number of edges linked to a node.
            @param Node: the node id.
            @return The degree of the node.
        */
        size_t degree(node Node) const override {
            assert("The node doesn't exist!" && hasNode(Node));
            return indegree(Node)+outdegree(Node);
        }
        /*
            Gets the number of edges pointing to a node.
            @param Node: the node id.
            @return The indegree of the node.
        */
        size_t indegree(node Node) const {
            assert("The node doesn't exist!" && hasNode(Node));
            size_t deg = 0;
            for(node n : getPredecessors(Node)) {
                deg += pair_to_edges.at(pair(n, Node)).size();
            }
            return deg;
        }
        /*
            Gets the number of edges that originate from a node.
            @param Node: the node id.
            @return The outdegree of the node.
        */
        size_t outdegree(node Node) const {
            assert("The node doesn't exist!" && hasNode(Node));
            size_t deg = 0;
            for(node n : getSuccessors(Node)) {
                deg += pair_to_edges.at(pair(Node, n)).size();
            }
            return deg;
        }
        /*
            @return The total number of nodes in the graph.
        */
        size_t order() const override {
            return nodes.size();
        }
        /*
            @return The total number of edges in the graph.
        */
        size_t size() const override {
            return edges.size();
        }
    };
}

#endif