/****************************************************************************
**
** This file is part of the KD Chart library.
**
** SPDX-FileCopyrightText: 2001 Klarälvdalens Datakonsult AB, a KDAB Group company <info@kdab.com>
**
** SPDX-License-Identifier: MIT
**
****************************************************************************/

#include "KDChartPaintContext.h"
#include "KDChartAbstractCoordinatePlane.h"

#include <QPainter>
#include <QRectF>
#include <QtGlobal>

#include <KDABLibFakes>

using namespace KDChart;

#define d (d_func())

class PaintContext::Private
{
public:
    QPainter *painter = nullptr;
    QRectF rect;
    AbstractCoordinatePlane *plane = nullptr;
    bool animationActive = false;
    qreal animationProgress = 1.0;
    bool animationReplayFromZero = false;

    Private()
    {
    }
};

PaintContext::PaintContext()
    : _d(new Private())
{
}

PaintContext::~PaintContext()
{
    delete _d;
}

const QRectF PaintContext::rectangle() const
{
    return d->rect;
}

void PaintContext::setRectangle(const QRectF &rect)
{
    d->rect = rect;
}

QPainter *PaintContext::painter() const
{
    return d->painter;
}

void PaintContext::setPainter(QPainter *painter)
{
    d->painter = painter;
}

AbstractCoordinatePlane *PaintContext::coordinatePlane() const
{
    return d->plane;
}

void PaintContext::setCoordinatePlane(AbstractCoordinatePlane *plane)
{
    d->plane = plane;
}

bool PaintContext::isAnimationActive() const
{
    return d->animationActive;
}

void PaintContext::setAnimationActive(bool active)
{
    d->animationActive = active;
}

qreal PaintContext::animationProgress() const
{
    return d->animationProgress;
}

void PaintContext::setAnimationProgress(qreal progress)
{
    d->animationProgress = qBound<qreal>(0.0, progress, 1.0);
}

bool PaintContext::isAnimationReplayFromZero() const
{
    return d->animationReplayFromZero;
}

void PaintContext::setAnimationReplayFromZero(bool replayFromZero)
{
    d->animationReplayFromZero = replayFromZero;
}
