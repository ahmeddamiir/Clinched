#include "datebar.h"

#include <QDateEdit>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

DateBar::DateBar(QWidget *parent)
    : QWidget{parent}
{
    m_dateEdit = new QDateEdit(QDate::currentDate());
    m_dateEdit->setCalendarPopup(true);
    m_dateEdit->setMaximumDate(QDate::currentDate());
    m_dateEdit->setDisplayFormat("dd-MM-yyyy");

    m_todayButton = new QPushButton("Today");

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0); // بيشيل الهوامش الزيادة عشان يمشي مع محاذاة التاب
    layout->addWidget(new QLabel("Date:"));
    layout->addWidget(m_dateEdit);
    layout->addWidget(m_todayButton);
    layout->addStretch();

    // زرار Today بيرجع التاريخ للنهاردة
    connect(m_todayButton, &QPushButton::clicked, this, [this]() {
        m_dateEdit->setDate(QDate::currentDate());
    });

    // Signal Forwarding: أي تغيير جوه QDateEdit بيطلع بره كإشارة من DateBar نفسه
    connect(m_dateEdit, &QDateEdit::dateChanged, this, &DateBar::dateChanged);
}

QDate DateBar::date() const
{
    return m_dateEdit->date();
}