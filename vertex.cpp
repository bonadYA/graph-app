#include "vertex.h"
#include <QPen>
#include "graph.h"
#include "edge.h"
#include "qpainter.h"

Vertex::Vertex(qreal x, qreal y, Graph* _graph)
    : QGraphicsEllipseItem(0, 0, SIZE, SIZE) {
    number = 0;
    graph = _graph;
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    setPen(QPen(Qt::black, 3));
    setBrush(Qt::red);
    setPos(x, y);
}

Vertex::Vertex(const Vertex& other) : QGraphicsEllipseItem(0, 0, SIZE, SIZE) {
    graph = other.graph;
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    setRect(other.rect());
    setPos(other.pos());
    setPen(other.pen());
    setBrush(other.brush());
    number = other.number;
    connected = other.connected;
}

Vertex::Vertex(int n, qreal x, qreal y, Graph* _graph)
    : QGraphicsEllipseItem(0, 0, SIZE, SIZE) { // Важно: тут 0, 0
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    graph = _graph;
    number = n;
    setPen(QPen(Qt::black, 3));
    setBrush(Qt::red);
    setPos(x, y); // Устанавливаем позицию на сцене
}

Vertex& Vertex::operator=(const Vertex& other) {
    if (this == &other) return *this;
    graph = other.graph;
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    setPos(other.pos());
    number = other.number;
    connected = other.connected;
    return *this;
}

void Vertex::setDiam(int n, int diam) {
    connected[n] = diam; // Оптимизировано, map сделает это сам
}

void Vertex::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (graph && graph->getSelVertex() != nullptr) {
        if (graph->getSelVertex() == this) {
            graph->setSelVertex(nullptr);
            qDebug()<<"tot zhe";
        } else {
            graph->getSelVertex()->connect(*this, 10);
            qDebug()<<"connected"<<graph->getSelVertex()->getNumber()<<'&'<<number;
            graph->setSelVertex(nullptr);
        }
    } else if (graph) {
        graph->setSelVertex(this);
        qDebug()<<"is selected";
    }
    emit rectClicked();
    QGraphicsEllipseItem::mousePressEvent(event);
}

void Vertex::connect(Vertex& other, int diam) {
        if (!isConnected(other.number)) {
            connected[other.number] = diam;
            other.connected[number] = diam;
            graph->addEdge(number, other.number);
        }
}

bool Vertex::isConnected(int n) {
    return connected.find(n) != connected.end();
}

QVariant Vertex::itemChange(GraphicsItemChange change, const QVariant &value) {
    if (change == QGraphicsItem::ItemPositionHasChanged) {
        if (graph) {
            graph->updateEdges();
            graph->autoRecalculateRoute();
        }
    }
    return QGraphicsEllipseItem::itemChange(change, value);
}

void Vertex::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QGraphicsEllipseItem::paint(painter, option, widget);
    QFont font = painter->font();
    font.setBold(true);
    font.setPixelSize(SIZE * 0.5);
    painter->setFont(font);
    painter->setPen(Qt::white);
    QString text = QString::number(number);
    painter->drawText(rect(), Qt::AlignCenter, text);
}
int Vertex::getDiam(int n){
    if (connected.find(n)!=connected.end()){
        return connected[n];
    }
    return INF;
}
