/****************************************************************************
**
** This file is part of the KD Chart library.
**
** SPDX-FileCopyrightText: 2001-2022 Klaralvdalens Datakonsult AB, a KDAB Group company <info@kdab.com>
**
** SPDX-License-Identifier: MIT
**
****************************************************************************/

#ifndef KDCHARTTHEME_H
#define KDCHARTTHEME_H

#include "KDChartGlobal.h"

#include <QColor>
#include <QFont>
#include <QLinearGradient>
#include <QMetaType>

namespace KDChart {

/**
 * \class Theme KDChartTheme.h KDChartTheme
 * \brief Theme definition inspired by Qt Graphs QGraphsTheme.
 *
 * Theme stores chart-wide visual style values used by KDChart::Chart,
 * including palette colors, gradients, axis/grid line styles and label fonts.
 *
 * This is a value type and can be copied freely.
 *
 * \sa Chart::setTheme, Chart::theme, ThemeId
 */
class KDCHART_EXPORT Theme
{
public:
    /**
     * \brief Built-in theme presets.
     *
     * Preset names are aligned with Qt Graphs where possible.
     * Legacy is provided to restore the classic KDChart look.
     *
     * \sa setTheme, theme
     */
    enum ThemeId
    {
        QtGreen = 0,
        QtGreenNeon,
        MixSeries,
        OrangeSeries,
        YellowSeries,
        BlueSeries,
        PurpleSeries,
        GreySeries,
        // Preserves classic KDChart defaults (palette/grid/axis reset path in Chart).
        Legacy = 99,
        // Any value >= UserDefined is treated as a custom/user-defined theme id.
        UserDefined = 100
    };

    /**
     * \brief Color application mode for series brushes.
     *
     * \sa setColorStyle, colorStyle, setSeriesGradients
     */
    enum ColorStyle
    {
        Uniform = 0,
        ObjectGradient,
        RangeGradient
    };

    /**
     * \brief Global light/dark policy for preset-based themes.
     *
     * \sa setColorScheme, colorScheme, setTheme
     */
    enum ColorScheme
    {
        Automatic = 0,
        Light,
        Dark
    };

    Theme();
    Theme(const Theme &);
    Theme &operator=(const Theme &);
    ~Theme();

    /**
     * \brief Convenience factory creating a theme from preset and color scheme.
     *
     * This is equivalent to constructing Theme and calling setTheme() and
     * setColorScheme().
     *
     * \sa setTheme, setColorScheme
     */
    static Theme fromPreset(ThemeId preset, ColorScheme scheme = Automatic);

    bool operator==(const Theme &other) const;
    inline bool operator!=(const Theme &other) const
    {
        return !operator==(other);
    }

    /**
     * \brief Selects one of the built-in presets.
     *
     * Calling this with a value lower than UserDefined reapplies preset
     * values for colors, gradients and line styles.
     * To keep the classic KDChart appearance, use Legacy.
     * Any id >= UserDefined is treated as custom and does not trigger
     * preset application.
     *
     * \sa theme, setColorScheme, resetColorTheme
     */
    void setTheme(ThemeId newTheme);
    /**
     * Returns the current preset identifier.
     * \sa setTheme
     */
    ThemeId theme() const;

    /**
     * \brief Sets the global light/dark scheme used by preset themes.
     *
     * For custom ids (theme() >= UserDefined), this value is stored but does
     * not overwrite custom fields.
     *
     * \sa colorScheme, setTheme, resetColorTheme
     */
    void setColorScheme(ColorScheme newColorScheme);
    /**
     * Returns the current global light/dark scheme.
     * \sa setColorScheme
     */
    ColorScheme colorScheme() const;

    /**
     * \brief Sets how series colors are converted into brushes.
     * \sa colorStyle, setSeriesGradients
     */
    void setColorStyle(ColorStyle newColorStyle);
    /**
     * Returns the current color application mode.
     * \sa setColorStyle
     */
    ColorStyle colorStyle() const;

    /**
     * \brief Reapplies the active preset values.
     *
     * No effect when theme() >= UserDefined.
     *
     * \sa setTheme, setColorScheme
     */
    void resetColorTheme();

    /**
     * \brief Sets the chart background color.
     * \sa backgroundColor, setBackgroundVisible
     */
    void setBackgroundColor(const QColor &newBackgroundColor);
    /**
     * Returns the chart background color.
     * \sa setBackgroundColor
     */
    QColor backgroundColor() const;
    /**
     * \brief Enables or disables the chart background.
     * \sa isBackgroundVisible, setBackgroundColor
     */
    void setBackgroundVisible(bool newBackgroundVisible);
    /**
     * Returns whether the chart background is visible.
     * \sa setBackgroundVisible
     */
    bool isBackgroundVisible() const;

    /**
     * \brief Sets the plot area background color.
     * \sa plotAreaBackgroundColor, setPlotAreaBackgroundVisible
     */
    void setPlotAreaBackgroundColor(const QColor &newBackgroundColor);
    /**
     * Returns the plot area background color.
     * \sa setPlotAreaBackgroundColor
     */
    QColor plotAreaBackgroundColor() const;
    /**
     * \brief Enables or disables the plot area background.
     * \sa isPlotAreaBackgroundVisible, setPlotAreaBackgroundColor
     */
    void setPlotAreaBackgroundVisible(bool newBackgroundVisibility);
    /**
     * Returns whether the plot area background is visible.
     * \sa setPlotAreaBackgroundVisible
     */
    bool isPlotAreaBackgroundVisible() const;

    /**
     * \brief Enables or disables grid drawing.
     * \sa isGridVisible
     */
    void setGridVisible(bool newGridVisibility);
    /**
     * Returns whether grid drawing is enabled.
     * \sa setGridVisible
     */
    bool isGridVisible() const;

    /**
     * \brief Sets a common font for labels.
     *
     * This also updates axisXLabelFont(), axisYLabelFont() and axisZLabelFont().
     *
     * \sa labelFont, setAxisXLabelFont, setAxisYLabelFont, setAxisZLabelFont
     */
    void setLabelFont(const QFont &newFont);
    /**
     * Returns the common label font.
     * \sa setLabelFont
     */
    QFont labelFont() const;

    /**
     * \brief Enables or disables label drawing.
     * \sa labelsVisible
     */
    void setLabelsVisible(bool newLabelsVisibility);
    /**
     * Returns whether labels are visible.
     * \sa setLabelsVisible
     */
    bool labelsVisible() const;

    /**
     * \brief Sets the label background color.
     * \sa labelBackgroundColor, setLabelBackgroundVisible
     */
    void setLabelBackgroundColor(const QColor &newLabelBackgroundColor);
    /**
     * Returns the label background color.
     * \sa setLabelBackgroundColor
     */
    QColor labelBackgroundColor() const;

    /**
     * \brief Sets the label text color.
     *
     * This also updates axis and grid label text colors.
     *
     * \sa labelTextColor, setAxisXLabelTextColor, setAxisYLabelTextColor
     */
    void setLabelTextColor(const QColor &newLabelTextColor);
    /**
     * Returns the label text color.
     * \sa setLabelTextColor
     */
    QColor labelTextColor() const;

    /**
     * \brief Enables or disables label background fill.
     * \sa isLabelBackgroundVisible, setLabelBackgroundColor
     */
    void setLabelBackgroundVisible(bool newLabelBackgroundVisibility);
    /**
     * Returns whether label background fill is visible.
     * \sa setLabelBackgroundVisible
     */
    bool isLabelBackgroundVisible() const;

    /**
     * \brief Enables or disables a border around label backgrounds.
     * \sa isLabelBorderVisible
     */
    void setLabelBorderVisible(bool newLabelBorderVisibility);
    /**
     * Returns whether label background borders are visible.
     * \sa setLabelBorderVisible
     */
    bool isLabelBorderVisible() const;

    /**
     * \brief Sets the base colors used for series rendering.
     * \sa seriesColors, setSeriesGradients, setBorderColors
     */
    void setSeriesColors(const QList<QColor> &newSeriesColors);
    /**
     * Returns the configured base colors for series rendering.
     * \sa setSeriesColors
     */
    QList<QColor> seriesColors() const;

    /**
     * \brief Sets border colors used for series outlines.
     * \sa borderColors, setSeriesColors, setBorderWidth
     */
    void setBorderColors(const QList<QColor> &newBorderColors);
    /**
     * Returns the configured series border colors.
     * \sa setBorderColors
     */
    QList<QColor> borderColors() const;

    /**
     * \brief Sets the width used for series borders.
     * \sa borderWidth, setBorderColors
     */
    void setBorderWidth(qreal newBorderWidth);
    /**
     * Returns the width used for series borders.
     * \sa setBorderWidth
     */
    qreal borderWidth() const;

    /**
     * \brief Sets gradients used for series rendering.
     * \sa seriesGradients, setColorStyle, setSeriesColors
     */
    void setSeriesGradients(const QList<QLinearGradient> &newSeriesGradients);
    /**
     * Returns the configured series gradients.
     * \sa setSeriesGradients
     */
    QList<QLinearGradient> seriesGradients() const;

    // Compatibility aliases for easier migration from QGraphsTheme naming.
    /**
     * \brief Compatibility alias for setSeriesColors().
     * \sa setSeriesColors
     */
    void setBaseColors(const QList<QColor> &newBaseColors);
    /**
     * \brief Compatibility alias for seriesColors().
     * \sa seriesColors
     */
    QList<QColor> baseColors() const;
    /**
     * \brief Compatibility alias for setSeriesGradients().
     * \sa setSeriesGradients
     */
    void setBaseGradients(const QList<QLinearGradient> &newBaseGradients);
    /**
     * \brief Compatibility alias for seriesGradients().
     * \sa seriesGradients
     */
    QList<QLinearGradient> baseGradients() const;

    /**
     * \brief Sets the color used for single-selection highlighting.
     * \sa singleHighlightColor, setSingleHighlightGradient
     */
    void setSingleHighlightColor(const QColor &newSingleHighlightColor);
    /**
     * Returns the color used for single-selection highlighting.
     * \sa setSingleHighlightColor
     */
    QColor singleHighlightColor() const;

    /**
     * \brief Sets the color used for multi-selection highlighting.
     * \sa multiHighlightColor, setMultiHighlightGradient
     */
    void setMultiHighlightColor(const QColor &newMultiHighlightColor);
    /**
     * Returns the color used for multi-selection highlighting.
     * \sa setMultiHighlightColor
     */
    QColor multiHighlightColor() const;

    /**
     * \brief Sets the gradient used for single-selection highlighting.
     * \sa singleHighlightGradient, setSingleHighlightColor
     */
    void setSingleHighlightGradient(const QLinearGradient &gradient);
    /**
     * Returns the gradient used for single-selection highlighting.
     * \sa setSingleHighlightGradient
     */
    QLinearGradient singleHighlightGradient() const;

    /**
     * \brief Sets the gradient used for multi-selection highlighting.
     * \sa multiHighlightGradient, setMultiHighlightColor
     */
    void setMultiHighlightGradient(const QLinearGradient &gradient);
    /**
     * Returns the gradient used for multi-selection highlighting.
     * \sa setMultiHighlightGradient
     */
    QLinearGradient multiHighlightGradient() const;

    /**
     * \brief Sets the X axis label font.
     * \sa axisXLabelFont, setLabelFont
     */
    void setAxisXLabelFont(const QFont &newAxisXLabelFont);
    /**
     * Returns the X axis label font.
     * \sa setAxisXLabelFont
     */
    QFont axisXLabelFont() const;

    /**
     * \brief Sets the Y axis label font.
     * \sa axisYLabelFont, setLabelFont
     */
    void setAxisYLabelFont(const QFont &newAxisYLabelFont);
    /**
     * Returns the Y axis label font.
     * \sa setAxisYLabelFont
     */
    QFont axisYLabelFont() const;

    /**
     * \brief Sets the Z axis label font.
     * \sa axisZLabelFont, setLabelFont
     */
    void setAxisZLabelFont(const QFont &newAxisZLabelFont);
    /**
     * Returns the Z axis label font.
     * \sa setAxisZLabelFont
     */
    QFont axisZLabelFont() const;

    // Replacement properties for QGraphsLine-based APIs.
    /**
     * \brief Sets the major grid line color.
     * \sa gridMainColor, setGridSubColor
     */
    void setGridMainColor(const QColor &color);
    /**
     * Returns the major grid line color.
     * \sa setGridMainColor
     */
    QColor gridMainColor() const;
    /**
     * \brief Sets the sub-grid line color.
     * \sa gridSubColor, setGridMainColor
     */
    void setGridSubColor(const QColor &color);
    /**
     * Returns the sub-grid line color.
     * \sa setGridSubColor
     */
    QColor gridSubColor() const;
    /**
     * \brief Sets the major grid line width.
     * \sa gridMainWidth, setGridSubWidth
     */
    void setGridMainWidth(qreal width);
    /**
     * Returns the major grid line width.
     * \sa setGridMainWidth
     */
    qreal gridMainWidth() const;
    /**
     * \brief Sets the sub-grid line width.
     * \sa gridSubWidth, setGridMainWidth
     */
    void setGridSubWidth(qreal width);
    /**
     * Returns the sub-grid line width.
     * \sa setGridSubWidth
     */
    qreal gridSubWidth() const;
    /**
     * \brief Sets the text color used for grid labels.
     * \sa gridLabelTextColor
     */
    void setGridLabelTextColor(const QColor &color);
    /**
     * Returns the text color used for grid labels.
     * \sa setGridLabelTextColor
     */
    QColor gridLabelTextColor() const;

    /**
     * \brief Sets the X axis major line color.
     * \sa axisXMainColor, setAxisXSubColor
     */
    void setAxisXMainColor(const QColor &color);
    /**
     * Returns the X axis major line color.
     * \sa setAxisXMainColor
     */
    QColor axisXMainColor() const;
    /**
     * \brief Sets the X axis sub-line color.
     * \sa axisXSubColor, setAxisXMainColor
     */
    void setAxisXSubColor(const QColor &color);
    /**
     * Returns the X axis sub-line color.
     * \sa setAxisXSubColor
     */
    QColor axisXSubColor() const;
    /**
     * \brief Sets the X axis major line width.
     * \sa axisXMainWidth, setAxisXSubWidth
     */
    void setAxisXMainWidth(qreal width);
    /**
     * Returns the X axis major line width.
     * \sa setAxisXMainWidth
     */
    qreal axisXMainWidth() const;
    /**
     * \brief Sets the X axis sub-line width.
     * \sa axisXSubWidth, setAxisXMainWidth
     */
    void setAxisXSubWidth(qreal width);
    /**
     * Returns the X axis sub-line width.
     * \sa setAxisXSubWidth
     */
    qreal axisXSubWidth() const;
    /**
     * \brief Sets the X axis label text color.
     * \sa axisXLabelTextColor
     */
    void setAxisXLabelTextColor(const QColor &color);
    /**
     * Returns the X axis label text color.
     * \sa setAxisXLabelTextColor
     */
    QColor axisXLabelTextColor() const;

    /**
     * \brief Sets the Y axis major line color.
     * \sa axisYMainColor, setAxisYSubColor
     */
    void setAxisYMainColor(const QColor &color);
    /**
     * Returns the Y axis major line color.
     * \sa setAxisYMainColor
     */
    QColor axisYMainColor() const;
    /**
     * \brief Sets the Y axis sub-line color.
     * \sa axisYSubColor, setAxisYMainColor
     */
    void setAxisYSubColor(const QColor &color);
    /**
     * Returns the Y axis sub-line color.
     * \sa setAxisYSubColor
     */
    QColor axisYSubColor() const;
    /**
     * \brief Sets the Y axis major line width.
     * \sa axisYMainWidth, setAxisYSubWidth
     */
    void setAxisYMainWidth(qreal width);
    /**
     * Returns the Y axis major line width.
     * \sa setAxisYMainWidth
     */
    qreal axisYMainWidth() const;
    /**
     * \brief Sets the Y axis sub-line width.
     * \sa axisYSubWidth, setAxisYMainWidth
     */
    void setAxisYSubWidth(qreal width);
    /**
     * Returns the Y axis sub-line width.
     * \sa setAxisYSubWidth
     */
    qreal axisYSubWidth() const;
    /**
     * \brief Sets the Y axis label text color.
     * \sa axisYLabelTextColor
     */
    void setAxisYLabelTextColor(const QColor &color);
    /**
     * Returns the Y axis label text color.
     * \sa setAxisYLabelTextColor
     */
    QColor axisYLabelTextColor() const;

    /**
     * \brief Sets the Z axis major line color.
     * \sa axisZMainColor, setAxisZSubColor
     */
    void setAxisZMainColor(const QColor &color);
    /**
     * Returns the Z axis major line color.
     * \sa setAxisZMainColor
     */
    QColor axisZMainColor() const;
    /**
     * \brief Sets the Z axis sub-line color.
     * \sa axisZSubColor, setAxisZMainColor
     */
    void setAxisZSubColor(const QColor &color);
    /**
     * Returns the Z axis sub-line color.
     * \sa setAxisZSubColor
     */
    QColor axisZSubColor() const;
    /**
     * \brief Sets the Z axis major line width.
     * \sa axisZMainWidth, setAxisZSubWidth
     */
    void setAxisZMainWidth(qreal width);
    /**
     * Returns the Z axis major line width.
     * \sa setAxisZMainWidth
     */
    qreal axisZMainWidth() const;
    /**
     * \brief Sets the Z axis sub-line width.
     * \sa axisZSubWidth, setAxisZMainWidth
     */
    void setAxisZSubWidth(qreal width);
    /**
     * Returns the Z axis sub-line width.
     * \sa setAxisZSubWidth
     */
    qreal axisZSubWidth() const;
    /**
     * \brief Sets the Z axis label text color.
     * \sa axisZLabelTextColor
     */
    void setAxisZLabelTextColor(const QColor &color);
    /**
     * Returns the Z axis label text color.
     * \sa setAxisZLabelTextColor
     */
    QColor axisZLabelTextColor() const;

private:
    KDCHART_DECLARE_PRIVATE_BASE_VALUE(Theme)
};
}

#if !defined(QT_NO_DEBUG_STREAM)
KDCHART_EXPORT QDebug operator<<(QDebug, const KDChart::Theme &);
#endif

KDCHART_DECLARE_SWAP_SPECIALISATION(KDChart::Theme)

QT_BEGIN_NAMESPACE
Q_DECLARE_TYPEINFO(KDChart::Theme, Q_MOVABLE_TYPE);
QT_END_NAMESPACE

Q_DECLARE_METATYPE(KDChart::Theme)

#endif
