#ifndef CARITEM_H
#define CARITEM_H

#include <QGraphicsObject>
#include <QVariantAnimation>


class CarItem : public QGraphicsObject {
    Q_OBJECT
    Q_PROPERTY(QPointF pos READ pos WRITE setPos)

public:
    CarItem(QGraphicsItem *parent = nullptr);


    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;


    void moveAlongPath(const QVector<QPointF> &points);

private slots:
    void moveToNextPoint();

private:
    QVector<QPointF> m_pathPoints;
    int m_currentPointIndex;
    QVariantAnimation *m_animation;
};

#endif // CARITEM_H
