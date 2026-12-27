#include "CellWidget.h"
#include "Cell.h"
#include "Symbol.h"
#include "Shape.h"
#include "Instance.h"
#include "Term.h"
#include "Net.h"
#include "Node.h"
#include "Line.h"

#include <vector>

#include <QResizeEvent>
#include <QKeyEvent>
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QFont>
#include <QPolygon>

using namespace std;

namespace Netlist {

    static const int scrollStep = 20;
    static const int textWidth  = 100;
    static const int textHeight = 16;

    CellWidget::CellWidget(QWidget* parent)
    :QWidget(parent), cell_(nullptr), viewport_(-60,0,440,500)
    {
        setAttribute(Qt::WA_OpaquePaintEvent);
        setAttribute(Qt::WA_NoSystemBackground);
        setAttribute(Qt::WA_StaticContents);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        setFocusPolicy(Qt::StrongFocus);
        setMouseTracking(true);
    }

    CellWidget::~CellWidget()
    {}

    void CellWidget::setCell(Cell* cell)
    {
        cell_ = cell;
        repaint();
    }

    QSize CellWidget::minimumSizeHint() const
    {
        return QSize(500,500);
    }

    void CellWidget::resizeEvent(QResizeEvent* event)
    {
        viewport_.setX2(viewport_.getX1() + event -> size().width());
        viewport_.setY1(viewport_.getY2() - event -> size().height());
        repaint();
    }

    void CellWidget::keyPressEvent(QKeyEvent* event)
    {
        switch(event -> key()) {
            case Qt::Key_Left:  goLeft();  break;
            case Qt::Key_Right: goRight(); break;
            case Qt::Key_Up:    goUp();    break;
            case Qt::Key_Down:  goDown();  break;
            default:            QWidget::keyPressEvent(event);
        }
    }

    void CellWidget::goLeft()
    {
        viewport_.translate(-scrollStep, 0);
        repaint();
    }

    void CellWidget::goRight()
    {
        viewport_.translate(scrollStep, 0);
        repaint();
    }

    void CellWidget::goUp()
    {
        viewport_.translate(0, scrollStep);
        repaint();
    }

    void CellWidget::goDown()
    {
        viewport_.translate(0, -scrollStep);
        repaint();
    }

    void CellWidget::paintEvent(QPaintEvent*)
    {
        QPainter painter(this);
        painter.setFont(QFont("Monospace", 9, QFont::Bold));
        painter.setBackground(QBrush(Qt::black));
        painter.eraseRect(QRect(QPoint(0,0), size()));
        if(cell_ == nullptr) return;

        drawInstances(painter);
        drawNets(painter);
        drawInstanceTerms(painter);
        drawCellTerms(painter);
    }

    void CellWidget::drawInstances(QPainter& painter) const
    {
        painter.setPen(QPen(Qt::darkGreen, 3));
        painter.setBrush(Qt::NoBrush);

        const vector<Instance*>& instances = cell_ -> getInstances();
        for( size_t i = 0; i != instances.size(); ++i)
        {
            const Point position = instances.at(i) -> getPosition();
            const Symbol* symbol   = instances.at(i) -> getMasterCell() -> getSymbol();
            const vector<Shape*> shapes = symbol -> getShapes();

            for( size_t j = 0; j != shapes.size(); ++j)
            {
                const QRect rect = boxToScreenRect(shapes.at(j) -> getBoundingBox().translate(position));

                if(LineShape* line = dynamic_cast<LineShape*>(shapes.at(j)))
                {
                    Point source(line -> getX1(), line -> getY1());
                    Point target(line -> getX2(), line -> getY2());
                    painter.drawLine(pointToScreenPoint(source.translate(position)), pointToScreenPoint(target.translate(position)));
                } else if(ArcShape* arc = dynamic_cast<ArcShape*>(shapes.at(j))) {
                    painter.drawArc(rect, arc -> getStart()*16, arc -> getSpan()*16);
                } else if(dynamic_cast<BoxShape*>(shapes.at(j))) {
                    painter.drawRect(rect);
                } else if(dynamic_cast<EllipseShape*>(shapes.at(j))) {
                    painter.drawEllipse(rect);
                }
            }

            const QRect symbolRect = boxToScreenRect(symbol -> getBoundingBox().translate(position));
            const QRect nameRect(symbolRect.x(), symbolRect.bottom()+6, 2*textWidth, textHeight);
            painter.drawText(nameRect, Qt::AlignLeft|Qt::AlignTop, QString::fromStdString(instances.at(i) -> getName()));
        }
    }

    void CellWidget::drawInstanceTerms(QPainter& painter) const
    {
        painter.setPen(QPen(Qt::red, 1));
        painter.setBrush(QBrush(Qt::red));

        const vector<Instance*>& instances = cell_ -> getInstances();
        for( size_t i = 0; i != instances.size(); ++i)
        {
            const Cell*          master = instances.at(i) -> getMasterCell();
            const vector<Term*>& terms  = instances.at(i) -> getTerms();

            for( size_t j = 0; j != terms.size(); ++j)
            {
                const QPoint center = pointToScreenPoint(terms.at(j) -> getPosition());
                painter.drawRect(center.x()-4, center.y()-4, 8, 8);

                const TermShape* shape = master -> getSymbol() -> getTermShape(master -> getTerm(terms.at(j) -> getName()));
                if(shape == nullptr) continue;

                const int left  = center.x() - 6 - textWidth;
                const int right = center.x() + 6;
                const int above = center.y() - 4 - textHeight;
                const int below = center.y() + 4;
                QRect rect;
                int   flags = 0;
                switch(shape -> getAlign()) {
                    case TermShape::TopLeft:     rect = QRect(left,  above, textWidth, textHeight); flags = Qt::AlignRight|Qt::AlignBottom; break;
                    case TermShape::TopRight:    rect = QRect(right, above, textWidth, textHeight); flags = Qt::AlignLeft |Qt::AlignBottom; break;
                    case TermShape::BottomLeft:  rect = QRect(left,  below, textWidth, textHeight); flags = Qt::AlignRight|Qt::AlignTop;    break;
                    case TermShape::BottomRight: rect = QRect(right, below, textWidth, textHeight); flags = Qt::AlignLeft |Qt::AlignTop;    break;
                }
                painter.drawText(rect, flags, QString::fromStdString(terms.at(j) -> getName()));
            }
        }
    }

    void CellWidget::drawCellTerms(QPainter& painter) const
    {
        painter.setPen(QPen(Qt::red, 1));
        painter.setBrush(QBrush(Qt::red));

        const vector<Term*>& terms = cell_ -> getTerms();
        for( size_t i = 0; i != terms.size(); ++i)
        {
            const QPoint tip = pointToScreenPoint(terms.at(i) -> getPosition());

            const int side = (terms.at(i) -> getDirection() == Term::Out) ? 1 : -1;
            QPolygon arrow;
            arrow << tip
                  << QPoint(tip.x() + side* 8, tip.y()-8)
                  << QPoint(tip.x() + side*20, tip.y()-8)
                  << QPoint(tip.x() + side*20, tip.y()+8)
                  << QPoint(tip.x() + side* 8, tip.y()+8);
            painter.drawPolygon(arrow);

            const int textX = (side > 0) ? tip.x()+4 : tip.x()-4-textWidth;
            const int flags = ((side > 0) ? Qt::AlignLeft : Qt::AlignRight) | Qt::AlignTop;
            painter.drawText(QRect(textX, tip.y()+10, textWidth, textHeight), flags, QString::fromStdString(terms.at(i) -> getName()));
        }
    }

    void CellWidget::drawNets(QPainter& painter) const
    {
        painter.setPen(QPen(Qt::cyan, 1));
        painter.setBrush(QBrush(Qt::cyan));

        const vector<Net*>& nets = cell_ -> getNets();
        for( size_t i = 0; i != nets.size(); ++i)
        {
            const vector<Line*>& lines = nets.at(i) -> getLines();
            for( size_t j = 0; j != lines.size(); ++j)
            {
                painter.drawLine(pointToScreenPoint(lines.at(j) -> getSourcePosition()), pointToScreenPoint(lines.at(j) -> getTargetPosition()));
            }

            const vector<Node*>& nodes = nets.at(i) -> getNodes();
            for( size_t j = 0; j != nodes.size(); ++j)
            {
                if(nodes.at(j) == nullptr) continue;
                if(nodes.at(j) -> getDegree() > 2)
                {
                    painter.drawEllipse(pointToScreenPoint(nodes.at(j) -> getPosition()), 5, 5);
                }
            }
        }
    }

}
