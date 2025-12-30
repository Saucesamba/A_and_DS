#include "ArcGraph.h"
#include <cassert>

ArcGraph::ArcGraph( int size )
:   verticesCount( size )
{}

ArcGraph::ArcGraph( const IGraph & other )
:   verticesCount( other.VerticesCount() )
{
    for ( int i = 0; i < other.VerticesCount(); ++i )
    {
        std::vector< int > next = other.GetNextVertices( i );
        for ( int to : next )
            AddEdge( i, to );
    }
}

void ArcGraph::AddEdge( int from, int to )
{
    assert( 0 <= from && from < verticesCount );
    assert( 0 <= to && to < verticesCount );
    edges.emplace_back( from, to );
}

int ArcGraph::VerticesCount() const
{
    return verticesCount;
}

std::vector< int > ArcGraph::GetNextVertices( int vertex ) const
{
    assert( 0 <= vertex && vertex < verticesCount );
    std::vector< int > nextVertices;

    for ( const auto & edge : edges )
    {
        if ( edge.from == vertex )
            nextVertices.push_back( edge.to );
    }
    return nextVertices;
}

std::vector< int > ArcGraph::GetPrevVertices( int vertex ) const
{
    assert( 0 <= vertex && vertex < verticesCount );
    std::vector< int > prevVertices;

    for ( const auto & edge : edges )
    {
        if ( edge.to == vertex )
            prevVertices.push_back( edge.from );
    }
    return prevVertices;
}