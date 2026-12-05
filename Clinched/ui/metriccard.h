#ifndef METRICCARD_H
#define METRICCARD_H

#include <QFrame>

class QLabel;

class MetricCard : public QFrame
{
    Q_OBJECT

public:
    explicit MetricCard(const QString &title, QWidget *parent = nullptr);

    void setValue(const QString &text);
    void setNote(const QString &text);
    void setOverTarget(bool isOver);

private:
    QLabel *m_valueLabel;
    QLabel *m_noteLabel;
};

#endif // METRICCARD_H