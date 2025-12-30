#include "SetGraph.h"
#include <cassert>
SetGraph::SetGraph( int size )
:   adjacencySet( size )
{}

SetGraph::SetGraph( const IGraph & graph )
{
    adjacencySet.resize(graph.VerticesCount());

    for ( int i = 0; i < graph.VerticesCount(); ++i )
    {
        std::vector< int > next = graph.GetNextVertices( i );
        for ( int to : next )
            AddEdge( i, to );
    }
}

void SetGraph::AddEdge( int from, int to )
{
    assert( 0 <= from && ( size_t )from < adjacencySet.size() );
    assert( 0 <= to && ( size_t )to < adjacencySet.size() );
    adjacencySet[from].insert( to );
}

int SetGraph::VerticesCount() const
{
    return ( int )adjacencySet.size();
}

std::vector< int > SetGraph::GetNextVertices( int vertex ) const
{
    assert( 0 <= vertex && ( size_t )vertex < adjacencySet.size() );
    return std::vector< int >( adjacencySet[vertex].begin(), adjacencySet[vertex].end());
}

std::vector< int > SetGraph::GetPrevVertices( int vertex ) const
{
    assert( 0 <= vertex && ( size_t )vertex < adjacencySet.size() );
    std::vector< int > prevVertices;

    for ( size_t from = 0; from < adjacencySet.size(); ++from )
    {
        if ( adjacencySet[from].find( vertex ) != adjacencySet[from].end() )
            prevVertices.push_back( from );
    }
    return prevVertices;
}