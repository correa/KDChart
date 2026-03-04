/****************************************************************************
**
** This file is part of the KD Chart library.
**
** SPDX-FileCopyrightText: 2001-2022 Klaralvdalens Datakonsult AB, a KDAB Group company <info@kdab.com>
**
** SPDX-License-Identifier: MIT
**
****************************************************************************/

#ifndef KDCHARTANIMATIONVALUECACHE_P_H
#define KDCHARTANIMATIONVALUECACHE_P_H

//
//  W A R N I N G
//  -------------
//
// This file is not part of the KD Chart API.  It exists purely as an
// implementation detail.  This header file may change from version to
// version without notice, or even be removed.
//
// We mean it.
//

#include <QModelIndex>
#include <QVector>

#include "KDChartPaintContext.h"


#include <KDABLibFakes>

namespace KDChart {

class AnimationValueCache
{
public:
    static int cacheIndex(int row, int column, int columnCount)
    {
        return row * columnCount + column;
    }

    void prepareAnimationState(bool animationActive, qreal animationProgress,
                               int rowCount, int columnCount, bool forceFromZero = false)
    {
        if (!animationActive) {
            m_hasFromValues = false;
            m_fromValues.clear();
            return;
        }

        const bool cycleRestart = !m_animationWasActive || animationProgress < (m_lastAnimationProgress - 1e-6);
        if (!cycleRestart) {
            return;
        }

        const int valueCount = rowCount * columnCount;
        const bool canSnapshot = (m_lastRowCount == rowCount)
            && (m_lastColumnCount == columnCount)
            && (m_lastValues.size() == valueCount);

        if (forceFromZero) {
            m_fromValues.clear();
            m_hasFromValues = false;
        } else if (canSnapshot) {
            m_fromValues = m_lastValues;
            m_hasFromValues = true;
        } else {
            m_fromValues.clear();
            m_hasFromValues = false;
        }
    }

    qreal animatedValueForCell(int row, int column, int columnCount,
                               qreal currentValue, qreal animationProgress) const
    {
        if (ISNAN(currentValue)) {
            return currentValue;
        }
        if (!m_hasFromValues) {
            return currentValue * animationProgress;
        }

        const int idx = cacheIndex(row, column, columnCount);
        if (idx < 0 || idx >= m_fromValues.size()) {
            return currentValue;
        }

        const qreal fromValue = m_fromValues.at(idx);
        if (ISNAN(fromValue)) {
            return currentValue * animationProgress;
        }

        return fromValue + (currentValue - fromValue) * animationProgress;
    }

    qreal animatedValueForIndex(const QModelIndex &sourceIndex, int columnCount,
                                qreal currentValue, qreal animationProgress) const
    {
        if (!sourceIndex.isValid()) {
            return currentValue;
        }
        return animatedValueForCell(sourceIndex.row(), sourceIndex.column(), columnCount,
                                    currentValue, animationProgress);
    }

    void storeFrameValue(QVector<qreal> &frameValues, int row, int column, int columnCount, qreal value) const
    {
        const int idx = cacheIndex(row, column, columnCount);
        if (idx >= 0 && idx < frameValues.size()) {
            frameValues[idx] = value;
        }
    }

    void storeFrameValueForIndex(QVector<qreal> &frameValues, const QModelIndex &sourceIndex,
                                 int columnCount, qreal value) const
    {
        if (!sourceIndex.isValid()) {
            return;
        }
        const int idx = cacheIndex(sourceIndex.row(), sourceIndex.column(), columnCount);
        if (idx >= 0 && idx < frameValues.size()) {
            frameValues[idx] = value;
        }
    }

    void finishAnimationState(const QVector<qreal> &frameValues,
                              int rowCount, int columnCount,
                              bool animationActive, qreal animationProgress)
    {
        m_lastValues = frameValues;
        m_lastRowCount = rowCount;
        m_lastColumnCount = columnCount;
        m_animationWasActive = animationActive;
        m_lastAnimationProgress = animationActive ? animationProgress : 1.0;
    }

    void prepareAnimationStateRows(bool animationActive, qreal animationProgress, int rowCount,
                                   bool forceFromZero = false)
    {
        prepareAnimationState(animationActive, animationProgress, rowCount, 1, forceFromZero);
    }

    qreal animatedValueForRow(int row, qreal currentValue, qreal animationProgress) const
    {
        return animatedValueForCell(row, 0, 1, currentValue, animationProgress);
    }

    void finishAnimationStateRows(const QVector<qreal> &frameValues, int rowCount,
                                  bool animationActive, qreal animationProgress)
    {
        finishAnimationState(frameValues, rowCount, 1, animationActive, animationProgress);
    }

private:
    QVector<qreal> m_lastValues;
    QVector<qreal> m_fromValues;
    int m_lastRowCount = 0;
    int m_lastColumnCount = 0;
    bool m_hasFromValues = false;
    bool m_animationWasActive = false;
    qreal m_lastAnimationProgress = 1.0;
};

class AnimationFrame
{
public:
    AnimationFrame(AnimationValueCache &cache, const PaintContext *ctx, int rowCount, int columnCount)
        : m_cache(cache)
        , m_rowCount(rowCount)
        , m_columnCount(columnCount)
        , m_animationActive(ctx && ctx->isAnimationActive())
        , m_animationProgress(ctx ? ctx->animationProgress() : 1.0)
        , m_frameValues(&m_ownedFrameValues)
    {
        m_ownedFrameValues.fill(NaN, rowCount * columnCount);
        const bool replayFromZero = ctx && ctx->isAnimationReplayFromZero();
        m_cache.prepareAnimationState(m_animationActive, m_animationProgress, rowCount, columnCount, replayFromZero);
    }

    AnimationFrame(AnimationValueCache &cache, const PaintContext *ctx,
                   int rowCount, int columnCount, QVector<qreal> &frameValues)
        : m_cache(cache)
        , m_rowCount(rowCount)
        , m_columnCount(columnCount)
        , m_animationActive(ctx && ctx->isAnimationActive())
        , m_animationProgress(ctx ? ctx->animationProgress() : 1.0)
        , m_frameValues(&frameValues)
    {
        frameValues.fill(NaN, rowCount * columnCount);
        const bool replayFromZero = ctx && ctx->isAnimationReplayFromZero();
        m_cache.prepareAnimationState(m_animationActive, m_animationProgress, rowCount, columnCount, replayFromZero);
    }

    ~AnimationFrame()
    {
        m_cache.finishAnimationState(*m_frameValues, m_rowCount, m_columnCount, m_animationActive, m_animationProgress);
    }

    qreal progress() const
    {
        return m_animationProgress;
    }

    QVector<qreal> &frameValues()
    {
        return *m_frameValues;
    }

    int valueIndex(int row, int column) const
    {
        return AnimationValueCache::cacheIndex(row, column, m_columnCount);
    }

    qreal animatedValueForCell(int row, int column, qreal currentValue) const
    {
        return m_cache.animatedValueForCell(row, column, m_columnCount, currentValue, m_animationProgress);
    }

    qreal animatedValueForIndex(const QModelIndex &sourceIndex, qreal currentValue) const
    {
        return m_cache.animatedValueForIndex(sourceIndex, m_columnCount, currentValue, m_animationProgress);
    }

    void storeFrameValue(int row, int column, qreal value)
    {
        m_cache.storeFrameValue(*m_frameValues, row, column, m_columnCount, value);
    }

    void storeFrameValueForIndex(const QModelIndex &sourceIndex, qreal value)
    {
        m_cache.storeFrameValueForIndex(*m_frameValues, sourceIndex, m_columnCount, value);
    }

private:
    Q_DISABLE_COPY(AnimationFrame)

    AnimationValueCache &m_cache;
    int m_rowCount;
    int m_columnCount;
    bool m_animationActive;
    qreal m_animationProgress;
    QVector<qreal> m_ownedFrameValues;
    QVector<qreal> *m_frameValues;
};
}

#endif
