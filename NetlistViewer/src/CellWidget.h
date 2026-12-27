
#ifndef NETLIST_CELL_WIDGET_H
#define NETLIST_CELL_WIDGET_H

#include <QWidget>
#include <QRect>
#include <QPoint>
#include "Box.h"
#include "Point.h"

class QPainter;

namespace Netlist
{

    class Cell;

    // Dessin de la Cell. viewport_ est la zone visible, en coordonnees du schema
    class CellWidget : public QWidget
    {
      Q_OBJECT

    private:
      Cell* cell_;
      Box   viewport_;

    public:
                     CellWidget         (QWidget* parent = nullptr);
      virtual       ~CellWidget         ();
              void   setCell            (Cell* cell);
      inline  Cell*  getCell            () const { return cell_; }
      // Schema vers ecran.
      inline  int    xToScreenX         (int x) const { return x - viewport_.getX1(); }
      inline  int    yToScreenY         (int y) const { return viewport_.getY2() - y; }
      inline  QRect  boxToScreenRect    (const Box& box) const;
      inline  QPoint pointToScreenPoint (const Point& point) const;
      // Ecran vers schema.
      inline  int    screenXToX         (int x) const { return x + viewport_.getX1(); }
      inline  int    screenYToY         (int y) const { return viewport_.getY2() - y; }
      inline  Box    screenRectToBox    (const QRect& rect) const;
      inline  Point  screenPointToPoint (const QPoint& point) const;
      virtual QSize  minimumSizeHint    () const;
      virtual void   resizeEvent        (QResizeEvent* event);

    protected:
      virtual void   paintEvent         (QPaintEvent* event);
      virtual void   keyPressEvent      (QKeyEvent* event);

    public slots:
              void   goLeft             ();
              void   goRight            ();
              void   goUp               ();
              void   goDown             ();

    private:
              void   drawInstances      (QPainter& painter) const;
              void   drawInstanceTerms  (QPainter& painter) const;
              void   drawCellTerms      (QPainter& painter) const;
              void   drawNets           (QPainter& painter) const;
    };

    inline QPoint CellWidget::pointToScreenPoint(const Point& point) const
    {
        return QPoint(xToScreenX(point.getX()), yToScreenY(point.getY()));
    }

    inline Point CellWidget::screenPointToPoint(const QPoint& point) const
    {
        return Point(screenXToX(point.x()), screenYToY(point.y()));
    }

    // Le coin haut gauche de l'ecran (X1,Y2) 
    inline QRect CellWidget::boxToScreenRect(const Box& box) const
    {
        return QRect(xToScreenX(box.getX1()), yToScreenY(box.getY2()), box.getWidth(), box.getHeight());
    }

    inline Box CellWidget::screenRectToBox(const QRect& rect) const
    {
        return Box(screenXToX(rect.x()), screenYToY(rect.y()), screenXToX(rect.x() + rect.width()), screenYToY(rect.y() + rect.height()));
    }
}
#endif
