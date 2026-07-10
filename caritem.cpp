#include "caritem.h"
#include <QPainter>

CarItem::CarItem(QGraphicsItem *parent) : QGraphicsObject(parent), m_currentPointIndex(0) {
    setZValue(10);
    m_animation = new QVariantAnimation(this);

    connect(m_animation, &QVariantAnimation::finished, this, &CarItem::moveToNextPoint);
    connect(m_animation, &QVariantAnimation::valueChanged, this, [this](const QVariant &value) {
        setPos(value.toPointF());
    });
}

QRectF CarItem::boundingRect() const {
    return QRectF(-10, -10, 20, 20);
}

void CarItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setBrush(Qt::blue);
    painter->setPen(QPen(Qt::darkBlue, 2));
    painter->drawEllipse(boundingRect());
    painter->restore();
}

void CarItem::moveAlongPath(const QVector<QPointF> &points) {
    m_animation->stop();
    m_pathPoints = points;
    m_currentPointIndex = 0;

    if (m_pathPoints.size() < 2) return;
    setPos(m_pathPoints[0]);
    moveToNextPoint();
}

void CarItem::moveToNextPoint() {
    m_currentPointIndex++;
    if (m_currentPointIndex >= m_pathPoints.size()) {
        return;
    }

    QPointF startPos = pos();
    QPointF endPos = m_pathPoints[m_currentPointIndex];
    m_animation->setStartValue(startPos);
    m_animation->setEndValue(endPos);
    qreal distance = QLineF(startPos, endPos).length();
    int duration = static_cast<int>((distance / 150.0) * 1000);

    m_animation->setDuration(qMax(100, duration));
    m_animation->start();
}
