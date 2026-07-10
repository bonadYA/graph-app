#include "graph.h"
#include "caritem.h"
#include "vertex.h"

Graph::Graph() {
    selVertex=nullptr;
    vert.resize(vertexes.size());
    car = new CarItem();
    addItem(car);
    car->hide();
}
// void Graph::addVertex(Vertex* vert){
//     if(!vertexes.contains(vert)){
//         vertexes.append(vert);
//         addItem(vertexes.back());
//     }
// }
void Graph::addVertex(Vertex* vertex) {
    if (vertex && !vertexes.contains(vertex)) {
        vertex->setNumber(vertexes.size());
        vertex->setPos(2,7);

        vertexes.append(vertex);
        vert.resize(vertexes.size());
        addItem(vertex);
        this->update();
    }
}
void Graph::addEdge(Edge* edge){
    if(!edges.contains(edge)){
        edges.append(edge);
        addItem(edges.back());
    }
}

int Graph::getDistanceBetweenVertices(int a, int b) {
    if (a < 0 || a >= vertexes.size() || b < 0 || b >= vertexes.size()) return INF;

    qreal x1 = vertX(a);
    qreal y1 = vertY(a);
    qreal x2 = vertX(b);
    qreal y2 = vertY(b);

    qreal dx = x2 - x1;
    qreal dy = y2 - y1;
    qreal distance = std::sqrt(dx * dx + dy * dy);

    return std::round(distance);
}


void Graph::addEdge(int a,int b){
        Edge* A=new Edge(a,b,this);
        edges.append(A);
        addItem(A);
}

qreal Graph::vertX(int n) {
    if (n < 0 || n >= vertexes.size()) return 0;
    return vertexes[n]->scenePos().x() + (SIZE / 2.0);
}

qreal Graph::vertY(int n) {
    if (n < 0 || n >= vertexes.size()) return 0;
    return vertexes[n]->scenePos().y() + (SIZE / 2.0);
}
void Graph::updateEdges() {
    for (Edge* edge : std::as_const(edges)) {
        if (edge) {
            edge->updatePosition();
        }
    }
}
//




    int Graph::finMinUn() {
        int b = -1;
        int numb = vertexes.size();
        int temp{ INF };

        for (int i = 0; i < numb; ++i) {
            if (std::get<2>(vert[i]) == false && std::get<0>(vert[i]) < temp) {
                temp = std::get<0>(vert[i]);
                b = i;
            }
        }

        if (b != -1) {
            std::get<2>(vert[b]) = true;
        }

        return b;
    }


void Graph::prbr(int a) {
    int numb=vertexes.size();
    for (int i = 0; i < numb; ++i) {
        if (vertexes[a]->getDiam(i)< INF) {
            if (std::get<0>(vert[i]) > std::get<0>(vert[a]) + vertexes[a]->getDiam(i)) {
                std::get<0>(vert[i]) = std::get<0>(vert[a]) + vertexes[a]->getDiam(i);
                std::get<1>(vert[i]) = a;
            }
        }
    }
}

QVector<int> Graph::finWay(int a, int b, int& c) {
    int numb = vertexes.size();

    if (a >= numb || b >= numb || a < 0 || b < 0) {
        throw 1;
    }

    for (int i = 0; i < numb; ++i) {
        std::get<0>(vert[i]) = INF;
        std::get<1>(vert[i]) = -1;
        std::get<2>(vert[i]) = false;
    }

    std::get<0>(vert[a]) = 0;
    std::get<1>(vert[a]) = a;

    for (int i = 0; i < numb; ++i) {
        int x = finMinUn();

        if (x == -1) {
            break;
        }
        prbr(x);
    }
    if (std::get<0>(vert[b]) == INF) {
        c = -1; // Пути не существует
        return QVector<int>{};
    }
    c = std::get<0>(vert[b]);

    QVector<int> A;
    int d = b;

    while (d != a) {
        A.push_back(d);
        d = std::get<1>(vert[d]);
        if (d == -1) {
            c = -1;
            return QVector<int>{};
        }
    }
    A.push_back(a);
    std::reverse(A.begin(), A.end());
    return A;
}


void Graph::way(QVector<int>& vec){
    clearPathColoring();
    if(!vec.isEmpty()){
    for(const auto i : vec){
        vertexes[i]->setBrush(Qt::green);
        int siz=vec.size();
        for(int i=0;i<siz-1;++i){
            findEdge(vec[i],vec[i+1])->setPaint(Qt::green);
        }
    }
    }
    this->update();
}


Edge* Graph::findEdge(int a,int b){
    for(Edge* it : std::as_const(edges)){
        if ((it->getStart()==a && it->getEnd()==b)||(it->getStart()==b && it->getEnd()==a)){
            return it;
        }
    }
    return nullptr;
}

void Graph::autoRecalculateRoute() {
    if (startRouteVertex == -1 || endRouteVertex == -1) {
        return;
    }

    int totalCost = 0;
    QVector<int> path = finWay(startRouteVertex, endRouteVertex, totalCost);

    way(path);
}

void Graph::clearPathColoring() {
    // startRouteVertex = -1;
    // endRouteVertex = -1;
    for (Vertex* v : std::as_const(vertexes)) {
        if (v) {
            v->setBrush(Qt::red);
        }
    }

    for (Edge* e : std::as_const(edges)) {
        if (e) {
            e->resetColor();
        }
    }

    this->update();
}

void Graph::startCarMovement(const QVector<int>& path) {
    if (path.isEmpty()) return;

    QVector<QPointF> coordPath;
    for (int vertIndex : path) {
        if (vertIndex >= 0 && vertIndex < vertexes.size()) {
            qreal x = vertX(vertIndex);
            qreal y = vertY(vertIndex);
            coordPath.append(QPointF(x, y));
        }
    }

    if (coordPath.size() >= 2) {
        car->show();
        car->moveAlongPath(coordPath);
    }
}


void Graph::save(QTextStream& out) {
    out << vertexes.size() << "\n";
    for (int i = 0; i < vertexes.size(); ++i) {
        if (vertexes[i]) {
            out << vertexes[i]->scenePos().x() << " " << vertexes[i]->scenePos().y() << "\n";
        }
    }

    out << edges.size() << "\n";

    for (int i = 0; i < edges.size(); ++i) {
        if (edges[i]) {
            out << edges[i]->getStart() << " " << edges[i]->getEnd() << "\n";
        }
    }
}

void Graph::load(QTextStream& in) {
    vertexes.clear();
    edges.clear();
    vert.clear();
    this->clear();

    selVertex = nullptr;
    startRouteVertex = -1;
    endRouteVertex = -1;

    car = new CarItem();
    this->addItem(car);
    car->hide();


    int numVertices = 0;
    if (!(in >> numVertices)) return;

    vert.resize(numVertices);

    for (int i = 0; i < numVertices; ++i) {
        qreal x = 0, y = 0;
        in >> x >> y;
        Vertex* v = new Vertex(x, y, this);
        v->setNumber(i);
        vertexes.append(v);
        this->addItem(v);
    }


    int numEdges = 0;
    if (!(in >> numEdges)) {
        this->update();
        return;
    }

    int a = -1, b = -1;
    for (int i = 0; i < numEdges; ++i) {
        if (in >> a >> b) {

            if (a >= 0 && a < vertexes.size() && b >= 0 && b < vertexes.size()) {

                Edge* edge = new Edge(a, b, this);
                edges.append(edge);
                this->addItem(edge);


                int weight = getDistanceBetweenVertices(a, b);
                vertexes[a]->setDiam(b, weight);
                vertexes[b]->setDiam(a, weight);
            }
        }
    }


    this->update();
}
