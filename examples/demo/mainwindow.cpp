/****************************************************************************
**
** This file is part of the KD Chart library.
**
** SPDX-FileCopyrightText: 2001 Klarälvdalens Datakonsult AB, a KDAB Group company <info@kdab.com>
**
** SPDX-License-Identifier: MIT
**
****************************************************************************/

#include "mainwindow.h"

#include <KDChart/KDChartAbstractCoordinatePlane>
#include <KDChart/KDChartAbstractDiagram>
#include <KDChart/KDChartBarDiagram>
#include <KDChart/KDChartCartesianAxis>
#include <KDChart/KDChartCartesianCoordinatePlane>
#include <KDChart/KDChartCartesianGrid>
#include <KDChart/KDChartChart>
#include <KDChart/KDChartDataValueAttributes>
#include <KDChart/KDChartGridAttributes>
#include <KDChart/KDChartLegend>
#include <KDChart/KDChartLineDiagram>
#include <KDChart/KDChartMarkerAttributes>
#include <KDChart/KDChartPieAttributes>
#include <KDChart/KDChartPieDiagram>
#include <KDChart/KDChartPlotter>
#include <KDChart/KDChartPolarCoordinatePlane>
#include <KDChart/KDChartRulerAttributes>
#include <KDChart/KDChartTextAttributes>

#include <TableModel.h>

#include <QComboBox>
#include <QDockWidget>
#include <QFormLayout>
#include <QWidget>

#include "axissettings.h"
#include "datasetsettings.h"
#include "datavaluesettings.h"
#include "diagramsettings.h"
#include "diagramtypedialog.h"

using namespace KDChart;

namespace {
static Theme highContrastTheme()
{
    Theme theme;
    theme.setTheme(Theme::UserDefined);
    theme.setColorScheme(Theme::Light);
    theme.setBackgroundVisible(true);
    theme.setBackgroundColor(Qt::white);
    theme.setPlotAreaBackgroundVisible(true);
    theme.setPlotAreaBackgroundColor(Qt::white);
    theme.setAxisXMainColor(Qt::black);
    theme.setAxisYMainColor(Qt::black);
    theme.setAxisXMainWidth(1.8);
    theme.setAxisYMainWidth(1.8);
    theme.setAxisXLabelTextColor(Qt::black);
    theme.setAxisYLabelTextColor(Qt::black);
    theme.setGridMainColor(QColor(0x40, 0x40, 0x40));
    theme.setGridSubColor(QColor(0x80, 0x80, 0x80));
    theme.setGridMainWidth(1.2);
    theme.setGridSubWidth(1.0);
    theme.setSeriesColors(QList<QColor>()
                          << QColor(0x00, 0x5f, 0xcc) << QColor(0xd7, 0x26, 0x3d)
                          << QColor(0x2b, 0x93, 0x48) << QColor(0xf1, 0x8f, 0x01)
                          << QColor(0x6f, 0x2d, 0xbd));
    return theme;
}

static void addThemeOption(QComboBox *combo, const QString &label, const Theme &theme)
{
    combo->addItem(label, QVariant::fromValue(theme));
}
}

class MainWindow::Private : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int datasetCount READ datasetCount NOTIFY datasetCountChanged)
public:
    int datasetCount() const;
    enum ChartType
    {
        Bar,
        Line,
        Plotter,
        Polar,
        Pie
    };
    Private(MainWindow *q = nullptr);
    Chart *m_chartWin;
    CartesianCoordinatePlane *m_cartPlane;
    TableModel *m_model;
    AbstractDiagram *m_curDiagram;
    ChartType m_type = Bar;
    QHash<DiagramTypeDialog::DiagramType, QAbstractItemModel *> m_modelTable;
    MainWindow *qq;
Q_SIGNALS:
    void datasetCountChanged(int);
public Q_SLOTS:
    void changedChartType();
};

MainWindow::Private::Private(MainWindow *q)
    : m_chartWin(new Chart(q))
    , m_cartPlane(new CartesianCoordinatePlane)
    , m_model(new TableModel(q))
    , m_curDiagram(new BarDiagram(q, m_cartPlane))
    , qq(q)
{
    m_chartWin->replaceCoordinatePlane(m_cartPlane);
    m_model->loadFromCSV(":/data/barSimple.csv");
    m_cartPlane->replaceDiagram(m_curDiagram);
    m_curDiagram->setModel(m_model);
    m_modelTable[DiagramTypeDialog::Bar] = m_model;
    m_modelTable[DiagramTypeDialog::LyingBar] = m_model;
    auto *lineModel = new TableModel(q);
    lineModel->loadFromCSV(":/data/lineSimple.csv");
    m_modelTable[DiagramTypeDialog::Line] = lineModel;
    m_modelTable[DiagramTypeDialog::Plotter] = lineModel;
    auto *pieModel = new TableModel(q);
    pieModel->loadFromCSV(":/data/pieSimple.csv");
    m_modelTable[DiagramTypeDialog::Pie] = pieModel;

    auto *diagramTypeSettings = new DiagramTypeDialog(m_chartWin, qq);
    diagramTypeSettings->setDefaultModels(m_modelTable);
    auto *diagramTypeSettingsDock = new QDockWidget(tr("DiagramType"), qq);
    diagramTypeSettingsDock->setWidget(diagramTypeSettings);
    diagramTypeSettingsDock->setFloating(false);
    connect(diagramTypeSettings, &DiagramTypeDialog::diagramTypeChanged, this, &Private::changedChartType);
    q->addDockWidget(Qt::LeftDockWidgetArea, diagramTypeSettingsDock);

    auto *axisSettings = new AxisSettings(m_chartWin, qq);
    auto *axisSettingsDock = new QDockWidget(tr("AxisSettings"), qq);
    axisSettingsDock->setWidget(axisSettings);
    axisSettingsDock->setFloating(false);
    q->addDockWidget(Qt::LeftDockWidgetArea, axisSettingsDock);
    connect(diagramTypeSettings, &DiagramTypeDialog::diagramTypeChanged, axisSettings, &AxisSettings::diagramTypeChanged);

    auto *setSettings = new DatasetSettings(m_chartWin, qq);
    auto *setSettingsDock = new QDockWidget(tr("DatasetSettings"), qq);
    setSettingsDock->setWidget(setSettings);
    setSettingsDock->setFloating(false);
    q->addDockWidget(Qt::LeftDockWidgetArea, setSettingsDock);
    connect(this, &Private::datasetCountChanged, setSettings, &DatasetSettings::setDatasetCount);
    connect(diagramTypeSettings, &DiagramTypeDialog::diagramTypeChanged, setSettings, &DatasetSettings::diagramTypeChanged);
    setSettings->setDatasetCount(m_model->columnCount());

    auto *diagSettings = new DiagramSettings(m_chartWin, qq);
    auto *diagSettingsDock = new QDockWidget(tr("DiagramSettings"), qq);
    diagSettingsDock->setWidget(diagSettings);
    diagSettingsDock->setFloating(false);
    q->addDockWidget(Qt::LeftDockWidgetArea, diagSettingsDock);
    connect(diagramTypeSettings, &DiagramTypeDialog::diagramTypeChanged, diagSettings, &DiagramSettings::refreshSettings);

    auto *dataValueSettings = new DataValueSettings(m_chartWin, qq);
    auto *dataValueSettingsDock = new QDockWidget(tr("DataValueSettings"), qq);
    dataValueSettingsDock->setWidget(dataValueSettings);
    dataValueSettingsDock->setFloating(false);
    q->addDockWidget(Qt::RightDockWidgetArea, dataValueSettingsDock);
    connect(diagramTypeSettings, &DiagramTypeDialog::diagramTypeChanged, dataValueSettings, &DataValueSettings::refresh);

    auto *themeWidget = new QWidget(qq);
    auto *themeLayout = new QFormLayout(themeWidget);
    auto *themeSelector = new QComboBox(themeWidget);
    themeLayout->addRow(tr("Current theme"), themeSelector);

    addThemeOption(themeSelector, tr("Legacy (KDChart)"), Theme::fromPreset(Theme::Legacy));
    addThemeOption(themeSelector, tr("Visual Light"), Theme::fromPreset(Theme::BlueSeries, Theme::Light));
    addThemeOption(themeSelector, tr("Visual Dark"), Theme::fromPreset(Theme::BlueSeries, Theme::Dark));
    addThemeOption(themeSelector, tr("Visual High Contrast"), highContrastTheme());
    themeSelector->insertSeparator(themeSelector->count());
    addThemeOption(themeSelector, tr("Preset: Qt Green"), Theme::fromPreset(Theme::QtGreen));
    addThemeOption(themeSelector, tr("Preset: Qt Green Neon"), Theme::fromPreset(Theme::QtGreenNeon));
    addThemeOption(themeSelector, tr("Preset: Mix Series"), Theme::fromPreset(Theme::MixSeries));
    addThemeOption(themeSelector, tr("Preset: Orange Series"), Theme::fromPreset(Theme::OrangeSeries));
    addThemeOption(themeSelector, tr("Preset: Yellow Series"), Theme::fromPreset(Theme::YellowSeries));
    addThemeOption(themeSelector, tr("Preset: Blue Series"), Theme::fromPreset(Theme::BlueSeries));
    addThemeOption(themeSelector, tr("Preset: Purple Series"), Theme::fromPreset(Theme::PurpleSeries));
    addThemeOption(themeSelector, tr("Preset: Grey Series"), Theme::fromPreset(Theme::GreySeries));

    connect(themeSelector, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this, themeSelector](int index) {
        const QVariant data = themeSelector->itemData(index);
        if (!data.isValid() || !data.canConvert<Theme>()) {
            return;
        }
        m_chartWin->setTheme(qvariant_cast<Theme>(data));
    });

    auto *themeDock = new QDockWidget(tr("Theme"), qq);
    themeDock->setWidget(themeWidget);
    themeDock->setFloating(false);
    q->addDockWidget(Qt::RightDockWidgetArea, themeDock);
}

int MainWindow::Private::datasetCount() const
{
    if (m_chartWin->coordinatePlane() && m_chartWin->coordinatePlane()->diagram()) {
        const AbstractDiagram *diag = m_chartWin->coordinatePlane()->diagram();
        if (!diag->model())
            return 0;
        return diag->model()->columnCount() / diag->datasetDimension();
    }
    return 0;
}

void MainWindow::Private::changedChartType()
{
    Q_EMIT datasetCountChanged(datasetCount());
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , d(new Private(this))
{
    setCentralWidget(d->m_chartWin);
}

MainWindow::~MainWindow()
{
    delete d;
}

#include "mainwindow.moc"
