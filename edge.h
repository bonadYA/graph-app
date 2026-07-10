#ifndef EDGE_H
#define EDGE_H
#include "qpen.h"
#include <QGraphicsLineItem>

class Graph;
class Edge:public QObject, public QGraphicsLineItem
{
    Q_OBJECT;
private:
    int start;
    int end;
    Graph* graph;
public:
    Edge();
    Edge(int st, int end, Graph* gr);
    Edge(const Edge& other);
    bool operator == (Edge& oth) const {
        return (start== oth.start&&end==oth.end&&graph==oth.graph);
    }
    int getStart() const { return start; }
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget);
    int getEnd() const { return end; }
    Edge& operator= (const Edge& othr);
    void setPaint(const QColor& color){
        setPen(QPen(color,5));
    }
    void resetColor() {
        setPen(QPen(Qt::red, 5));
        update();
    }
    void updatePosition();
};

#endif // EDGE_H
