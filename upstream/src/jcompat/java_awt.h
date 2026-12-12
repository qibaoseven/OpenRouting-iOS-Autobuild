/*
 * Copyright (C) 2014 Alfons Wirtz — C++/Qt port of FreeRouting (GPLv3)
 */
#ifndef FR_JAVA_AWT_H
#define FR_JAVA_AWT_H

#include "java_lang.h"
#include <QtGui/QColor>
#include <QtGui/QPainter>
#include <QtGui/QPainterPath>
#include <QtGui/QTransform>
#include <QtGui/QCursor>
#include <QtGui/QImage>
#include <QtGui/QFont>
#include <QtGui/QPen>
#include <QtGui/QMouseEvent>
#include <QtGui/QKeyEvent>
#include <QtGui/QPaintEvent>
#include <QtGui/QPaintDevice>
#include <QtCore/QPoint>
#include <QtCore/QLineF>
#include <QtCore/QRect>
#include <QtCore/QRectF>
#include <QtCore/QSize>
#include <QtCore/QMargins>
#include <QtCore/QUrl>
#include <QtGui/QPolygon>
#include <QtGui/QPolygonF>
#include <QtWidgets/QWidget>
#include <QtWidgets/QSizePolicy>
#include <QtGui/QGuiApplication>
#include <QtGui/QPalette>
#include <QtWidgets/QLayout>
#include <QtWidgets/QBoxLayout>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtCore/QThread>
#include <QtCore/QCoreApplication>
#include <QtCore/QMetaObject>
#include <functional>

namespace java {
namespace awt {

inline bool fr_gui_thread()
{
    QCoreApplication* app = QCoreApplication::instance();
    return !app || QThread::currentThread() == app->thread();
}

template<typename F>
void fr_gui_async(QObject* ctx, F&& f)
{
    if (!ctx || fr_gui_thread()) {
        f();
        return;
    }
    QMetaObject::invokeMethod(ctx, std::forward<F>(f), Qt::QueuedConnection);
}

template<typename F>
void fr_gui_sync(QObject* ctx, F&& f)
{
    if (!ctx || fr_gui_thread()) {
        f();
        return;
    }
    QMetaObject::invokeMethod(ctx, std::forward<F>(f), Qt::BlockingQueuedConnection);
}

}
}

namespace java {
namespace net {
struct URI;
}
}

namespace java {
namespace awt {

struct PointBox : java::lang::Object {
    int x = 0;
    int y = 0;
    PointBox() = default;
    PointBox(int x_, int y_) : x(x_), y(y_) {}
};

struct RectBox : java::lang::Object {
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    RectBox() = default;
    RectBox(int x_, int y_, int w_, int h_) : x(x_), y(y_), w(w_), h(h_) {}
};

struct Point {
    int x = 0;
    int y = 0;
    Point() = default;
    Point(int x_, int y_) : x(x_), y(y_) {}
    Point(const QPoint& p) : x(p.x()), y(p.y()) {}
    Point(const QPointF& p) : x(int(p.x())), y(int(p.y())) {}
    Point(const QPointF* p) : x(p ? int(p->x()) : 0), y(p ? int(p->y()) : 0) {}
    Point(java::lang::Object* o)
    {
        if (auto* b = dynamic_cast<PointBox*>(o)) {
            x = b->x;
            y = b->y;
        }
    }
    Point(std::nullptr_t) {}
    int getX() const { return x; }
    int getY() const { return y; }
    operator QPoint() const { return QPoint(x, y); }
    bool isNull() const { return x == 0 && y == 0; }
};
using Insets = QMargins;

struct Rectangle : QRect {
    using QRect::QRect;
    Rectangle() = default;
    Rectangle(int x, int y, int w, int h) : QRect(x, y, w, h) {}
    Rectangle(const QRect& r) : QRect(r) {}
    Rectangle(std::nullptr_t) : QRect() {}
    Rectangle(java::lang::Object* o) : QRect()
    {
        if (auto* b = dynamic_cast<RectBox*>(o))
            setRect(b->x, b->y, b->w, b->h);
    }
    double getX() const { return x(); }
    double getY() const { return y(); }
    double getWidth() const { return width(); }
    double getHeight() const { return height(); }
    double getCenterX() const { return x() + width() / 2.0; }
    double getCenterY() const { return y() + height() / 2.0; }
    Rectangle getBounds() const { return *this; }
    Point getLocation() const { return Point(x(), y()); }
};

struct Dimension : QSize {
    using QSize::QSize;
    Dimension() = default;
    Dimension(int w, int h) : QSize(w, h) {}
    Dimension(const QSize& s) : QSize(s) {}
    double getWidth() const { return width(); }
    double getHeight() const { return height(); }
    int getX() const { return 0; }
    int getY() const { return 0; }
};

struct ColorBox : java::lang::Object {
    QColor color;
    explicit ColorBox(const QColor& c) : color(c) {}
    java::lang::String toString() override { return color.name(); }
};

struct Color : QColor {
    using QColor::QColor;
    Color() = default;
    Color(const QColor& c) : QColor(c) {}
    Color(std::nullptr_t) : QColor() {}
    explicit Color(java::lang::Object* o) : QColor()
    {
        if (auto* b = dynamic_cast<ColorBox*>(o))
            static_cast<QColor&>(*this) = b->color;
    }
    explicit Color(const java::lang::ObjRef& r) : Color(r.p) {}
    int getRed() const { return QColor::red(); }
    int getGreen() const { return QColor::green(); }
    int getBlue() const { return QColor::blue(); }
    template<typename T>
    explicit Color(const ::java::Array<T>&) : QColor() {}
    static Color white;
    static Color WHITE;
    static Color black;
    static Color BLACK;
    static Color red;
    static Color RED;
    static Color green;
    static Color GREEN;
    static Color blue;
    static Color BLUE;
    static Color yellow;
    static Color YELLOW;
    static Color cyan;
    static Color CYAN;
    static Color magenta;
    static Color MAGENTA;
    static Color gray;
    static Color GRAY;
    static Color lightGray;
    static Color LIGHT_GRAY;
    static Color darkGray;
    static Color DARK_GRAY;
    static Color orange;
    static Color ORANGE;
    static Color pink;
    static Color PINK;
};
inline Color Color::white = QColor(Qt::white);
inline Color Color::WHITE = QColor(Qt::white);
inline Color Color::black = QColor(Qt::black);
inline Color Color::BLACK = QColor(Qt::black);
inline Color Color::red = QColor(Qt::red);
inline Color Color::RED = QColor(Qt::red);
inline Color Color::green = QColor(Qt::green);
inline Color Color::GREEN = QColor(Qt::green);
inline Color Color::blue = QColor(Qt::blue);
inline Color Color::BLUE = QColor(Qt::blue);
inline Color Color::yellow = QColor(Qt::yellow);
inline Color Color::YELLOW = QColor(Qt::yellow);
inline Color Color::cyan = QColor(Qt::cyan);
inline Color Color::CYAN = QColor(Qt::cyan);
inline Color Color::magenta = QColor(Qt::magenta);
inline Color Color::MAGENTA = QColor(Qt::magenta);
inline Color Color::gray = QColor(Qt::gray);
inline Color Color::GRAY = QColor(Qt::gray);
inline Color Color::lightGray = QColor(Qt::lightGray);
inline Color Color::LIGHT_GRAY = QColor(Qt::lightGray);
inline Color Color::darkGray = QColor(Qt::darkGray);
inline Color Color::DARK_GRAY = QColor(Qt::darkGray);
inline Color Color::orange = QColor(255, 200, 0);
inline Color Color::ORANGE = QColor(255, 200, 0);
inline Color Color::pink = QColor(255, 175, 175);
inline Color Color::PINK = QColor(255, 175, 175);

inline java::lang::Object* box_color(const Color& c) { return new ColorBox(c); }
inline bool color_from_object(java::lang::Object* o, QColor* out)
{
    if (auto* b = dynamic_cast<ColorBox*>(o)) {
        if (out)
            *out = b->color;
        return true;
    }
    return false;
}

namespace geom {
struct Point2D : QPointF {
    using QPointF::QPointF;
    Point2D() = default;
    Point2D(double x, double y) : QPointF(x, y) {}
    Point2D(const QPointF& p) : QPointF(p) {}
    Point2D(const QPoint& p) : QPointF(p) {}
    Point2D(const Point& p) : QPointF(p.x, p.y) {}
    double getX() const { return x(); }
    double getY() const { return y(); }
    struct Double;
};
struct Point2D::Double : Point2D {
    Double() = default;
    Double(double x, double y) : Point2D(x, y) {}
    Double(const QPointF& p) : Point2D(p) {}
};
struct Line2D : QLineF {
    using QLineF::QLineF;
    Line2D() = default;
    Line2D(const QPointF& a, const QPointF& b) : QLineF(a, b) {}
    Line2D(Point2D* a, Point2D* b) : QLineF(a ? *a : QPointF(), b ? *b : QPointF()) {}
    struct Double;
};
struct Line2D::Double : Line2D {
    Double() = default;
    Double(const QPointF& a, const QPointF& b) : Line2D(a, b) {}
    Double(Point2D* a, Point2D* b) : Line2D(a, b) {}
    Double(double x1, double y1, double x2, double y2) : Line2D(QPointF(x1, y1), QPointF(x2, y2)) {}
};
struct Rectangle2D {
    double x = 0, y = 0, w = 0, h = 0;
    Rectangle2D() = default;
    Rectangle2D(double X, double Y, double W, double H) : x(X), y(Y), w(W), h(H) {}
    explicit Rectangle2D(const QRect& r) : x(r.x()), y(r.y()), w(r.width()), h(r.height()) {}
    double getX() const { return x; }
    double getY() const { return y; }
    double getWidth() const { return w; }
    double getHeight() const { return h; }
    Rectangle2D getBounds() const { return *this; }
    struct Double;
};
struct Rectangle2D::Double : Rectangle2D {
    using Rectangle2D::Rectangle2D;
};
struct Ellipse2D {
    double x = 0, y = 0, w = 0, h = 0;
    Ellipse2D() = default;
    Ellipse2D(double X, double Y, double W, double H) : x(X), y(Y), w(W), h(H) {}
    struct Double;
};
struct Ellipse2D::Double : Ellipse2D {
    using Ellipse2D::Ellipse2D;
};
struct GeneralPath : QPainterPath {
    using QPainterPath::QPainterPath;
    using QPainterPath::operator=;
    static constexpr int WIND_EVEN_ODD = 0;
    static constexpr int WIND_NON_ZERO = 1;
    GeneralPath() = default;
    explicit GeneralPath(int winding) { setWindingRule(winding); }
    void moveTo(double x, double y) { QPainterPath::moveTo(x, y); }
    void lineTo(double x, double y) { QPainterPath::lineTo(x, y); }
    void closePath() { QPainterPath::closeSubpath(); }
    void append(const QLineF& l, bool)
    {
        QPainterPath::moveTo(l.p1());
        QPainterPath::lineTo(l.p2());
    }
    void append(QLineF* l, bool connected) { if (l) append(*l, connected); }
    void append(const Ellipse2D& e, bool)
    {
        QPainterPath::addEllipse(QRectF(e.x, e.y, e.w, e.h));
    }
    void append(Ellipse2D* e, bool c) { if (e) append(*e, c); }
    void append(const QPainterPath& pth, bool) { QPainterPath::addPath(pth); }
    void append(GeneralPath* pth, bool c) { if (pth) append(*pth, c); }
    void append(const QPolygon& poly, bool) { QPainterPath::addPolygon(QPolygonF(poly)); }
    void append(QPolygon* poly, bool c) { if (poly) append(*poly, c); }
    void setWindingRule(int r)
    {
        setFillRule(r == WIND_EVEN_ODD ? Qt::OddEvenFill : Qt::WindingFill);
    }
};
using Path2D = GeneralPath;
struct AffineTransform : QTransform {
    using QTransform::QTransform;
    using QTransform::operator=;
    QPainterPath createTransformedShape(const QPainterPath& pth) const
    {
        return this->map(pth);
    }
    GeneralPath* createTransformedShape(GeneralPath* pth) const
    {
        if (!pth)
            return nullptr;
        auto* r = new GeneralPath();
        static_cast<QPainterPath&>(*r) = this->map(*pth);
        return r;
    }
    GeneralPath* createTransformedShape(Ellipse2D* e) const
    {
        if (!e)
            return nullptr;
        QPainterPath pth;
        pth.addEllipse(QRectF(e->x, e->y, e->w, e->h));
        auto* r = new GeneralPath();
        static_cast<QPainterPath&>(*r) = this->map(pth);
        return r;
    }
    void rotate(double ang)
    {
        QTransform::rotateRadians(ang);
    }
    void rotate(double ang, double px, double py)
    {
        *this = QTransform::fromTranslate(px, py) * QTransform().rotateRadians(ang) * QTransform::fromTranslate(-px, -py) * *this;
    }
};
}

class BasicStroke {
public:
    static constexpr int CAP_BUTT = 0;
    static constexpr int CAP_ROUND = 1;
    static constexpr int CAP_SQUARE = 2;
    static constexpr int JOIN_MITER = 0;
    static constexpr int JOIN_ROUND = 1;
    static constexpr int JOIN_BEVEL = 2;
    float width = 1;
    int cap = CAP_ROUND;
    int join = JOIN_ROUND;
    explicit BasicStroke(float w) : width(w) {}
    BasicStroke(float w, int c, int j) : width(w), cap(c), join(j) {}
};

struct AlphaComposite {
    static const int SRC_OVER = 3;
    static const int DST_OVER = 4;
    float alpha = 1;
    int rule = SRC_OVER;
    static AlphaComposite getInstance(int r, float a)
    {
        AlphaComposite c;
        c.alpha = a;
        c.rule = r;
        return c;
    }
};

struct RenderingHints {
    static const int KEY_ANTIALIASING = 1;
    static const int VALUE_ANTIALIAS_ON = 1;
    static const int VALUE_ANTIALIAS_OFF = 0;
};

class Graphics {
public:
    QPainter* p = nullptr;
    QColor color{0, 0, 0};
    float stroke = 1;
    float alpha = 1;
    Qt::PenCapStyle cap_style = Qt::RoundCap;
    Qt::PenJoinStyle join_style = Qt::RoundJoin;
    QRect clip;
    virtual ~Graphics() = default;
    virtual void apply_pen()
    {
        if (!p)
            return;
        QColor cc = color;
        cc.setAlphaF(qBound(0.0, static_cast<double>(alpha), 1.0));
        QPen pen(cc);
        pen.setWidthF(qMax(0.0, static_cast<double>(stroke)));
        pen.setCapStyle(cap_style);
        pen.setJoinStyle(join_style);
        p->setPen(pen);
        p->setBrush(cc);
    }
    virtual void setColor(const QColor& c)
    {
        color = c;
        apply_pen();
    }
    virtual QColor getColor() const { return color; }
    virtual void fillRect(int x, int y, int w, int h) { if (p) p->fillRect(x, y, w, h, color); }
    virtual void drawLine(int x1, int y1, int x2, int y2) { if (p) p->drawLine(x1, y1, x2, y2); }
    virtual void setClip(int x, int y, int w, int h) { clip = QRect(x, y, w, h); if (p) p->setClipRect(clip); }
    virtual Rectangle getClipBounds()
    {
        if (!p)
            return clip.isValid() ? clip : Rectangle(0, 0, 1, 1);
        QRect vp = p->viewport();
        if ((vp.width() < 1 || vp.height() < 1) && p->device())
            vp = QRect(0, 0, qMax(1, p->device()->width()), qMax(1, p->device()->height()));
        if (p->hasClipping()) {
            const QRect c = p->clipBoundingRect().toRect();
            if (c.width() > 0 && c.height() > 0 && c.width() < 10000000 && c.height() < 10000000) {
                if (vp.width() > 0 && vp.height() > 0)
                    return Rectangle(c.intersected(vp));
                return Rectangle(c);
            }
        }
        if (vp.width() < 1 || vp.height() < 1)
            return Rectangle(0, 0, 1, 1);
        return Rectangle(vp);
    }
    virtual geom::Rectangle2D getClip() { return geom::Rectangle2D(getClipBounds()); }
    virtual void dispose() {}
};

class Graphics2D : public Graphics {
public:
    QTransform tx;
    void setStroke(const BasicStroke& s)
    {
        stroke = s.width;
        cap_style = s.cap == BasicStroke::CAP_BUTT
            ? Qt::FlatCap
            : (s.cap == BasicStroke::CAP_SQUARE ? Qt::SquareCap : Qt::RoundCap);
        join_style = s.join == BasicStroke::JOIN_MITER
            ? Qt::MiterJoin
            : (s.join == BasicStroke::JOIN_BEVEL ? Qt::BevelJoin : Qt::RoundJoin);
        apply_pen();
    }
    void setComposite(const AlphaComposite& c)
    {
        alpha = c.alpha;
        if (p) {
            p->setCompositionMode(c.rule == AlphaComposite::DST_OVER
                ? QPainter::CompositionMode_DestinationOver
                : QPainter::CompositionMode_SourceOver);
            p->setOpacity(qBound(0.0, static_cast<double>(c.alpha), 1.0));
        }
        apply_pen();
    }
    void setRenderingHint(int, int v)
    {
        if (p)
            p->setRenderHint(QPainter::Antialiasing, v != 0);
    }
    void setTransform(const QTransform& t) { tx = t; if (p) p->setTransform(t); }
    QTransform getTransform() const { return p ? p->transform() : tx; }
    void translate(double dx, double dy) { if (p) p->translate(dx, dy); }
    void translate(int dx, int dy) { translate(static_cast<double>(dx), static_cast<double>(dy)); }
    void draw(const geom::Rectangle2D& r)
    {
        if (!p)
            return;
        p->setBrush(Qt::NoBrush);
        p->drawRect(QRectF(r.x, r.y, r.w, r.h));
    }
    void fill(const geom::Rectangle2D& r)
    {
        if (p)
            p->fillRect(QRectF(r.x, r.y, r.w, r.h), color);
    }
    void draw(const geom::Ellipse2D& e)
    {
        if (!p)
            return;
        p->setBrush(Qt::NoBrush);
        p->drawEllipse(QRectF(e.x, e.y, e.w, e.h));
    }
    void fill(const geom::Ellipse2D& e)
    {
        if (!p)
            return;
        p->setPen(Qt::NoPen);
        p->setBrush(color);
        p->drawEllipse(QRectF(e.x, e.y, e.w, e.h));
    }
    void draw(const QPainterPath& path)
    {
        if (!p)
            return;
        p->setBrush(Qt::NoBrush);
        p->drawPath(path);
    }
    void fill(const QPainterPath& path)
    {
        if (!p)
            return;
        p->setPen(Qt::NoPen);
        p->setBrush(color);
        p->drawPath(path);
    }
    void draw(const QLineF& l) { if (p) p->drawLine(l); }
    void draw(QLineF* l) { if (l) draw(*l); }
    void draw(geom::Rectangle2D* r) { if (r) draw(*r); }
    void fill(geom::Rectangle2D* r) { if (r) fill(*r); }
    void draw(geom::Ellipse2D* e) { if (e) draw(*e); }
    void fill(geom::Ellipse2D* e) { if (e) fill(*e); }
    void draw(geom::GeneralPath* path) { if (path) draw(*path); }
    void fill(geom::GeneralPath* path) { if (path) fill(*path); }
    void fill(const QPolygon& poly)
    {
        if (!p)
            return;
        p->setPen(Qt::NoPen);
        p->setBrush(color);
        p->drawPolygon(poly);
    }
    void fill(QPolygon* poly) { if (poly) fill(*poly); }
};

class Polygon : public QPolygon {
public:
    using QPolygon::QPolygon;
    Polygon() = default;
    void addPoint(int x, int y) { append(QPoint(x, y)); }
};

class Font {
public:
    QFont f;
};

class Cursor : public QCursor {
public:
    using QCursor::QCursor;
    static const int DEFAULT_CURSOR = 0;
    static const int CROSSHAIR_CURSOR = 1;
    static const int TEXT_CURSOR = 2;
    static const int WAIT_CURSOR = 3;
    static const int HAND_CURSOR = 12;
    static Cursor* getPredefinedCursor(int type)
    {
        static Cursor arrow(Qt::ArrowCursor);
        static Cursor cross(Qt::CrossCursor);
        static Cursor hand(Qt::PointingHandCursor);
        static Cursor wait(Qt::WaitCursor);
        static Cursor ibeam(Qt::IBeamCursor);
        switch (type) {
        case CROSSHAIR_CURSOR:
            return &cross;
        case HAND_CURSOR:
            return &hand;
        case WAIT_CURSOR:
            return &wait;
        case TEXT_CURSOR:
            return &ibeam;
        default:
            return &arrow;
        }
    }
};

class Container;

class Component : public QWidget {
public:
    using QWidget::QWidget;
    void setSize(const QSize& s) { QWidget::resize(s); }
    QSize getSize() const { return size(); }
    QSize preferred_size_{};
    bool has_preferred_size_ = false;
    void setPreferredSize(const QSize& s)
    {
        preferred_size_ = s;
        has_preferred_size_ = true;
        updateGeometry();
    }
    QSize sizeHint() const override
    {
        if (has_preferred_size_ && preferred_size_.isValid())
            return preferred_size_;
        return QWidget::sizeHint();
    }
    void setMinimumSize(const QSize& s) { QWidget::setMinimumSize(s); }
    void setMaximumSize(const QSize& s) { QWidget::setMaximumSize(s); }
    void setBackground(const QColor& c)
    {
        QPalette pal = palette();
        pal.setColor(QPalette::Window, c);
        pal.setColor(QPalette::Base, c);
        setPalette(pal);
        setAutoFillBackground(true);
    }
    QColor getBackground() const { return palette().color(QPalette::Window); }
    void setVisible(bool v) { QWidget::setVisible(v); }
    bool isVisible() const { return QWidget::isVisible(); }
    void setEnabled(bool v) { QWidget::setEnabled(v); }
    void requestFocus() { requestFocusInWindow(); }
    void requestFocusInWindow()
    {
        setFocus(Qt::MouseFocusReason);
    }
    void revalidate() { updateGeometry(); }
    void setAutoscrolls(bool) {}
    void scrollRectToVisible(const QRect&) {}
    void setFocusable(bool v) { setFocusPolicy(v ? Qt::StrongFocus : Qt::NoFocus); }
    void setCursor(const QCursor& c) { QWidget::setCursor(c); }
    void setCursor(Cursor* c)
    {
        if (c)
            QWidget::setCursor(*c);
        else
            unsetCursor();
    }
    Point getLocation() const { return Point(pos()); }
    void setLocation(int x, int y) { move(x, y); }
    void setLocation(const QPoint& p) { move(p); }
    QRect getBounds() const { return geometry(); }
    void setBounds(const QRect& r) { setGeometry(r); }
    void setBounds(int x, int y, int w, int h) { setGeometry(x, y, w, h); }
    Dimension getPreferredSize() const
    {
        if (has_preferred_size_)
            return Dimension(preferred_size_);
        return Dimension(sizeHint().isValid() ? sizeHint() : size());
    }
    Dimension getMinimumSize() const { return Dimension(minimumSize()); }
    Dimension getMaximumSize() const { return Dimension(maximumSize()); }
    void paintImmediately(int x, int y, int w, int h)
    {
        fr_gui_sync(this, [this, x, y, w, h]() {
            QRect r(x, y, w, h);
            if (w < 1 || h < 1 || w > 10000000 || h > 10000000)
                r = rect();
            else
                r = r.intersected(rect());
            if (r.width() < 1 || r.height() < 1)
                r = rect();
            QWidget::repaint(r);
        });
    }
    void paintImmediately(Rectangle* r)
    {
        if (r)
            paintImmediately(r->x(), r->y(), r->width(), r->height());
        else
            paintImmediately(0, 0, width(), height());
    }
    void paintImmediately(const Rectangle& r) { paintImmediately(r.x(), r.y(), r.width(), r.height()); }
    void repaint() { fr_gui_async(this, [this]() { QWidget::update(); }); }
    void repaint(Rectangle* r)
    {
        if (!r) {
            repaint();
            return;
        }
        const int x = r->x(), y = r->y(), w = r->width(), h = r->height();
        fr_gui_async(this, [this, x, y, w, h]() { QWidget::update(x, y, w, h); });
    }
    void repaint(const Rectangle& r)
    {
        const int x = r.x(), y = r.y(), w = r.width(), h = r.height();
        fr_gui_async(this, [this, x, y, w, h]() { QWidget::update(x, y, w, h); });
    }
    Container* getParent() const;
    int getX() const { return x(); }
    int getY() const { return y(); }
    void setAlignmentX(float) {}
    void setLayout(QLayout* l)
    {
        if (!l || layout() == l)
            return;
        QLayout* old = layout();
        if (old)
            delete old;
        QWidget::setLayout(l);
    }
    void add(QWidget* w)
    {
        if (!w)
            return;
        if (QLayout* l = layout())
            l->addWidget(w);
        else if (w->parent() != this)
            w->setParent(this);
    }
    void remove(QWidget* w) { if (w) w->setParent(nullptr); }
    virtual void paintComponent(Graphics* ) {}
    void paintEvent(QPaintEvent* e) override
    {
        QPainter qp(this);
        const QRect r = e ? e->rect() : rect();
        qp.setClipRect(r);
        qp.fillRect(r, palette().color(QPalette::Window));
        Graphics2D g;
        g.p = &qp;
        paintComponent(&g);
    }
    static constexpr float LEFT_ALIGNMENT = 0.f;
    static constexpr float CENTER_ALIGNMENT = 0.5f;
    static constexpr float RIGHT_ALIGNMENT = 1.f;
};

class BorderLayout : public QGridLayout {
public:
    static constexpr const char* NORTH = "North";
    static constexpr const char* SOUTH = "South";
    static constexpr const char* EAST = "East";
    static constexpr const char* WEST = "West";
    static constexpr const char* CENTER = "Center";
    QWidget* north_ = nullptr;
    QWidget* south_ = nullptr;
    QWidget* east_ = nullptr;
    QWidget* west_ = nullptr;
    QWidget* center_ = nullptr;
    BorderLayout(QWidget* parent = nullptr) : QGridLayout(parent)
    {
        setContentsMargins(0, 0, 0, 0);
        setHorizontalSpacing(0);
        setVerticalSpacing(0);
        setColumnStretch(1, 1);
        setRowStretch(1, 1);
    }
    void addConstrained(QWidget* w, const char* constraint)
    {
        if (!w)
            return;
        if (qobject_cast<QHeaderView*>(w))
            return;
        QString c = constraint ? QString::fromLatin1(constraint) : QStringLiteral("Center");
        auto place = [this, w](QWidget*& slot, int row, int col, int rs, int cs, QSizePolicy::Policy hp, QSizePolicy::Policy vp) {
            if (slot && slot != w) {
                removeWidget(slot);
                slot = nullptr;
            }
            if (indexOf(w) >= 0)
                removeWidget(w);
            slot = w;
            addWidget(w, row, col, rs, cs);
            w->setSizePolicy(hp, vp);
        };
        if (c.compare(QLatin1String("North"), Qt::CaseInsensitive) == 0)
            place(north_, 0, 0, 1, 3, QSizePolicy::Preferred, QSizePolicy::Minimum);
        else if (c.compare(QLatin1String("South"), Qt::CaseInsensitive) == 0)
            place(south_, 2, 0, 1, 3, QSizePolicy::Preferred, QSizePolicy::Minimum);
        else if (c.compare(QLatin1String("West"), Qt::CaseInsensitive) == 0)
            place(west_, 1, 0, 1, 1, QSizePolicy::Fixed, QSizePolicy::Preferred);
        else if (c.compare(QLatin1String("East"), Qt::CaseInsensitive) == 0)
            place(east_, 1, 2, 1, 1, QSizePolicy::Fixed, QSizePolicy::Preferred);
        else
            place(center_, 1, 1, 1, 1, QSizePolicy::Expanding, QSizePolicy::Expanding);
    }
};

struct FlowLayout : QHBoxLayout {
    FlowLayout(QWidget* parent = nullptr) : QHBoxLayout(parent)
    {
        setContentsMargins(0, 0, 0, 0);
        setSpacing(6);
    }
};

class Container : public Component {
public:
    using Component::Component;
    void add(QWidget* w);
    void add(QWidget* w, const char* constraint);
    void add(QWidget* w, int) { add(w); }
    void remove(QWidget* w)
    {
        if (!w)
            return;
        if (QLayout* l = layout())
            l->removeWidget(w);
        w->setParent(nullptr);
    }
    void removeAll()
    {
        const auto kids = findChildren<QWidget*>(QString(), Qt::FindDirectChildrenOnly);
        for (QWidget* k : kids)
            remove(k);
    }
};

inline void Container::add(QWidget* w)
{
    if (!w)
        return;
    if (auto* bl = dynamic_cast<BorderLayout*>(layout())) {
        bl->addConstrained(w, BorderLayout::CENTER);
        return;
    }
    Component::add(w);
}

inline Container* Component::getParent() const
{
    return dynamic_cast<Container*>(parentWidget());
}

class AWTException : public java::lang::Exception {};

class Robot {
public:
    void mouseMove(int x, int y) { QCursor::setPos(x, y); }
};

namespace event {
class ActionEvent {
public:
    void* source = nullptr;
};
class MouseEvent {
public:
    static const int MOUSE_PRESSED = 501;
    static const int MOUSE_RELEASED = 502;
    static const int MOUSE_CLICKED = 500;
    static const int MOUSE_MOVED = 503;
    static const int MOUSE_DRAGGED = 506;
    QPoint pt;
    int btn = 0;
    int id = MOUSE_CLICKED;
    bool popup = false;
    void* source = nullptr;
    int getX() const { return pt.x(); }
    int getY() const { return pt.y(); }
    geom::Point2D* getPoint() const { return new geom::Point2D(pt.x(), pt.y()); }
    int getButton() const { return btn; }
    int getID() const { return id; }
    int modifiers = 0;
    int getModifiers() const { return modifiers; }
    bool isShiftDown() const { return (modifiers & SHIFT_MASK) != 0; }
    bool isPopupTrigger() const { return popup; }
    void* getSource() const { return source; }
    int click_count = 1;
    int getClickCount() const { return click_count; }
    static const int BUTTON1 = 1;
    static const int BUTTON2 = 2;
    static const int BUTTON3 = 3;
    static const int SHIFT_MASK = 1;
    static const int CTRL_MASK = 2;
    static const int META_MASK = 4;
    static const int ALT_MASK = 8;
    static const int BUTTON1_MASK = 16;
};
class MouseWheelEvent : public MouseEvent {
public:
    int rot = 0;
    int getWheelRotation() const { return rot; }
};
class KeyEvent {
public:
    int key = 0;
    QChar ch;
    int getKeyCode() const { return key; }
    QChar getKeyChar() const { return ch; }
    static const int VK_DELETE = 127;
    static const int VK_ESCAPE = 27;
    static const int VK_ENTER = 10;
};
class WindowEvent {};
class FocusEvent {};
class ComponentEvent {};

using ActionListener = std::function<void(ActionEvent)>;
struct MouseAdapter {
    virtual ~MouseAdapter() = default;
    virtual void mouseClicked(MouseEvent*) {}
    virtual void mousePressed(MouseEvent*) {}
    virtual void mouseReleased(MouseEvent*) {}
};
struct MouseMotionAdapter {
    virtual ~MouseMotionAdapter() = default;
    virtual void mouseDragged(MouseEvent*) {}
    virtual void mouseMoved(MouseEvent*) {}
};
struct KeyAdapter {
    virtual ~KeyAdapter() = default;
    virtual void keyTyped(KeyEvent*) {}
    virtual void keyPressed(KeyEvent*) {}
};
struct WindowAdapter {
    virtual ~WindowAdapter() = default;
    virtual void windowClosed(WindowEvent*) {}
    virtual void windowClosing(WindowEvent*) {}
};
struct FocusListener {
    virtual ~FocusListener() = default;
    virtual void focusGained(FocusEvent*) {}
    virtual void focusLost(FocusEvent*) {}
};
}

class Desktop {
public:
    static bool isDesktopSupported() { return true; }
    static Desktop* getDesktop() { static Desktop d; return &d; }
    struct Action { static const int BROWSE = 1; };
    bool isSupported(int) const { return true; }
    void browse(const QUrl& u);
    void browse(const java::net::URI& u);
};

} // namespace awt

inline lang::Object*& fr_assign(lang::Object*& lhs, const awt::Color& rhs)
{
    lhs = awt::box_color(rhs);
    return lhs;
}

// Color is a value type; Java Color is a reference. Failed parse → invalid QColor.
inline bool fr_eq(const awt::Color& a, std::nullptr_t) { return !a.isValid(); }
inline bool fr_eq(std::nullptr_t, const awt::Color& b) { return !b.isValid(); }

} // namespace java

#endif
