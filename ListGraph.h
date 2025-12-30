#ifndef LISTGRAPH_H
#define LISTGRAPH_H

#include "IGraph.h"
#include <vector>
#include <cassert>

class ListGraph : public IGraph
{
public:
    ListGraph( int size );
    ListGraph( const IGraph & graph );
    ~ListGraph() override = default;

    ListGraph & operator = ( const ListGraph & ) = delete;

    void AddEdge( int from, int to ) override;
    int VerticesCount() const override;

    std::vector< int > GetNextVertices( int vertex ) const override;
    std::vector< int > GetPrevVertices( int vertex ) const override;

private:
    std::vector< std::vector< int > > adjacencyLists;
};

#endif