#include "ListGraph.h"

ListGraph::ListGraph( int size )
:   adjacencyLists( size )
{}

ListGraph::ListGraph( const IGraph & graph )
{
    adjacencyLists.resize( graph.VerticesCount() );
    for ( int i = 0; i < graph.VerticesCount(); ++i )
        adjacencyLists[i] = graph.GetNextVertices( i );
}

//Добавление ребра. Пихаем конечную вершину в вектор начальной вершины
void ListGraph::AddEdge( int from, int to )
{
    assert( 0 <= from && ( size_t )from < adjacencyLists.size() );
    assert( 0 <= to && ( size_t )to < adjacencyLists.size() );
    adjacencyLists[from].push_back( to );
}


int ListGraph::VerticesCount() const
{
    return ( int )adjacencyLists.size();
}

//Возвращает вектор вершин в которые можем прийти из текущей
std::vector< int > ListGraph::GetNextVertices( int vertex ) const
{
    assert( 0 <= vertex && ( size_t )vertex < adjacencyLists.size() );
    return adjacencyLists[vertex];
}

//Возвращает вектор вершин из которых можно попасть в текущую
std::vector< int > ListGraph::GetPrevVertices( int vertex ) const
{
    assert( 0 <= vertex && ( size_t )vertex < adjacencyLists.size() );
    std::vector< int > prevVertices;

    for ( int from = 0; ( size_t )from < adjacencyLists.size(); ++from )
    {
        for ( int to : adjacencyLists[from] )
        {
            if ( to == vertex )
                prevVertices.push_back( from );
        }
    }
    return prevVertices;
}