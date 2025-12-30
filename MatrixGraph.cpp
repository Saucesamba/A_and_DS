#include "MatrixGraph.h"
#include <cassert>

MatrixGraph::MatrixGraph( int size )
:   adjacencyMatrix( size, std::vector< bool >( size, false ) )
{}

MatrixGraph::MatrixGraph( const IGraph & graph )
{
    adjacencyMatrix.resize( graph.VerticesCount(), std::vector< bool >( graph.VerticesCount(), false ) );

    for ( int i = 0; i < graph.VerticesCount(); ++i )
    {
        std::vector< int > next = graph.GetNextVertices( i );
        for ( int to : next )
            AddEdge(i, to); //вызываем метод добавления ребра - он выставляет в true ячейку матрицы смежности
    }
}

void MatrixGraph::AddEdge( int from, int to )
{
    assert( 0 <= from && ( size_t )from < adjacencyMatrix.size() );
    assert( 0 <= to && ( size_t )to < adjacencyMatrix.size() );
    //при добавлении просто ячейку переводим в true
    adjacencyMatrix[from][to] = true;
}

int MatrixGraph::VerticesCount() const
{
    return ( int )adjacencyMatrix.size();
}

std::vector< int > MatrixGraph::GetNextVertices( int vertex ) const
{
    assert( 0 <= vertex && ( size_t )vertex < adjacencyMatrix.size() );
    std::vector< int > nextVertices;

    //проход по строке таблицы
    for ( size_t i = 0; i < adjacencyMatrix.size(); ++i ) {
        //если true то пихаем в вектор
        if ( adjacencyMatrix[vertex][i] )
            nextVertices.push_back( i );
    }
    return nextVertices;
}

std::vector< int > MatrixGraph::GetPrevVertices( int vertex ) const
{
    assert( 0 <= vertex && ( size_t )vertex < adjacencyMatrix.size() );
    std::vector< int > prevVertices;

    //аналогично получению следующих вершин, только идем по столбцу и если true - пихаем в вектор
    for ( size_t i = 0; i < adjacencyMatrix.size(); ++i )
    {
        if ( adjacencyMatrix[i][vertex] )
            prevVertices.push_back(i);
    }
    return prevVertices;
}