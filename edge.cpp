#include "edge.h"
#include "graph.h"
#include "qpainter.h"

Edge::Edge() {
    setPen(QPen(Qt::red,5));
    setZValue(-1);
    start=0;
    end=0;
}
Edge::Edge(int st, int _end, Graph* gr):start(st),end(_end),graph(gr){
    setPen(QPen(Qt::red,5));
    setZValue(-1);
    setLine(graph->vertX(st),graph->vertY(st),graph->vertX(_end),graph->vertY(_end));
}

Edge::Edge(const Edge& other){
    setPen(QPen(Qt::red,5));
    setZValue(-1);
    start=other.start;
    end=other.end;
    graph=other.graph;
}

Edge& Edge::operator= (const Edge& other){
    setPen(QPen(Qt::red,5));
    setZValue(-1);
    start=other.start;
    end=other.end;
    graph=other.graph;
    return *this;
}
void Edge::updatePosition() {
    if (graph) {
        prepareGeometryChange();

        setLine(graph->vertX(start), graph->vertY(start),
                graph->vertX(end),   graph->vertY(end));
        int newWeight = graph->getDistanceBetweenVertices(start, end);
        graph->getVertex(start)->setDiam(end, newWeight);
        graph->getVertex(end)->setDiam(start, newWeight);
    }
}
void Edge::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QGraphicsLineItem::paint(painter, option, widget);

    if (graph) {
        int weight = graph->getDistanceBetweenVertices(start, end);
        QString text = QString::number(weight);
        QLineF l = line();
        QPointF center = l.center();
        painter->setPen(Qt::white);
        painter->setFont(QFont("Arial", 10, QFont::Bold));
        painter->drawText(center + QPointF(-10, -5), text);
    }
}
