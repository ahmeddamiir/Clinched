#include "metriccard.h"

#include <QLabel>
#include <QVBoxLayout>

MetricCard::MetricCard(const QString &title, QWidget *parent)
    : QFrame{parent}
{
    // Frame border around the card
    setFrameShape(QFrame::StyledPanel);

    // 1. Small gray title (no member pointer needed since it never changes)
    auto *titleLabel = new QLabel(title);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(qMax(8, titleFont.pointSize() - 1));
    titleLabel->setFont(titleFont);
    titleLabel->setStyleSheet("color: gray;");

    // 2. Large bold main value
    m_valueLabel = new QLabel("—");
    QFont valueFont = m_valueLabel->font();
    valueFont.setPointSize(22);
    valueFont.setBold(true);
    m_valueLabel->setFont(valueFont);

    // 3. Small gray note underneath
    m_noteLabel = new QLabel;
    QFont noteFont = m_noteLabel->font();
    noteFont.setPointSize(qMax(8, noteFont.pointSize() - 1));
    m_noteLabel->setFont(noteFont);
    m_noteLabel->setStyleSheet("color: gray;");

    // Vertical layout inside the card
    auto *layout = new QVBoxLayout(this);
    layout->addWidget(titleLabel);
    layout->addWidget(m_valueLabel);
    layout->addWidget(m_noteLabel);
}

void MetricCard::setValue(const QString &text)
{
    m_valueLabel->setText(text);
}

void MetricCard::setNote(const QString &text)
{
    m_noteLabel->setText(text);
}

void MetricCard::setOverTarget(bool isOver)
{
    if (isOver) {
        // لو أوفر تارجت: نخلي خلفية الكارت حمرا فاتحة، والإطار أحمر، والنصوص حمرا
        this->setStyleSheet(
            "MetricCard {"
            "  background-color: #4a1c1c;" // أحمر فاتح جداً للخلفية
            "  border: 2px solid #f44336;" // إطار أحمر
            "  border-radius: 4px;"
            "}"
            "QLabel { color: #ff8a80; }" // كل النصوص جوه الكارت تبقى أحمر غامق
        );
    } else {
        // لو عادي: نمسح الـ StyleSheet عشان يرجع للشكل الافتراضي (Dark Theme)
        this->setStyleSheet("");
    }
}