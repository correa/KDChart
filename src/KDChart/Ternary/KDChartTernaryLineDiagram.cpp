/****************************************************************************
**
** This file is part of the KD Chart library.
**
** SPDX-FileCopyrightText: 2001 Klarälvdalens Datakonsult AB, a KDAB Group company <info@kdab.com>
**
** SPDX-License-Identifier: MIT
**
****************************************************************************/

#include "KDChartTernaryLineDiagram.h"
#include "KDChartTernaryLineDiagram_p.h"

#include <limits>

#include <QPainter>

#include <KDChartPaintContext.h>

#include "KDChartDataValueAttributes.h"
#include "KDChartLineAttributes.h"
#include "KDChartMarkerAttributes.h"
#include "KDChartPainterSaver_p.h"
#include "TernaryConstants.h"
#include "TernaryPoint.h"

using namespace KDChart;

#define d d_func()

TernaryLineDiagram::Private::Private()
    : AbstractTernaryDiagram::Private()
{
}

TernaryLineDiagram::TernaryLineDiagram(QWidget *parent,
                                       TernaryCoordinatePlane *plane)
    : AbstractTernaryDiagram(new Private(), parent, plane)
{
    init();
    setDatasetDimensionInternal(3); // the third column is implicit

    DataValueAttributes dataValueAttributes;
    dataValueAttributes.setVisible(true);
    MarkerAttributes markerAttributes;
    markerAttributes.setMarkerStyle(MarkerAttributes::MarkerCircle);
    markerAttributes.setVisible(true);
    dataValueAttributes.setMarkerAttributes(markerAttributes);
    attributesModel()->setDefaultForRole(
        KDChart::DataValueLabelAttributesRole,
        QVariant::fromValue(dataValueAttributes));
}

TernaryLineDiagram::~TernaryLineDiagram()
{
}

void TernaryLineDiagram::init()
{
}

void TernaryLineDiagram::resize(const QSizeF &area)
{
    Q_UNUSED(area);
}

void TernaryLineDiagram::paint(PaintContext *paintContext)
{
    d->reverseMapper.clear();

    d->paint(paintContext);
    // sanity checks:
    if (model() == nullptr)
        return;

    QPainter *p = paintContext->painter();
    PainterSaver s(p);

    auto *plane =
        ( TernaryCoordinatePlane * )paintContext->coordinatePlane();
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

    QPointF start;
    for (int column = 0; column + 2 < columnCount; column += datasetDimension()) {
        for (int row = 0; row < rowCount; row++) {
            const int xIdx = d->m_animationCache.cacheIndex(row, column, columnCount);
            const int yIdx = d->m_animationCache.cacheIndex(row, column + 1, columnCount);
            const int zIdx = d->m_animationCache.cacheIndex(row, column + 2, columnCount);
            // see if there is data otherwise skip
            QModelIndex base = model()->index(row, column); // checked
            if (!model()->data(base).isNull()) {
                p->setPen(PrintingParameters::scalePen(pen(base)));
                p->setBrush(brush(base));

                // retrieve data
                x = qMax(model()->data(model()->index(row, column, rootIndex())).toReal(), // checked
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

                qreal total = x + y + z;
                if (fabs(total) > 3 * std::numeric_limits<qreal>::epsilon()) {
                    TernaryPoint tPunkt(x / total, y / total);
                    QPointF diagramLocation = translate(tPunkt);
                    QPointF widgetLocation = plane->translate(diagramLocation);

                    if (row > 0) {
                        p->drawLine(start, widgetLocation);
                    }
                    paintMarker(p, model()->index(row, column, rootIndex()), widgetLocation); // checked
                    start = widgetLocation;
                    // retrieve text and data value attributes
                    // FIXME use data model DisplayRole text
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

const QPair<QPointF, QPointF> TernaryLineDiagram::calculateDataBoundaries() const
{
    // this is a constant, because we defined it to be one:
    static QPair<QPointF, QPointF> Boundaries(
        TriangleBottomLeft,
        QPointF(TriangleBottomRight.x(), TriangleHeight));
    return Boundaries;
}
