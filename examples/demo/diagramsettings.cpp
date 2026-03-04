/****************************************************************************
**
** This file is part of the KD Chart library.
**
** SPDX-FileCopyrightText: 2001 Klarälvdalens Datakonsult AB, a KDAB Group company <info@kdab.com>
**
** SPDX-License-Identifier: MIT
**
****************************************************************************/

#include "diagramsettings.h"
#include "ui_diagramsettings.h"

#include "gradientdialog.h"

#include <QColorDialog>
#include <QFileDialog>
#include <QSignalBlocker>
#include <QStyleFactory>

#include <KDChart/KDChartThreeDBarAttributes>
#include <KDChart/KDChartThreeDLineAttributes>
#include <KDChart/KDChartThreeDPieAttributes>

#include <KDChart/KDChartBarDiagram>
#include <KDChart/KDChartCartesianCoordinatePlane>
#include <KDChart/KDChartChart>
#include <KDChart/KDChartLineDiagram>
#include <KDChart/KDChartPieDiagram>
#include <QEasingCurve>

#include <KDChart/KDChartBackgroundAttributes>

using namespace KDChart;

class DiagramSettings::Private : public QObject
{
    Q_OBJECT
public:
    Private(Chart *chart = nullptr, DiagramSettings *q = nullptr);
    ~Private() override;
    void init();
    void setThreeDData(const AbstractThreeDAttributes &attr);

    Chart *m_chart;
    Ui::DiagramSettings *ui;
    DiagramSettings *qq;
public Q_SLOTS:
    void changeThreeD();
    void changeBackgroundColor();
    void changeBackgroundVisibility();
    void changeAutoGradient();
    void changeAnimation();
    void updateAnimationUiState();
};

DiagramSettings::Private::Private(Chart *chart, DiagramSettings *q)
    : QObject(q)
    , m_chart(chart)
    , ui(new Ui::DiagramSettings)
    , qq(q)
{
}

DiagramSettings::Private::~Private()
{
}

void DiagramSettings::Private::changeAutoGradient()
{
    changeThreeD();
}

void DiagramSettings::Private::updateAnimationUiState()
{
    const bool enabled = ui->animationEnabled->checkState() == Qt::Checked;
    ui->seriesAnimation->setEnabled(enabled);
    ui->animationDurationLabel->setEnabled(enabled);
    ui->animationDuration->setEnabled(enabled);
    ui->animationEasingLabel->setEnabled(enabled);
    ui->animationEasing->setEnabled(enabled);
}

void DiagramSettings::Private::changeAnimation()
{
    if (!m_chart) {
        return;
    }

    updateAnimationUiState();

    Chart::AnimationOptions options = Chart::NoAnimation;
    if (ui->animationEnabled->checkState() == Qt::Checked) {
        if (ui->seriesAnimation->checkState() == Qt::Checked) {
            options |= Chart::SeriesAnimations;
        }
    }

    m_chart->setAnimationOptions(options);
    m_chart->setAnimationDuration(ui->animationDuration->value());

    const QEasingCurve::Type easingType =
        static_cast<QEasingCurve::Type>(ui->animationEasing->currentData().toInt());
    m_chart->setAnimationEasingCurve(QEasingCurve(easingType));

    if (options != Chart::NoAnimation) {
        m_chart->replayAnimation(true);
    } else {
        m_chart->update();
    }
}

void DiagramSettings::Private::changeThreeD()
{
    if (m_chart && m_chart->coordinatePlane() && m_chart->coordinatePlane()->diagram()) {
        auto *bars = qobject_cast<BarDiagram *>(m_chart->coordinatePlane()->diagram());
        auto *lines = qobject_cast<LineDiagram *>(m_chart->coordinatePlane()->diagram());
        auto *pie = qobject_cast<PieDiagram *>(m_chart->coordinatePlane()->diagram());
        if (bars) {
            ThreeDBarAttributes td(bars->threeDBarAttributes());
            td.setEnabled(ui->threeDSelector->checkState() == Qt::Checked);
            td.setUseShadowColors(true);
            td.setDepth(ui->barHeightInput->value());
            td.setThreeDBrushEnabled(ui->autoGradient->checkState() == Qt::Checked);
            bars->setThreeDBarAttributes(td);
            m_chart->update();
        } else if (lines) {
            ThreeDLineAttributes td(lines->threeDLineAttributes());
            td.setEnabled(ui->threeDSelector->checkState() == Qt::Checked);
            td.setDepth(ui->barHeightInput->value());
            td.setThreeDBrushEnabled(ui->autoGradient->checkState() == Qt::Checked);
            lines->setThreeDLineAttributes(td);
            m_chart->update();
        } else if (pie) {
            ThreeDPieAttributes td(pie->threeDPieAttributes());
            td.setEnabled(ui->threeDSelector->checkState() == Qt::Checked);
            td.setDepth(ui->barHeightInput->value());
            td.setThreeDBrushEnabled(ui->autoGradient->checkState() == Qt::Checked);
            pie->setThreeDPieAttributes(td);
            m_chart->update();
        }
    }
}
void DiagramSettings::Private::changeBackgroundColor()
{
    if (m_chart && m_chart->coordinatePlane() && m_chart->coordinatePlane()->diagram()) {
        BackgroundAttributes bat = m_chart->coordinatePlane()->backgroundAttributes();
        bat.setVisible(true);
        ui->visibleBtn->setChecked(true);

        if (ui->color->isChecked()) {

            QBrush setBrush = bat.brush();
            const QColor color = QColorDialog::getColor(setBrush.color(), qq, tr("Choose new color"));
            if (!color.isValid())
                return;
            bat.setBrush(color);
            QPalette palette = ui->diagramBackground->palette();
            palette.setBrush(QPalette::Button, color);
            ui->diagramBackground->setPalette(palette);
        } else if (ui->textureBtn->isChecked()) {
            // QBrush setBrush = m_chart->coordinatePlane()->diagram()->brush( index );
            QImage texture;

            const QString filename = QFileDialog::getOpenFileName(qq, tr("Choose Texture"), QString(), tr("Images (*.png *.xpm *.jpg)"));
            if (filename.isEmpty())
                return;
            texture = QImage(filename);
            bat.setBrush(texture);
            QPalette palette = ui->diagramBackground->palette();
            palette.setBrush(QPalette::Button, QBrush(texture));
            ui->diagramBackground->setPalette(palette);
        } else {
            QBrush setBrush = bat.brush();
            QGradient grad;
            QLinearGradient lGrad;
            lGrad.setColorAt(0, Qt::black);
            lGrad.setColorAt(1, setBrush.color());
            grad = lGrad;

            if (setBrush.gradient())
                grad = *setBrush.gradient();
            const QGradient &color = GradientDialog::getGradient(grad, qq, tr("Choose new color"));
            bat.setBrush(color);
            QPalette palette = ui->diagramBackground->palette();
            palette.setBrush(QPalette::Button, QBrush(color));
            ui->diagramBackground->setPalette(palette);
        }
        bat.setVisible(true);
        m_chart->coordinatePlane()->setBackgroundAttributes(bat);
        qq->update();
    }
}

void DiagramSettings::Private::changeBackgroundVisibility()
{
    if (m_chart && m_chart->coordinatePlane() && m_chart->coordinatePlane()->diagram()) {
        BackgroundAttributes bat = m_chart->coordinatePlane()->backgroundAttributes();
        bat.setVisible(ui->visibleBtn->checkState() == Qt::Checked);
        m_chart->coordinatePlane()->setBackgroundAttributes(bat);
        m_chart->update();
    }
}

void DiagramSettings::Private::init()
{
    ui->setupUi(qq);
#ifdef Q_OS_LINUX
    ui->diagramBackground->setStyle(QStyleFactory::create(QStringLiteral("cleanlooks")));
#endif
    ui->animationEasing->addItem(QObject::tr("Out Cubic"), QEasingCurve::OutCubic);
    ui->animationEasing->addItem(QObject::tr("In Out Cubic"), QEasingCurve::InOutCubic);
    ui->animationEasing->addItem(QObject::tr("Out Quad"), QEasingCurve::OutQuad);
    ui->animationEasing->addItem(QObject::tr("In Out Quad"), QEasingCurve::InOutQuad);
    ui->animationEasing->addItem(QObject::tr("Out Quart"), QEasingCurve::OutQuart);
    ui->animationEasing->addItem(QObject::tr("In Out Quart"), QEasingCurve::InOutQuart);
    ui->animationEasing->addItem(QObject::tr("Out Back"), QEasingCurve::OutBack);
    ui->animationEasing->addItem(QObject::tr("Linear"), QEasingCurve::Linear);

    connect(ui->threeDSelector, &QCheckBox::toggled, this, &Private::changeThreeD);
    connect(ui->diagramBackground, &QPushButton::clicked, this, &Private::changeBackgroundColor);
    connect(ui->visibleBtn, &QCheckBox::toggled, this, &Private::changeBackgroundVisibility);
    connect(ui->barHeightInput, QOverload<int>::of(&QSpinBox::valueChanged), this, &Private::changeThreeD);
    connect(ui->autoGradient, &QCheckBox::toggled, this, &Private::changeAutoGradient);
    connect(ui->animationEnabled, &QCheckBox::toggled, this, &Private::changeAnimation);
    connect(ui->seriesAnimation, &QCheckBox::toggled, this, &Private::changeAnimation);
    connect(ui->animationDuration, QOverload<int>::of(&QSpinBox::valueChanged), this, &Private::changeAnimation);
    connect(ui->animationEasing, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &Private::changeAnimation);

    qq->refreshSettings();
}

void DiagramSettings::Private::setThreeDData(const AbstractThreeDAttributes &attr)
{
    ui->threeDSelector->setCheckState(attr.isEnabled() ? Qt::Checked : Qt::Unchecked);
    ui->autoGradient->setCheckState(attr.isThreeDBrushEnabled() ? Qt::Checked : Qt::Unchecked);
    ui->barHeightInput->setValue(attr.depth());
}

DiagramSettings::DiagramSettings(Chart *chart, QWidget *parent)
    : QWidget(parent)
    , d(new Private(chart, this))
{
    d->init();
}

DiagramSettings::~DiagramSettings()
{
    delete d;
}

void DiagramSettings::refreshSettings()
{
    if (d->m_chart && d->m_chart->coordinatePlane() && d->m_chart->coordinatePlane()->diagram()) {
        const QSignalBlocker animationEnabledBlocker(d->ui->animationEnabled);
        const QSignalBlocker seriesAnimationBlocker(d->ui->seriesAnimation);
        const QSignalBlocker animationDurationBlocker(d->ui->animationDuration);
        const QSignalBlocker animationEasingBlocker(d->ui->animationEasing);

        auto *bars = qobject_cast<BarDiagram *>(d->m_chart->coordinatePlane()->diagram());
        auto *lines = qobject_cast<LineDiagram *>(d->m_chart->coordinatePlane()->diagram());
        auto *pie = qobject_cast<PieDiagram *>(d->m_chart->coordinatePlane()->diagram());

        if (bars) {
            const AbstractThreeDAttributes &td = bars->threeDBarAttributes();
            d->setThreeDData(td);
        } else if (lines) {
            const AbstractThreeDAttributes &td = lines->threeDLineAttributes();
            d->setThreeDData(td);
        } else if (pie) {
            const AbstractThreeDAttributes &td = pie->threeDPieAttributes();
            d->setThreeDData(td);
        }
        BackgroundAttributes bat = d->m_chart->coordinatePlane()->backgroundAttributes();
        QBrush setBrush = bat.brush();
        QPalette palette = d->ui->diagramBackground->palette();
        if (bat.isVisible())
            palette.setBrush(QPalette::Button, setBrush);
        else
            palette.setBrush(QPalette::Button, this->palette().brush(QPalette::Button));
        d->ui->diagramBackground->setPalette(palette);

        const Chart::AnimationOptions options = d->m_chart->animationOptions();
        d->ui->animationEnabled->setCheckState(options == Chart::NoAnimation ? Qt::Unchecked : Qt::Checked);
        d->ui->seriesAnimation->setCheckState(options.testFlag(Chart::SeriesAnimations) ? Qt::Checked : Qt::Unchecked);
        d->ui->animationDuration->setValue(d->m_chart->animationDuration());

        const QEasingCurve::Type easingType = d->m_chart->animationEasingCurve().type();
        int easingIndex = d->ui->animationEasing->findData(easingType);
        if (easingIndex < 0) {
            easingIndex = d->ui->animationEasing->findData(QEasingCurve::OutCubic);
        }
        if (easingIndex >= 0) {
            d->ui->animationEasing->setCurrentIndex(easingIndex);
        }
        d->updateAnimationUiState();
    }
}

#include "diagramsettings.moc"
