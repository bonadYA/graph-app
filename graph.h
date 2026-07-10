#ifndef GRAPH_H
#define GRAPH_H
#include "caritem.h"
#include "vertex.h"
#include <QGraphicsScene>
#include "edge.h"
const int INF=2147483647;
class Graph: public QGraphicsScene
{
    Q_OBJECT
private:
    QVector<Vertex*> vertexes;
    QVector<Edge*> edges;
    Vertex* selVertex;
    CarItem* car;
    QVector<std::tuple<int, int, bool>> vert;
    int startRouteVertex = -1;
    int endRouteVertex = -1;
public:
    Graph();
    void addVertex(Vertex* vert);
    void addEdge(Edge* edge);
    void addEdge(int a,int b);
    void autoRecalculateRoute();
    void setStartRouteVertex (int n){startRouteVertex = n;}
    void setEndRouteVertex ( int n){endRouteVertex = n;}
    int getStartRouteVertex (){return startRouteVertex;}
    int getEndRouteVertex (){return endRouteVertex;}
    void startCarMovement(const QVector<int>& path);
    int size(){return vertexes.size();}
    Vertex* getSelVertex(){return selVertex;}
    Vertex* getVertex(int n){return vertexes[n];}
    Edge* findEdge(int a,int b);
    void setSelVertex(Vertex* con){selVertex=con;}
    int getDistanceBetweenVertices(int a, int b);
    qreal vertX(int n);
    void clearPathColoring();
    qreal vertY (int n);
    //dekstr
    void updateEdges();
    void way(QVector<int>&);
    int finMinUn();
    void prbr(int a);
    QVector<int> finWay(int a, int b, int& c);
    void save(QTextStream& out);
    void load(QTextStream& in);
};

#endif // GRAPH_H
