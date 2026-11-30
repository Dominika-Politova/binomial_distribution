#include "mainwindow.h"
#include "binom_dist.hpp"

#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QIntValidator>
#include <QDoubleValidator>
#include <QMessageBox>
#include <QVector>
#include <QLocale>

#include <qwt_plot.h>
#include <qwt_plot_curve.h>
#include <qwt_plot_grid.h>
#include <qwt_plot_magnifier.h>
#include <qwt_plot_panner.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    auto *central = new QWidget(this);
    setCentralWidget(central);

    m_editN = new QLineEdit("100", central);
    m_editN->setValidator(new QIntValidator(1, 1000000, m_editN));

    m_editP = new QLineEdit("0.5", central);
    m_editP->setLocale(QLocale(QLocale::English, QLocale::UnitedStates)); // добавил локаль для того чтобы нормально воспринимал редакцию с точкой
    auto *pVal = new QDoubleValidator(0.0, 1.0, 6, m_editP);
    pVal->setNotation(QDoubleValidator::StandardNotation);
    pVal->setLocale(QLocale(QLocale::English, QLocale::UnitedStates)); // добавил локаль для того чтобы нормально воспринимал редакцию с точкой
    m_editP->setValidator(pVal);

    m_button = new QPushButton("Построить", central);

    m_plot = new QwtPlot(central);
    m_plot->setTitle("Биномиальное распределение");
    m_plot->setAxisTitle(QwtPlot::xBottom, "n");
    m_plot->setAxisTitle(QwtPlot::yLeft,   "P(X = n)");

    auto *grid = new QwtPlotGrid();
    grid->enableXMin(true);
    grid->enableYMin(true);
    grid->attach(m_plot);

    m_curve = new QwtPlotCurve("PMF");
    m_curve->setPen(QPen(Qt::blue, 2));
    m_curve->setStyle(QwtPlotCurve::Lines);   // или ::Steps для дискретного
    m_curve->setCurveAttribute(QwtPlotCurve::Fitted, true);
    m_curve->attach(m_plot);

    auto *form = new QFormLayout();
    form->addRow("N:", m_editN);
    form->addRow("p:", m_editP);

    auto *layout = new QVBoxLayout(central);
    layout->addLayout(form);
    layout->addWidget(m_button);
    layout->addWidget(m_plot, 1);

    auto *magnifier = new QwtPlotMagnifier(m_plot->canvas());
    magnifier->setMouseButton(Qt::MiddleButton); // поправил название кнопки (возможно рассинхрон версий qt)

    auto *m_panner = new QwtPlotPanner(m_plot->canvas());
    m_panner->setMouseButton(Qt::RightButton);

    connect(m_button, &QPushButton::clicked,
            this, &MainWindow::onPlotClicked);
}

MainWindow::~MainWindow() = default;

void MainWindow::onPlotClicked()
{
    bool okN = false, okP = false;
    const int    N = m_editN->text().toInt(&okN);
    const double p = m_editP->text().toDouble(&okP);

    if (!okN || !okP) {
        QMessageBox::warning(this, "Ошибка ввода",
                             "Проверьте значения N и p");
        return;
    }

    try {
        binom_dist_calculation calc(N, p);
        const std::vector<double> dist = calc.binomial_distribution();

        QVector<double> x(dist.size());
        QVector<double> y(dist.size());
        for (int i = 0; i < dist.size(); ++i) {
            x[i] = i;
            y[i] = dist[i];
        }

        m_curve->setSamples(x, y);
        m_plot->replot();
    }
    catch (const std::exception &e) {
        QMessageBox::critical(this, "Ошибка расчёта",
                              QString::fromUtf8(e.what()));
    }
}
