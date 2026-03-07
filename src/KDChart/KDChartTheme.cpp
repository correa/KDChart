/****************************************************************************
**
** This file is part of the KD Chart library.
**
** SPDX-FileCopyrightText: 2001-2022 Klaralvdalens Datakonsult AB, a KDAB Group company <info@kdab.com>
**
** SPDX-License-Identifier: MIT
**
****************************************************************************/

#include "KDChartTheme.h"

#include <QApplication>
#include <QDebug>
#include <QPalette>
#include <QPen>

#include <KDABLibFakes>

#define d d_func()

using namespace KDChart;

namespace {
struct AxisLineStyle
{
    QColor mainColor;
    QColor subColor;
    qreal mainWidth = 1.0;
    qreal subWidth = 1.0;
    QColor labelTextColor;

    bool operator==(const AxisLineStyle &other) const
    {
        return mainColor == other.mainColor
            && subColor == other.subColor
            && qFuzzyCompare(mainWidth, other.mainWidth)
            && qFuzzyCompare(subWidth, other.subWidth)
            && labelTextColor == other.labelTextColor;
    }
};

static QList<QLinearGradient> gradientsFromColors(const QList<QColor> &colors)
{
    QList<QLinearGradient> gradients;
    for (const QColor &color : colors) {
        QLinearGradient g(0.0, 0.0, 0.0, 1.0);
        g.setCoordinateMode(QGradient::ObjectBoundingMode);
        g.setColorAt(0.0, color.lighter(125));
        g.setColorAt(1.0, color.darker(110));
        gradients << g;
    }
    return gradients;
}

static QList<QColor> darkerColors(const QList<QColor> &colors)
{
    QList<QColor> borderColors;
    for (const QColor &color : colors) {
        borderColors << color.darker(135);
    }
    return borderColors;
}

static QColor fallbackColor(const QList<QColor> &colors, const QColor &fallback)
{
    return colors.isEmpty() ? fallback : colors.first();
}

static bool isDarkScheme(Theme::ColorScheme scheme)
{
    if (scheme == Theme::Dark) {
        return true;
    }
    if (scheme == Theme::Light) {
        return false;
    }

    const QColor windowColor = QApplication::palette().color(QPalette::Window);
    const QColor textColor = QApplication::palette().color(QPalette::WindowText);
    return windowColor.lightness() < textColor.lightness();
}

static bool isUserDefinedThemeId(Theme::ThemeId themeId)
{
    return static_cast<int>(themeId) >= static_cast<int>(Theme::UserDefined);
}
}

class Theme::Private
{
public:
    void applyPreset(Theme::ThemeId preset)
    {
        const bool darkScheme = isDarkScheme(colorScheme);

        theme = preset;
        if (isUserDefinedThemeId(preset)) {
            return;
        }

        switch (preset) {
        case Theme::QtGreen:
            seriesColors = QList<QColor>()
                << QColor(0x2f, 0xae, 0x63)
                << QColor(0x1f, 0x96, 0x6f)
                << QColor(0x3c, 0x84, 0xa7)
                << QColor(0x72, 0xbb, 0x53)
                << QColor(0x99, 0xd9, 0x8c);
            break;
        case Theme::QtGreenNeon:
            seriesColors = QList<QColor>()
                << QColor(0x00, 0xe6, 0x76)
                << QColor(0x00, 0xff, 0x9f)
                << QColor(0x39, 0xff, 0x14)
                << QColor(0x95, 0xff, 0x00)
                << QColor(0x54, 0xf5, 0x9c);
            break;
        case Theme::MixSeries:
            seriesColors = QList<QColor>()
                << QColor(0x20, 0x9f, 0xdf)
                << QColor(0xeb, 0x88, 0x17)
                << QColor(0x6d, 0x5f, 0xd5)
                << QColor(0xbf, 0x59, 0x3e)
                << QColor(0x38, 0xad, 0x6b);
            break;
        case Theme::OrangeSeries:
            seriesColors = QList<QColor>()
                << QColor(0xf2, 0x76, 0x2e)
                << QColor(0xf8, 0x95, 0x3f)
                << QColor(0xff, 0xb0, 0x55)
                << QColor(0xd8, 0x5b, 0x13)
                << QColor(0xc9, 0x4a, 0x00);
            break;
        case Theme::YellowSeries:
            seriesColors = QList<QColor>()
                << QColor(0xf5, 0xc3, 0x42)
                << QColor(0xff, 0xd8, 0x57)
                << QColor(0xff, 0xe3, 0x7a)
                << QColor(0xd4, 0xa2, 0x1f)
                << QColor(0xb4, 0x84, 0x00);
            break;
        case Theme::BlueSeries:
            seriesColors = QList<QColor>()
                << QColor(0x20, 0x9f, 0xdf)
                << QColor(0x3c, 0x84, 0xa7)
                << QColor(0x4b, 0xa3, 0xc3)
                << QColor(0x6d, 0x5f, 0xd5)
                << QColor(0x78, 0x9a, 0xd8);
            break;
        case Theme::PurpleSeries:
            seriesColors = QList<QColor>()
                << QColor(0x6d, 0x5f, 0xd5)
                << QColor(0x8f, 0x6f, 0xd8)
                << QColor(0xb0, 0x78, 0xdf)
                << QColor(0x5a, 0x45, 0xb8)
                << QColor(0x94, 0x60, 0xc7);
            break;
        case Theme::GreySeries:
            seriesColors = QList<QColor>()
                << QColor(0x7b, 0x7f, 0x8c)
                << QColor(0x8d, 0x93, 0xa1)
                << QColor(0xa0, 0xa7, 0xb6)
                << QColor(0x60, 0x65, 0x72)
                << QColor(0x4a, 0x4f, 0x5b);
            break;
        case Theme::Legacy:
            seriesColors.clear();
            borderColors.clear();
            seriesGradients.clear();

            backgroundColor = QColor(0xff, 0xff, 0xff);
            plotAreaBackgroundColor = QColor(0xff, 0xff, 0xff);
            labelTextColor = QColor(0x00, 0x00, 0x00);
            labelBackgroundColor = QColor(0xff, 0xff, 0xff);

            grid.mainColor = QColor(0x80, 0x80, 0x80);
            grid.subColor = QColor(0xa0, 0xa0, 0xa0);
            grid.mainWidth = 1.0;
            grid.subWidth = 1.0;
            grid.labelTextColor = QColor(0x00, 0x00, 0x00);

            axisX.mainColor = QColor(0x00, 0x00, 0x00);
            axisX.subColor = QColor(0x00, 0x00, 0x00);
            axisX.mainWidth = 1.0;
            axisX.subWidth = 1.0;
            axisX.labelTextColor = QColor(0x00, 0x00, 0x00);

            axisY = axisX;
            axisZ = axisX;

            singleHighlightColor = QColor();
            multiHighlightColor = QColor();
            singleHighlightGradient = QLinearGradient();
            multiHighlightGradient = QLinearGradient();

            backgroundVisible = false;
            plotAreaBackgroundVisible = false;
            gridVisible = true;
            labelsVisible = true;
            labelBackgroundVisible = false;
            labelBorderVisible = false;
            borderWidth = 1.0;

            {
                const QFont appFont = QApplication::font();
                labelFont = appFont;
                axisXLabelFont = appFont;
                axisYLabelFont = appFont;
                axisZLabelFont = appFont;
            }
            return;
        case Theme::UserDefined:
        default:
            return;
        }

        borderColors = darkerColors(seriesColors);
        seriesGradients = gradientsFromColors(seriesColors);

        if (darkScheme) {
            backgroundColor = QColor(0x17, 0x1a, 0x22);
            plotAreaBackgroundColor = QColor(0x21, 0x25, 0x30);
            labelTextColor = QColor(0xf0, 0xf2, 0xf5);
            labelBackgroundColor = QColor(0x2f, 0x35, 0x43);

            grid.mainColor = QColor(0x72, 0x78, 0x83);
            grid.subColor = QColor(0x48, 0x4f, 0x5b);
            grid.mainWidth = 1.0;
            grid.subWidth = 1.0;
            grid.labelTextColor = QColor(0xdd, 0xe2, 0xe8);

            axisX.mainColor = QColor(0x8e, 0x95, 0xa3);
            axisX.subColor = QColor(0x64, 0x6c, 0x7a);
            axisX.mainWidth = 1.2;
            axisX.subWidth = 1.0;
            axisX.labelTextColor = QColor(0xf0, 0xf2, 0xf5);

            axisY = axisX;
            axisZ = axisX;
        } else {
            backgroundColor = QColor(0xff, 0xff, 0xff);
            plotAreaBackgroundColor = QColor(0xfa, 0xfb, 0xfc);
            labelTextColor = QColor(0x35, 0x3a, 0x40);
            labelBackgroundColor = QColor(0xff, 0xff, 0xff);

            grid.mainColor = QColor(0xe1, 0xe5, 0xea);
            grid.subColor = QColor(0xee, 0xf1, 0xf5);
            grid.mainWidth = 1.0;
            grid.subWidth = 1.0;
            grid.labelTextColor = QColor(0x45, 0x4d, 0x58);

            axisX.mainColor = QColor(0xb3, 0xb9, 0xc1);
            axisX.subColor = QColor(0xdc, 0xe1, 0xe7);
            axisX.mainWidth = 1.0;
            axisX.subWidth = 1.0;
            axisX.labelTextColor = QColor(0x35, 0x3a, 0x40);

            axisY = axisX;
            axisZ = axisX;
        }

        singleHighlightColor = fallbackColor(seriesColors, QColor(0x20, 0x9f, 0xdf)).lighter(120);
        multiHighlightColor = fallbackColor(seriesColors.mid(1), QColor(0xeb, 0x88, 0x17)).lighter(120);
        {
            QLinearGradient g(0.0, 0.0, 0.0, 1.0);
            g.setCoordinateMode(QGradient::ObjectBoundingMode);
            g.setColorAt(0.0, singleHighlightColor.lighter(125));
            g.setColorAt(1.0, singleHighlightColor.darker(110));
            singleHighlightGradient = g;
        }
        {
            QLinearGradient g(0.0, 0.0, 0.0, 1.0);
            g.setCoordinateMode(QGradient::ObjectBoundingMode);
            g.setColorAt(0.0, multiHighlightColor.lighter(125));
            g.setColorAt(1.0, multiHighlightColor.darker(110));
            multiHighlightGradient = g;
        }

        backgroundVisible = true;
        plotAreaBackgroundVisible = true;
        gridVisible = true;
        labelsVisible = true;
        labelBackgroundVisible = false;
        labelBorderVisible = false;
        borderWidth = 1.0;

        const QFont appFont = QApplication::font();
        labelFont = appFont;
        axisXLabelFont = appFont;
        axisYLabelFont = appFont;
        axisZLabelFont = appFont;
    }

    Theme::ThemeId theme = Theme::QtGreen;
    Theme::ColorStyle colorStyle = Theme::Uniform;
    Theme::ColorScheme colorScheme = Theme::Automatic;

    QColor backgroundColor;
    bool backgroundVisible = true;
    QColor plotAreaBackgroundColor;
    bool plotAreaBackgroundVisible = true;
    bool gridVisible = true;

    QFont labelFont;
    bool labelsVisible = true;
    QColor labelBackgroundColor;
    QColor labelTextColor;
    bool labelBackgroundVisible = false;
    bool labelBorderVisible = false;

    QList<QColor> seriesColors;
    QList<QColor> borderColors;
    qreal borderWidth = 1.0;
    QList<QLinearGradient> seriesGradients;

    QColor singleHighlightColor;
    QColor multiHighlightColor;
    QLinearGradient singleHighlightGradient;
    QLinearGradient multiHighlightGradient;

    QFont axisXLabelFont;
    QFont axisYLabelFont;
    QFont axisZLabelFont;

    AxisLineStyle grid;
    AxisLineStyle axisX;
    AxisLineStyle axisY;
    AxisLineStyle axisZ;
};

Theme::Theme()
    : _d(new Private())
{
    d->applyPreset(QtGreen);
}

Theme Theme::fromPreset(Theme::ThemeId preset, Theme::ColorScheme scheme)
{
    Theme theme;
    theme.setTheme(preset);
    theme.setColorScheme(scheme);
    return theme;
}

Theme::Theme(const Theme &r)
    : _d(new Private(*r.d))
{
}

Theme &Theme::operator=(const Theme &r)
{
    if (this == &r) {
        return *this;
    }
    *d = *r.d;
    return *this;
}

Theme::~Theme()
{
    delete _d;
    _d = nullptr;
}

bool Theme::operator==(const Theme &other) const
{
    return theme() == other.theme()
        && colorScheme() == other.colorScheme()
        && colorStyle() == other.colorStyle()
        && backgroundColor() == other.backgroundColor()
        && isBackgroundVisible() == other.isBackgroundVisible()
        && plotAreaBackgroundColor() == other.plotAreaBackgroundColor()
        && isPlotAreaBackgroundVisible() == other.isPlotAreaBackgroundVisible()
        && isGridVisible() == other.isGridVisible()
        && labelFont() == other.labelFont()
        && labelsVisible() == other.labelsVisible()
        && labelBackgroundColor() == other.labelBackgroundColor()
        && labelTextColor() == other.labelTextColor()
        && isLabelBackgroundVisible() == other.isLabelBackgroundVisible()
        && isLabelBorderVisible() == other.isLabelBorderVisible()
        && seriesColors() == other.seriesColors()
        && borderColors() == other.borderColors()
        && qFuzzyCompare(borderWidth(), other.borderWidth())
        && seriesGradients() == other.seriesGradients()
        && singleHighlightColor() == other.singleHighlightColor()
        && multiHighlightColor() == other.multiHighlightColor()
        && singleHighlightGradient() == other.singleHighlightGradient()
        && multiHighlightGradient() == other.multiHighlightGradient()
        && axisXLabelFont() == other.axisXLabelFont()
        && axisYLabelFont() == other.axisYLabelFont()
        && axisZLabelFont() == other.axisZLabelFont()
        && d->grid == other.d->grid
        && d->axisX == other.d->axisX
        && d->axisY == other.d->axisY
        && d->axisZ == other.d->axisZ;
}

void Theme::setTheme(Theme::ThemeId newTheme)
{
    if (d->theme == newTheme) {
        return;
    }
    d->theme = newTheme;
    if (!isUserDefinedThemeId(newTheme)) {
        d->applyPreset(newTheme);
    }
}

Theme::ThemeId Theme::theme() const
{
    return d->theme;
}

void Theme::setColorScheme(Theme::ColorScheme newColorScheme)
{
    if (d->colorScheme == newColorScheme) {
        return;
    }
    d->colorScheme = newColorScheme;
    if (!isUserDefinedThemeId(d->theme)) {
        const ColorStyle currentStyle = d->colorStyle;
        d->applyPreset(d->theme);
        d->colorStyle = currentStyle;
    }
}

Theme::ColorScheme Theme::colorScheme() const
{
    return d->colorScheme;
}

void Theme::setColorStyle(Theme::ColorStyle newColorStyle)
{
    d->colorStyle = newColorStyle;
}

Theme::ColorStyle Theme::colorStyle() const
{
    return d->colorStyle;
}

void Theme::resetColorTheme()
{
    if (!isUserDefinedThemeId(d->theme)) {
        const ColorStyle currentStyle = d->colorStyle;
        d->applyPreset(d->theme);
        d->colorStyle = currentStyle;
    }
}

void Theme::setBackgroundColor(const QColor &newBackgroundColor)
{
    d->backgroundColor = newBackgroundColor;
}

QColor Theme::backgroundColor() const
{
    return d->backgroundColor;
}

void Theme::setBackgroundVisible(bool newBackgroundVisible)
{
    d->backgroundVisible = newBackgroundVisible;
}

bool Theme::isBackgroundVisible() const
{
    return d->backgroundVisible;
}

void Theme::setPlotAreaBackgroundColor(const QColor &newBackgroundColor)
{
    d->plotAreaBackgroundColor = newBackgroundColor;
}

QColor Theme::plotAreaBackgroundColor() const
{
    return d->plotAreaBackgroundColor;
}

void Theme::setPlotAreaBackgroundVisible(bool newBackgroundVisibility)
{
    d->plotAreaBackgroundVisible = newBackgroundVisibility;
}

bool Theme::isPlotAreaBackgroundVisible() const
{
    return d->plotAreaBackgroundVisible;
}

void Theme::setGridVisible(bool newGridVisibility)
{
    d->gridVisible = newGridVisibility;
}

bool Theme::isGridVisible() const
{
    return d->gridVisible;
}

void Theme::setLabelFont(const QFont &newFont)
{
    d->labelFont = newFont;
    d->axisXLabelFont = newFont;
    d->axisYLabelFont = newFont;
    d->axisZLabelFont = newFont;
}

QFont Theme::labelFont() const
{
    return d->labelFont;
}

void Theme::setLabelsVisible(bool newLabelsVisibility)
{
    d->labelsVisible = newLabelsVisibility;
}

bool Theme::labelsVisible() const
{
    return d->labelsVisible;
}

void Theme::setLabelBackgroundColor(const QColor &newLabelBackgroundColor)
{
    d->labelBackgroundColor = newLabelBackgroundColor;
}

QColor Theme::labelBackgroundColor() const
{
    return d->labelBackgroundColor;
}

void Theme::setLabelTextColor(const QColor &newLabelTextColor)
{
    d->labelTextColor = newLabelTextColor;
    d->axisX.labelTextColor = newLabelTextColor;
    d->axisY.labelTextColor = newLabelTextColor;
    d->axisZ.labelTextColor = newLabelTextColor;
    d->grid.labelTextColor = newLabelTextColor;
}

QColor Theme::labelTextColor() const
{
    return d->labelTextColor;
}

void Theme::setLabelBackgroundVisible(bool newLabelBackgroundVisibility)
{
    d->labelBackgroundVisible = newLabelBackgroundVisibility;
}

bool Theme::isLabelBackgroundVisible() const
{
    return d->labelBackgroundVisible;
}

void Theme::setLabelBorderVisible(bool newLabelBorderVisibility)
{
    d->labelBorderVisible = newLabelBorderVisibility;
}

bool Theme::isLabelBorderVisible() const
{
    return d->labelBorderVisible;
}

void Theme::setSeriesColors(const QList<QColor> &newSeriesColors)
{
    d->seriesColors = newSeriesColors;
    if (!isUserDefinedThemeId(d->theme)) {
        d->theme = UserDefined;
    }
}

QList<QColor> Theme::seriesColors() const
{
    return d->seriesColors;
}

void Theme::setBorderColors(const QList<QColor> &newBorderColors)
{
    d->borderColors = newBorderColors;
    if (!isUserDefinedThemeId(d->theme)) {
        d->theme = UserDefined;
    }
}

QList<QColor> Theme::borderColors() const
{
    return d->borderColors;
}

void Theme::setBorderWidth(qreal newBorderWidth)
{
    d->borderWidth = qMax<qreal>(0.0, newBorderWidth);
}

qreal Theme::borderWidth() const
{
    return d->borderWidth;
}

void Theme::setSeriesGradients(const QList<QLinearGradient> &newSeriesGradients)
{
    d->seriesGradients = newSeriesGradients;
    if (!isUserDefinedThemeId(d->theme)) {
        d->theme = UserDefined;
    }
}

QList<QLinearGradient> Theme::seriesGradients() const
{
    return d->seriesGradients;
}

void Theme::setBaseColors(const QList<QColor> &newBaseColors)
{
    setSeriesColors(newBaseColors);
}

QList<QColor> Theme::baseColors() const
{
    return seriesColors();
}

void Theme::setBaseGradients(const QList<QLinearGradient> &newBaseGradients)
{
    setSeriesGradients(newBaseGradients);
}

QList<QLinearGradient> Theme::baseGradients() const
{
    return seriesGradients();
}

void Theme::setSingleHighlightColor(const QColor &newSingleHighlightColor)
{
    d->singleHighlightColor = newSingleHighlightColor;
}

QColor Theme::singleHighlightColor() const
{
    return d->singleHighlightColor;
}

void Theme::setMultiHighlightColor(const QColor &newMultiHighlightColor)
{
    d->multiHighlightColor = newMultiHighlightColor;
}

QColor Theme::multiHighlightColor() const
{
    return d->multiHighlightColor;
}

void Theme::setSingleHighlightGradient(const QLinearGradient &gradient)
{
    d->singleHighlightGradient = gradient;
}

QLinearGradient Theme::singleHighlightGradient() const
{
    return d->singleHighlightGradient;
}

void Theme::setMultiHighlightGradient(const QLinearGradient &gradient)
{
    d->multiHighlightGradient = gradient;
}

QLinearGradient Theme::multiHighlightGradient() const
{
    return d->multiHighlightGradient;
}

void Theme::setAxisXLabelFont(const QFont &newAxisXLabelFont)
{
    d->axisXLabelFont = newAxisXLabelFont;
}

QFont Theme::axisXLabelFont() const
{
    return d->axisXLabelFont;
}

void Theme::setAxisYLabelFont(const QFont &newAxisYLabelFont)
{
    d->axisYLabelFont = newAxisYLabelFont;
}

QFont Theme::axisYLabelFont() const
{
    return d->axisYLabelFont;
}

void Theme::setAxisZLabelFont(const QFont &newAxisZLabelFont)
{
    d->axisZLabelFont = newAxisZLabelFont;
}

QFont Theme::axisZLabelFont() const
{
    return d->axisZLabelFont;
}

void Theme::setGridMainColor(const QColor &color)
{
    d->grid.mainColor = color;
}

QColor Theme::gridMainColor() const
{
    return d->grid.mainColor;
}

void Theme::setGridSubColor(const QColor &color)
{
    d->grid.subColor = color;
}

QColor Theme::gridSubColor() const
{
    return d->grid.subColor;
}

void Theme::setGridMainWidth(qreal width)
{
    d->grid.mainWidth = qMax<qreal>(0.0, width);
}

qreal Theme::gridMainWidth() const
{
    return d->grid.mainWidth;
}

void Theme::setGridSubWidth(qreal width)
{
    d->grid.subWidth = qMax<qreal>(0.0, width);
}

qreal Theme::gridSubWidth() const
{
    return d->grid.subWidth;
}

void Theme::setGridLabelTextColor(const QColor &color)
{
    d->grid.labelTextColor = color;
}

QColor Theme::gridLabelTextColor() const
{
    return d->grid.labelTextColor;
}

void Theme::setAxisXMainColor(const QColor &color)
{
    d->axisX.mainColor = color;
}

QColor Theme::axisXMainColor() const
{
    return d->axisX.mainColor;
}

void Theme::setAxisXSubColor(const QColor &color)
{
    d->axisX.subColor = color;
}

QColor Theme::axisXSubColor() const
{
    return d->axisX.subColor;
}

void Theme::setAxisXMainWidth(qreal width)
{
    d->axisX.mainWidth = qMax<qreal>(0.0, width);
}

qreal Theme::axisXMainWidth() const
{
    return d->axisX.mainWidth;
}

void Theme::setAxisXSubWidth(qreal width)
{
    d->axisX.subWidth = qMax<qreal>(0.0, width);
}

qreal Theme::axisXSubWidth() const
{
    return d->axisX.subWidth;
}

void Theme::setAxisXLabelTextColor(const QColor &color)
{
    d->axisX.labelTextColor = color;
}

QColor Theme::axisXLabelTextColor() const
{
    return d->axisX.labelTextColor;
}

void Theme::setAxisYMainColor(const QColor &color)
{
    d->axisY.mainColor = color;
}

QColor Theme::axisYMainColor() const
{
    return d->axisY.mainColor;
}

void Theme::setAxisYSubColor(const QColor &color)
{
    d->axisY.subColor = color;
}

QColor Theme::axisYSubColor() const
{
    return d->axisY.subColor;
}

void Theme::setAxisYMainWidth(qreal width)
{
    d->axisY.mainWidth = qMax<qreal>(0.0, width);
}

qreal Theme::axisYMainWidth() const
{
    return d->axisY.mainWidth;
}

void Theme::setAxisYSubWidth(qreal width)
{
    d->axisY.subWidth = qMax<qreal>(0.0, width);
}

qreal Theme::axisYSubWidth() const
{
    return d->axisY.subWidth;
}

void Theme::setAxisYLabelTextColor(const QColor &color)
{
    d->axisY.labelTextColor = color;
}

QColor Theme::axisYLabelTextColor() const
{
    return d->axisY.labelTextColor;
}

void Theme::setAxisZMainColor(const QColor &color)
{
    d->axisZ.mainColor = color;
}

QColor Theme::axisZMainColor() const
{
    return d->axisZ.mainColor;
}

void Theme::setAxisZSubColor(const QColor &color)
{
    d->axisZ.subColor = color;
}

QColor Theme::axisZSubColor() const
{
    return d->axisZ.subColor;
}

void Theme::setAxisZMainWidth(qreal width)
{
    d->axisZ.mainWidth = qMax<qreal>(0.0, width);
}

qreal Theme::axisZMainWidth() const
{
    return d->axisZ.mainWidth;
}

void Theme::setAxisZSubWidth(qreal width)
{
    d->axisZ.subWidth = qMax<qreal>(0.0, width);
}

qreal Theme::axisZSubWidth() const
{
    return d->axisZ.subWidth;
}

void Theme::setAxisZLabelTextColor(const QColor &color)
{
    d->axisZ.labelTextColor = color;
}

QColor Theme::axisZLabelTextColor() const
{
    return d->axisZ.labelTextColor;
}

#if !defined(QT_NO_DEBUG_STREAM)
QDebug operator<<(QDebug dbg, const KDChart::Theme &theme)
{
    dbg << "KDChart::Theme("
        << "theme=" << theme.theme()
        << "scheme=" << theme.colorScheme()
        << "style=" << theme.colorStyle()
        << "seriesColors=" << theme.seriesColors().size()
        << "backgroundVisible=" << theme.isBackgroundVisible()
        << ")";
    return dbg;
}
#endif
