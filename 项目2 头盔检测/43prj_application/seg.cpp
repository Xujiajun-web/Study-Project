#include "seg.h"

#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QPen>
#include <QFontMetrics>
#include <QPolygon>
#include <algorithm>
#include <cmath>

AnnotationCanvas::AnnotationCanvas(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(640, 480);
    setMouseTracking(true);
    setAutoFillBackground(true);
    setFocusPolicy(Qt::StrongFocus);

    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor(30, 30, 30));
    setPalette(pal);
}

void AnnotationCanvas::setImage(const QImage &image)
{
    m_image = image;
    m_selectedIndex = -1;
    m_mode = InteractionMode::None;
    m_drawing = false;
    update();
    emit selectionChanged(m_selectedIndex);
}

void AnnotationCanvas::clearImage()
{
    m_image = QImage();
    m_annotations.clear();
    m_selectedIndex = -1;
    m_drawing = false;
    m_mode = InteractionMode::None;
    update();
    emit annotationListChanged();
    emit selectionChanged(m_selectedIndex);
}

void AnnotationCanvas::setCurrentLabel(const QString &label)
{
    if (!label.trimmed().isEmpty())
        m_currentLabel = label.trimmed();
}

QString AnnotationCanvas::currentLabel() const
{
    return m_currentLabel;
}

void AnnotationCanvas::setAnnotations(const QVector<Annotation> &annotations)
{
    m_annotations = annotations;
    m_selectedIndex = -1;
    update();
    emit annotationListChanged();
    emit selectionChanged(m_selectedIndex);
}

QVector<Annotation> AnnotationCanvas::annotations() const
{
    return m_annotations;
}

void AnnotationCanvas::deleteSelectedAnnotation()
{
    if (m_selectedIndex >= 0 && m_selectedIndex < m_annotations.size())
    {
        m_annotations.removeAt(m_selectedIndex);
        m_selectedIndex = -1;
        update();
        emit annotationListChanged();
        emit selectionChanged(m_selectedIndex);
    }
}

void AnnotationCanvas::updateSelectedAnnotationLabel(const QString &label)
{
    const QString trimmed = label.trimmed();
    if (trimmed.isEmpty() || m_selectedIndex < 0 || m_selectedIndex >= m_annotations.size())
        return;

    if (m_annotations[m_selectedIndex].label == trimmed)
        return;

    m_annotations[m_selectedIndex].label = trimmed;
    m_currentLabel = trimmed;
    update();
    emit annotationListChanged();
}

void AnnotationCanvas::clearAnnotations()
{
    m_annotations.clear();
    m_selectedIndex = -1;
    update();
    emit annotationListChanged();
    emit selectionChanged(m_selectedIndex);
}

int AnnotationCanvas::selectedIndex() const
{
    return m_selectedIndex;
}

void AnnotationCanvas::setSelectedIndex(int index)
{
    if (index >= 0 && index < m_annotations.size())
        m_selectedIndex = index;
    else
        m_selectedIndex = -1;

    update();
    emit selectionChanged(m_selectedIndex);
}

void AnnotationCanvas::zoomIn()
{
    m_zoom = std::min(m_zoom * 1.25, 12.0);
    update();
}

void AnnotationCanvas::zoomOut()
{
    m_zoom = std::max(m_zoom / 1.25, 0.1);
    update();
}

void AnnotationCanvas::rotateLeft()
{
    m_rotation = (m_rotation + 270) % 360;
    update();
}

void AnnotationCanvas::rotateRight()
{
    m_rotation = (m_rotation + 90) % 360;
    update();
}

void AnnotationCanvas::resetView()
{
    m_zoom = 1.0;
    m_rotation = 0;
    m_panOffset = QPointF();
    update();
}

QRect AnnotationCanvas::imageDisplayRect() const
{
    if (m_image.isNull())
        return QRect();

    const QPolygonF corners = imageToWidgetTransform().map(
        QPolygonF(QRectF(QPointF(0, 0), QSizeF(m_image.size())))
    );
    return corners.boundingRect().toAlignedRect();
}

QTransform AnnotationCanvas::imageToWidgetTransform() const
{
    QTransform transform;
    if (m_image.isNull())
        return transform;

    const QSize imageSize = m_image.size();
    const double fitScale = std::min(static_cast<double>(width()) / imageSize.width(),
                                     static_cast<double>(height()) / imageSize.height());
    const QPointF center(width() / 2.0 + m_panOffset.x(),
                         height() / 2.0 + m_panOffset.y());

    transform.translate(center.x(), center.y());
    transform.rotate(m_rotation);
    transform.scale(fitScale * m_zoom, fitScale * m_zoom);
    transform.translate(-imageSize.width() / 2.0, -imageSize.height() / 2.0);
    return transform;
}

QPoint AnnotationCanvas::widgetToImage(const QPoint &widgetPos, bool *ok) const
{
    if (ok) *ok = false;

    if (m_image.isNull())
        return QPoint();

    const QTransform transform = imageToWidgetTransform();
    if (!transform.isInvertible())
        return QPoint();

    const QPointF imagePoint = transform.inverted().map(QPointF(widgetPos));

    if (imagePoint.x() < 0.0 || imagePoint.y() < 0.0 ||
        imagePoint.x() >= m_image.width() || imagePoint.y() >= m_image.height())
        return QPoint();

    int ix = static_cast<int>(std::round(imagePoint.x()));
    int iy = static_cast<int>(std::round(imagePoint.y()));
    ix = std::clamp(ix, 0, m_image.width() - 1);
    iy = std::clamp(iy, 0, m_image.height() - 1);

    if (ok) *ok = true;
    return QPoint(ix, iy);
}

QPoint AnnotationCanvas::imageToWidget(const QPoint &imagePos) const
{
    if (m_image.isNull())
        return QPoint();

    return imageToWidgetTransform().map(imagePos);
}

QRect AnnotationCanvas::normalizedRect(const QPoint &p1, const QPoint &p2) const
{
    int x1 = std::min(p1.x(), p2.x());
    int y1 = std::min(p1.y(), p2.y());
    int x2 = std::max(p1.x(), p2.x());
    int y2 = std::max(p1.y(), p2.y());

    return QRect(QPoint(x1, y1), QPoint(x2, y2));
}

QRect AnnotationCanvas::clampRectToImage(const QRect &rect) const
{
    if (m_image.isNull())
        return rect;

    QRect normalized = rect.normalized();
    int left = std::clamp(normalized.left(), 0, m_image.width() - 1);
    int top = std::clamp(normalized.top(), 0, m_image.height() - 1);
    int right = std::clamp(normalized.right(), 0, m_image.width() - 1);
    int bottom = std::clamp(normalized.bottom(), 0, m_image.height() - 1);

    if (right < left)
        std::swap(left, right);
    if (bottom < top)
        std::swap(top, bottom);

    return QRect(QPoint(left, top), QPoint(right, bottom)).normalized();
}

int AnnotationCanvas::findAnnotationAt(const QPoint &imagePos) const
{
    for (int i = m_annotations.size() - 1; i >= 0; --i)
    {
        if (m_annotations[i].rect.contains(imagePos))
            return i;
    }
    return -1;
}

int AnnotationCanvas::findResizeHandleAt(const QPoint &imagePos, int annotationIndex) const
{
    if (annotationIndex < 0 || annotationIndex >= m_annotations.size())
        return -1;

    const QRect rect = m_annotations[annotationIndex].rect.normalized();
    const QPoint widgetPos = imageToWidget(imagePos);
    const QPoint corners[4] = {
        rect.topLeft(),
        rect.topRight(),
        rect.bottomRight(),
        rect.bottomLeft()
    };

    for (int i = 0; i < 4; ++i)
    {
        const QPoint widgetCorner = imageToWidget(corners[i]);
        const int dx = widgetCorner.x() - widgetPos.x();
        const int dy = widgetCorner.y() - widgetPos.y();
        if (dx * dx + dy * dy <= 100)
            return i;
    }

    return -1;
}

void AnnotationCanvas::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    painter.fillRect(rect(), QColor(255, 255, 255));

    if (m_image.isNull())
    {
        painter.setPen(Qt::black);
        painter.drawText(rect(), Qt::AlignCenter, "Open an image folder to start annotation");
        return;
    }

    const QTransform transform = imageToWidgetTransform();
    painter.setTransform(transform);
    painter.drawImage(0, 0, m_image);
    painter.resetTransform();

    for (int i = 0; i < m_annotations.size(); ++i)
    {
        const Annotation &ann = m_annotations[i];

        const QRect boxRect = ann.rect.normalized();
        const QPolygon drawPolygon = transform.map(QPolygon(boxRect));
        const QRect drawRect = drawPolygon.boundingRect();

        QPen pen(i == m_selectedIndex ? QColor(255, 80, 80) : QColor(0, 255, 0));
        pen.setWidth(i == m_selectedIndex ? 3 : 2);
        painter.setPen(pen);
        painter.drawPolygon(drawPolygon);

        if (i == m_selectedIndex)
        {
            painter.setBrush(QColor(255, 255, 255));
            const QPoint handles[4] = {
                imageToWidget(boxRect.topLeft()),
                imageToWidget(boxRect.topRight()),
                imageToWidget(boxRect.bottomRight()),
                imageToWidget(boxRect.bottomLeft())
            };
            for (const QPoint &handle : handles)
                painter.drawRect(QRect(handle - QPoint(4, 4), QSize(8, 8)));
            painter.setBrush(Qt::NoBrush);
        }

        QString text = ann.label;
        QFontMetrics fm(font());
        int textWidth = fm.horizontalAdvance(text) + 10;
        int textHeight = fm.height() + 4;

        QRect textRect(drawRect.left(), std::max(0, drawRect.top() - textHeight),
                       textWidth, textHeight);

        painter.fillRect(textRect, i == m_selectedIndex ? QColor(255, 80, 80) : QColor(0, 180, 0));
        painter.setPen(Qt::white);
        painter.drawText(textRect, Qt::AlignCenter, text);
    }

    if (m_drawing)
    {
        QPoint p1 = imageToWidget(m_startImagePos);
        QPoint p2 = imageToWidget(m_currentImagePos);
        QRect previewRect = normalizedRect(p1, p2);

        QPen pen(QColor(255, 255, 0));
        pen.setStyle(Qt::DashLine);
        pen.setWidth(2);
        painter.setPen(pen);
        painter.drawRect(previewRect);
    }
}

void AnnotationCanvas::mousePressEvent(QMouseEvent *event)
{
    if (m_image.isNull())
        return;

    bool ok = false;
    QPoint imgPos = widgetToImage(event->pos(), &ok);

    if (event->button() == Qt::MiddleButton || event->button() == Qt::RightButton)
    {
        m_mode = InteractionMode::Panning;
        m_panStartWidgetPos = event->pos();
        m_panStartOffset = m_panOffset;
        setCursor(Qt::ClosedHandCursor);
        return;
    }

    if (!ok)
        return;

    if (event->button() == Qt::LeftButton)
    {
        const int handle = findResizeHandleAt(imgPos, m_selectedIndex);
        if (handle != -1)
        {
            m_mode = InteractionMode::Resizing;
            m_resizeHandle = handle;
            m_editStartRect = m_annotations[m_selectedIndex].rect.normalized();
            setCursor(Qt::SizeAllCursor);
            return;
        }

        int hitIndex = findAnnotationAt(imgPos);
        if (hitIndex != -1)
        {
            m_selectedIndex = hitIndex;
            m_mode = InteractionMode::Moving;
            m_lastImagePos = imgPos;
            m_editStartRect = m_annotations[m_selectedIndex].rect.normalized();
            setCursor(Qt::SizeAllCursor);
            update();
            emit selectionChanged(m_selectedIndex);
            return;
        }

        m_mode = InteractionMode::Drawing;
        m_drawing = true;
        m_startImagePos = imgPos;
        m_currentImagePos = imgPos;
        m_selectedIndex = -1;
        update();
        emit selectionChanged(m_selectedIndex);
    }
}

void AnnotationCanvas::mouseMoveEvent(QMouseEvent *event)
{
    if (m_image.isNull())
        return;

    bool ok = false;
    QPoint imgPos = widgetToImage(event->pos(), &ok);
    emit mouseImagePositionChanged(imgPos, ok);

    if (m_mode == InteractionMode::Panning)
    {
        m_panOffset = m_panStartOffset + (event->pos() - m_panStartWidgetPos);
        update();
        return;
    }

    if (m_mode == InteractionMode::Moving && ok &&
        m_selectedIndex >= 0 && m_selectedIndex < m_annotations.size())
    {
        const QPoint delta = imgPos - m_lastImagePos;
        QRect moved = m_annotations[m_selectedIndex].rect.translated(delta);

        if (moved.left() < 0)
            moved.translate(-moved.left(), 0);
        if (moved.top() < 0)
            moved.translate(0, -moved.top());
        if (moved.right() >= m_image.width())
            moved.translate(m_image.width() - 1 - moved.right(), 0);
        if (moved.bottom() >= m_image.height())
            moved.translate(0, m_image.height() - 1 - moved.bottom());

        m_annotations[m_selectedIndex].rect = moved;
        m_lastImagePos = imgPos;
        emit annotationListChanged();
        update();
        return;
    }

    if (m_mode == InteractionMode::Resizing && ok &&
        m_selectedIndex >= 0 && m_selectedIndex < m_annotations.size())
    {
        QRect resized = m_editStartRect;
        switch (m_resizeHandle)
        {
        case 0:
            resized.setTopLeft(imgPos);
            break;
        case 1:
            resized.setTopRight(imgPos);
            break;
        case 2:
            resized.setBottomRight(imgPos);
            break;
        case 3:
            resized.setBottomLeft(imgPos);
            break;
        default:
            break;
        }

        resized = clampRectToImage(resized);
        if (resized.width() >= 5 && resized.height() >= 5)
        {
            m_annotations[m_selectedIndex].rect = resized;
            emit annotationListChanged();
            update();
        }
        return;
    }

    if (m_drawing && ok)
    {
        m_currentImagePos = imgPos;
        update();
    }
}

void AnnotationCanvas::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_image.isNull())
        return;

    if (event->button() == Qt::MiddleButton || event->button() == Qt::RightButton)
    {
        if (m_mode == InteractionMode::Panning)
        {
            m_mode = InteractionMode::None;
            unsetCursor();
        }
        return;
    }

    if (event->button() != Qt::LeftButton)
        return;

    if (m_mode == InteractionMode::Moving || m_mode == InteractionMode::Resizing)
    {
        m_mode = InteractionMode::None;
        m_resizeHandle = -1;
        unsetCursor();
        update();
        return;
    }

    if (!m_drawing)
        return;

    bool ok = false;
    QPoint imgPos = widgetToImage(event->pos(), &ok);
    if (!ok)
    {
        m_drawing = false;
        m_mode = InteractionMode::None;
        update();
        return;
    }

    m_currentImagePos = imgPos;
    m_drawing = false;
    m_mode = InteractionMode::None;

    QRect rect = clampRectToImage(normalizedRect(m_startImagePos, m_currentImagePos));

    if (rect.width() >= 5 && rect.height() >= 5)
    {
        Annotation ann;
        ann.rect = rect;
        ann.label = m_currentLabel.isEmpty() ? "object" : m_currentLabel;
        m_annotations.push_back(ann);
        m_selectedIndex = m_annotations.size() - 1;
        emit annotationListChanged();
        emit selectionChanged(m_selectedIndex);
    }

    update();
}

void AnnotationCanvas::wheelEvent(QWheelEvent *event)
{
    if (m_image.isNull())
        return;

    if (event->angleDelta().y() > 0)
        zoomIn();
    else if (event->angleDelta().y() < 0)
        zoomOut();

    event->accept();
}

void AnnotationCanvas::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    update();
}
