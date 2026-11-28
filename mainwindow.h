#pragma once
#include <QMainWindow>

class QLineEdit;
class QPushButton;
class QwtPlot;
class QwtPlotCurve;
class QwtPlotBarChart;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onPlotClicked();

private:
    QLineEdit       *m_editN     = nullptr;
    QLineEdit       *m_editP     = nullptr;
    QPushButton     *m_button    = nullptr;
    QwtPlot         *m_plot      = nullptr;
    QwtPlotCurve    *m_curve     = nullptr;
};
