#ifndef ANNOTATIONCANVAS_H
#define ANNOTATIONCANVAS_H

#include <QWidget>
#include <QImage>
#include <QRect>
#include <QString>
#include <QVector>
#include <QPoint>
#include <QTransform>

struct Annotation
{
    QRect rect;      // 图像坐标系下的矩形框
    QString label;   // 类别名
};

class AnnotationCanvas : public QWidget
{
    Q_OBJECT

public:
    explicit AnnotationCanvas(QWidget *parent = nullptr);

    void setImage(const QImage &image);
    void clearImage();

    void setCurrentLabel(const QString &label);
    QString currentLabel() const;

    void setAnnotations(const QVector<Annotation> &annotations);
    QVector<Annotation> annotations() const;

    void deleteSelectedAnnotation();
    void clearAnnotations();
    void updateSelectedAnnotationLabel(const QString &label);

    void zoomIn();
    void zoomOut();
    void rotateLeft();
    void rotateRight();
    void resetView();

    int selectedIndex() const;
    void setSelectedIndex(int index);

signals:
    void annotationListChanged();
    void selectionChanged(int index);
    void mouseImagePositionChanged(const QPoint &pos, bool valid);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    QRect imageDisplayRect() const;
    QTransform imageToWidgetTransform() const;
    QPoint widgetToImage(const QPoint &widgetPos, bool *ok = nullptr) const;
    QPoint imageToWidget(const QPoint &imagePos) const;
    QRect normalizedRect(const QPoint &p1, const QPoint &p2) const;
    QRect clampRectToImage(const QRect &rect) const;
    int findAnnotationAt(const QPoint &imagePos) const;
    int findResizeHandleAt(const QPoint &imagePos, int annotationIndex) const;

    enum class InteractionMode
    {
        None,
        Drawing,
        Moving,
        Resizing,
        Panning
    };

private:
    QImage m_image;
    QVector<Annotation> m_annotations;
    QString m_currentLabel = "object";

    InteractionMode m_mode = InteractionMode::None;
    bool m_drawing = false;
    QPoint m_startImagePos;
    QPoint m_currentImagePos;
    QPoint m_lastImagePos;
    QPoint m_panStartWidgetPos;
    QPointF m_panStartOffset;
    QRect m_editStartRect;
    int m_resizeHandle = -1;

    double m_zoom = 1.0;
    int m_rotation = 0;
    QPointF m_panOffset;

    int m_selectedIndex = -1;
};

#endif // ANNOTATIONCANVAS_H
