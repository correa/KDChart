/****************************************************************************
**
** This file is part of the KD Chart library.
**
** SPDX-FileCopyrightText: 2001 Klarälvdalens Datakonsult AB, a KDAB Group company <info@kdab.com>
**
** SPDX-License-Identifier: MIT
**
****************************************************************************/

#include "KDChartTernaryPointDiagram.h"
#include "KDChartTernaryPointDiagram_p.h"

#include <limits>

#include <QPainter>

#include <KDChartPaintContext.h>

#include "TernaryConstants.h"
#include "TernaryPoint.h"

using namespace KDChart;

#define d d_func()

TernaryPointDiagram::Private::Private()
    : AbstractTernaryDiagram::Private()
{
}

TernaryPointDiagram::TernaryPointDiagram(QWidget *parent,
                                         TernaryCoordinatePlane *plane)
    : AbstractTernaryDiagram(new Private(), parent, plane)
{
    init();
    setDatasetDimensionInternal(3); // the third column is implicit
}

TernaryPointDiagram::~TernaryPointDiagram()
{
}

void TernaryPointDiagram::init()
{
    d->reverseMapper.setDiagram(this);
}

void TernaryPointDiagram::resize(const QSizeF &area)
{
    Q_UNUSED(area);
}

void TernaryPointDiagram::paint(PaintContext *paintContext)
{
    d->reverseMapper.clear();

    d->paint(paintContext);

    // sanity checks:
    if (model() == nullptr)
        return;

    QPainter *p = paintContext->painter();
    PainterSaver s(p);

    auto *plane =
        static_cast<TernaryCoordinatePlane *>(paintContext->coordinatePlane());
    Q_ASSERT(plane);

    qreal x, y, z;

    // for some reason(?) TernaryPointDiagram is using per-diagram DVAs only:
    const DataValueAttributes attrs(dataValueAttributes());

    d->forgetAlreadyPaintedDataValues();

    int columnCount = model()->columnCount(rootIndex());
    const int rowCount = model()->rowCount(rootIndex());
    AnimationFrame animationFrame(d->m_animationCache, paintContext, rowCount, columnCount);
    const qreal animationProgress = animationFrame.progress();
    QVector<qreal> &frameValues = animationFrame.frameValues();

    for (int column = 0; column + 2 < columnCount; column += datasetDimension()) {
        for (int row = 0; row < rowCount; row++) {
            const int xIdx = d->m_animationCache.cacheIndex(row, column, columnCount);
            const int yIdx = d->m_animationCache.cacheIndex(row, column + 1, columnCount);
            const int zIdx = d->m_animationCache.cacheIndex(row, column + 2, columnCount);
            QModelIndex base = model()->index(row, column, rootIndex()); // checked
            // see if there is data otherwise skip
            if (!model()->data(base).isNull()) {
                p->setPen(PrintingParameters::scalePen(pen(base)));
                p->setBrush(brush(base));

                // retrieve data
                x = qMax(model()->data(model()->index(row, column + 0, rootIndex())).toReal(), // checked
                         ( qreal )0.0);
                y = qMax(model()->data(model()->index(row, column + 1, rootIndex())).toReal(), // checked
                         ( qreal )0.0);
                z = qMax(model()->data(model()->index(row, column + 2, rootIndex())).toReal(), // checked
                         ( qreal )0.0);

                x = d->m_animationCache.animatedValueForCell(row, column, columnCount, x, animationProgress);
                y = d->m_animationCache.animatedValueForCell(row, column + 1, columnCount, y, animationProgress);
                z = d->m_animationCache.animatedValueForCell(row, column + 2, columnCount, z, animationProgress);
                frameValues[xIdx] = x;
                frameValues[yIdx] = y;
                frameValues[zIdx] = z;

                // fix messed up data values (paint as much as possible)
                qreal total = x + y + z;
                if (fabs(total) > 3 * std::numeric_limits<qreal>::epsilon()) {
                    TernaryPoint tPunkt(x / total, y / total);
                    QPointF diagramLocation = translate(tPunkt);
                    QPointF widgetLocation = plane->translate(diagramLocation);

                    paintMarker(p, model()->index(row, column, rootIndex()), widgetLocation); // checked
                    QString text = tr("(%1, %2, %3)")
                                       .arg(x * 100, 0, 'f', 0)
                                       .arg(y * 100, 0, 'f', 0)
                                       .arg(z * 100, 0, 'f', 0);
                    d->paintDataValueText(p, attrs, widgetLocation, true, text, true);
                } else {
                    // ignore and do not paint this point, garbage data
                    qDebug() << "TernaryPointDiagram::paint: data point x/y/z:"
                             << x << "/" << y << "/" << z << "ignored, unusable.";
                }
            } else {
                frameValues[xIdx] = NaN;
                frameValues[yIdx] = NaN;
                frameValues[zIdx] = NaN;
            }
        }
    }
}

const QPair<QPointF, QPointF> TernaryPointDiagram::calculateDataBoundaries() const
{
    // this is a constant, because we defined it to be one:
    static QPair<QPointF, QPointF> Boundaries(
        TriangleBottomLeft,
        QPointF(TriangleBottomRight.x(), TriangleHeight));
    return Boundaries;
}
