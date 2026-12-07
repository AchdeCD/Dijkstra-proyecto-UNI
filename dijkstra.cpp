#include <iostream>
#include <list>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <map>

#define MAX_DISTANCE_OF_NODES 100

class Node{
    public:
    int accumulatedCost=-1;
    char Name;

    Node* Predecesor=nullptr;
    std::list<std::pair<Node*, int>> neighbors; // vecino y la distancia a ese vecino
};

using Graph = std::vector<Node*>;

Graph CreateGraph(int numNodes){//algoritmo para crear un grafo aleatorio, es masomenos complejo
    if(numNodes < 3){
        return {};
    }
    
    std::vector<Node*> graph;
    
    char names = 'A';
    for(int i = 0; i < numNodes; i++){
        Node* nodes = new Node();
        nodes->Name = names++;
        graph.push_back(nodes);
    }

    for(int i = 0; i < numNodes; i++){
        
        int numNeighbors = rand() % 2 + 1;

        for(int j = 0; j < numNeighbors; j++){

            bool succesfulneighbour = false;
            int vecinoElegido = 0;
            while(!succesfulneighbour){
                succesfulneighbour = true;
                vecinoElegido = rand() % numNodes;
                if(vecinoElegido == i){
                    succesfulneighbour = false;
                    continue;
                }
                for (const auto& edge : graph[i]->neighbors) {
                    if (edge.first == graph[vecinoElegido]) {
                        succesfulneighbour = false;
                        break;
                    }
                }

            }
            int distance = rand() % MAX_DISTANCE_OF_NODES + 1;
            ((graph[i])->neighbors).push_back(std::make_pair(graph[vecinoElegido], distance));
            ((graph[vecinoElegido])->neighbors).push_back(std::make_pair(graph[i], distance));   
        
        }
    }
    for(int i = 0; i < numNodes; i++){//si un nodo tiene menos de 2 vecinos, se le asigna un vecino aleatorio
        if(graph[i]->neighbors.size()<2){
            bool succesfulneighbour = false;
            int aea = 0;
            while(!succesfulneighbour){
                succesfulneighbour = true;
                aea = rand() % numNodes;
                if(aea == i){
                    succesfulneighbour = false;
                    continue;
                }
                for (const auto& edge : graph[i]->neighbors) {
                    if (edge.first == graph[aea]) {
                        succesfulneighbour = false;
                        break;
                    }
                }

            }

            int distance = rand() % MAX_DISTANCE_OF_NODES + 1;
            ((graph[i])->neighbors).push_back(std::make_pair(graph[aea], distance));
            ((graph[aea])->neighbors).push_back(std::make_pair(graph[i], distance));   
        }
    }



    return graph;
}

void CleanGraphCosts(Graph& graph) {
    for (Node* node : graph) {
        node->accumulatedCost = -1;
    }
}

void FreeGraph(Graph& graph) {
    for (Node* node : graph) {
        delete node;
    }
    graph.clear();
}


void DijkstraAlgorithm(Node* StartingNode){

    std::multimap<int, Node*> unvisitedNodes;
    std::list<Node*> visitedNodes;

    StartingNode->accumulatedCost = 0;
    unvisitedNodes.emplace(0,StartingNode);


    while(!unvisitedNodes.empty()){

        Node* currentNode = unvisitedNodes.begin()->second;

        unvisitedNodes.erase(unvisitedNodes.begin());

        for(auto neighbor : currentNode->neighbors){

            Node* neighborNode = neighbor.first;
            int distance = neighbor.second;

            if(std::find(visitedNodes.begin(), visitedNodes.end(), neighborNode) == visitedNodes.end()){
                int oldCost = neighborNode->accumulatedCost;
                int newCost = currentNode->accumulatedCost + distance;
                if(neighborNode->accumulatedCost == -1 || newCost < neighborNode->accumulatedCost){
                    neighborNode->Predecesor = currentNode;
                    neighborNode->accumulatedCost = newCost;
                }
                auto [first, last] = unvisitedNodes.equal_range(oldCost);
                for (auto it = first; it != last; ++it) {
                    if(it->second == neighborNode){
                        unvisitedNodes.erase(it);
                        break;
                    }
                }
                unvisitedNodes.emplace(neighborNode->accumulatedCost, neighborNode);

            }
        }

        visitedNodes.push_back(currentNode);
    }

}


int main(){
    srand(time(0));
    std::cout<<"¿Cuantos Nodos quieres crear? (minimo 3): ";
    int numNodes;
    std::cin >> numNodes;
    if(numNodes < 3){
        std::cout << "El número de nodos debe ser al menos 3." << std::endl;
        return 1;
    }
    Graph graph = CreateGraph(numNodes);
    for(int i = 0; i < graph.size(); i++){
        std::cout <<std::endl<< "Node " << graph[i]->Name;
        for(auto neighbor : graph[i]->neighbors){
            std::cout<<std::endl << "      -> " << neighbor.first->Name << " (distancia: " << neighbor.second << ")";
        }
    }

    bool continueCalculating = true;
    while(continueCalculating){
        std::cout<<std::endl<<"Desde que nodo quieres calcular la distancia acumulada? (A, B, C, ...): ";
        char startNodeName;
        std::cin >> startNodeName;
        if(startNodeName < 'A' || startNodeName >= 'A' + numNodes){
            std::cout << "Nodo inválido." << std::endl;
            return 1;

        }

        Node* startNode = graph[startNodeName - 'A'];
        CleanGraphCosts(graph);
        DijkstraAlgorithm(startNode);
        
        for(int i = 0; i < graph.size(); i++){
            std::cout << "Distancia desde " << startNode->Name << " hasta " << graph[i]->Name << ": " << graph[i]->accumulatedCost << "Camino: ";
            Node* currentNode = graph[i];
            while(currentNode != nullptr){
                std::cout << currentNode->Name;
                if(currentNode->Predecesor != nullptr){
                    std::cout << " <- ";
                }
                currentNode = currentNode->Predecesor;
            }
            std::cout << std::endl;
        }
        
        
        std::cout << "¿Quieres calcular otra distancia acumulada? (s/n): ";
        char response;
        std::cin >> response;
        
        if(response == 'n' || response == 'N'){
            continueCalculating = false;
        }else{
            continueCalculating = true;
        }

    }
    FreeGraph(graph);

    return 0;
}