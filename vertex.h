#ifndef VERTEX_H
#define VERTEX_H
#include "qobject.h"
#include <QGraphicsEllipseItem>
class Graph;
const qreal SIZE=30;
class Vertex: public QObject, public QGraphicsEllipseItem
{
    Q_OBJECT
private:
    int number;
    std::map<int,int> connected;
    Graph* graph;
protected:
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;
public:
    Vertex(qreal x,qreal y,Graph* graph);
    Vertex(const Vertex& other);
    Vertex(int n,qreal x,qreal y, Graph* graph);
    void setDiam(int n,int diam);
    int getDiam(int n);
    bool isConnected(int n);
    int getNumber(){
        return number;
    }
    void setNumber(int n){
        number=n;
    }
    void connect(Vertex&, int);
    bool operator == (Vertex& oth) const {
        return number== oth.number;
    }
    Vertex& operator= (const Vertex& othr);
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
signals:
    void rectClicked();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
};

#endif // VERTEX_H
