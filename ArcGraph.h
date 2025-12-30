#ifndef ARCGRAPH_H
#define ARCGRAPH_H

#include "IGraph.h"
#include <vector>

struct Edge
{
	int from;
	int to;
	Edge( int _from, int _to )
	:   from( _from ),
	    to( _to )
	{}
};

class ArcGraph : public IGraph
{
public:
	ArcGraph( int size );
	ArcGraph( const IGraph & other );
	~ArcGraph() override = default;
	ArcGraph & operator = ( const ArcGraph & ) = delete;

	void AddEdge( int from, int to ) override;
	int VerticesCount() const override;

	std::vector< int > GetNextVertices( int vertex ) const override;
	std::vector< int > GetPrevVertices( int vertex ) const override;

private:
	std::vector< Edge > edges;
	int verticesCount;
};

#endif