#ifndef DATEBAR_H
#define DATEBAR_H

#include <QDate>
#include <QWidget>

class QDateEdit;
class QPushButton;

class DateBar : public QWidget
{
    Q_OBJECT

public:
    explicit DateBar(QWidget *parent = nullptr);

    QDate date() const;

signals:
    void dateChanged(const QDate &date);

private:
    QDateEdit *m_dateEdit;
    QPushButton *m_todayButton;
};

#endif // DATEBAR_H
