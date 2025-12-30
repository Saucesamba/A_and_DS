#include <iostream>
#include "IGraph.h"
#include "ListGraph.h"
#include "MatrixGraph.h"
#include "SetGraph.h"
#include "ArcGraph.h"
#include "Bypass.h"

void testGraph( const IGraph & graph )
{
    std::cout << "Vertices count: " << graph.VerticesCount() << std::endl;

    std::cout << "BFS:\n";
    mainBFS( graph, []( int vertex ) { std::cout << vertex << " "; } );
    std::cout << std::endl;

    std::cout << "DFS:\n";
    mainDFS( graph, []( int vertex ) { std::cout << vertex << " "; } );
    std::cout << std::endl;

    std::cout << std::endl;
}

int main() {
    //Создали исходный граф
    ListGraph listGraph( 7 );
    listGraph.AddEdge( 0, 1 );
    listGraph.AddEdge( 0, 5 );
    listGraph.AddEdge( 1, 2 );
    listGraph.AddEdge( 1, 3 );
    listGraph.AddEdge( 1, 5 );
    listGraph.AddEdge( 1, 6 );
    listGraph.AddEdge( 3, 2 );
    listGraph.AddEdge( 3, 4 );
    listGraph.AddEdge( 3, 6 );
    listGraph.AddEdge( 5, 4 );
    listGraph.AddEdge( 5, 6 );
    listGraph.AddEdge( 6, 4 );

    //делаем обход в глубину и в ширину для лист графа
    testGraph( listGraph );

    //через копирующий конструктор копируем лист граф в матрикс граф
    MatrixGraph matrixGraph( listGraph );
    //делаем обход в глубину и в ширину для матрикс графа
    testGraph( matrixGraph );

    //через копирующий конструктор копируем матрикс граф в сет граф
    SetGraph setGraph( matrixGraph );
    //делаем обход в глубину и в ширину для сет графа
    testGraph( setGraph );

    //через копирующий конструктор копируем сет граф в арк граф
    ArcGraph arcGraph( setGraph );
    //делаем обход в глубину и в ширину для арк графа
    testGraph( arcGraph );

    //через копирующий конструктор копируем арк граф в лист граф
    ListGraph listGraph2( arcGraph );
    //делаем обход в глубину и в ширину для лист графа
    testGraph( listGraph2 );

    return 0;
}