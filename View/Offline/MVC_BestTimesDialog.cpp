#include "MVC_BestTimesDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLineEdit>
#include <QRegularExpression>
#include <QShowEvent>
#include <QPainter>
#include <QPaintEvent>

static QString formatTime(int seconds)
{
    int min = seconds / 60;
    int sec = seconds % 60;
    return QString("%1 min %2 second").arg(min).arg(sec);
}

static int parseTime(const QString &text)
{
    static const QRegularExpression re(
        R"(^\s*(\d+)\s+min\s+(\d+)\s+seconds\s*$)",
        QRegularExpression::CaseInsensitiveOption);

    const QRegularExpressionMatch match = re.match(text);
    if (!match.hasMatch())
        return 0;

    return match.captured(1).toInt() * 60 + match.captured(2).toInt();
}

static void parseMinefield(const QString &text, int &outSize, int &outMines)
{
    const QRegularExpression re(
        R"((\d+)\s*x\s*\d+\s*-\s*(\d+))",
        QRegularExpression::CaseInsensitiveOption);

    const QRegularExpressionMatch match = re.match(text);
    if (!match.hasMatch()) {
        outSize = 0;
        outMines = 0;
        return;
    }

    outSize = match.captured(1).toInt();
    outMines = match.captured(2).toInt();
}

MVC_BestTimesDialog::MVC_BestTimesDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setModal(true);
    resize(520, 360);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(12);

    // Title
    m_title = new QLabel("Best Times", this);
    m_title->setAlignment(Qt::AlignCenter);
    m_title->setStyleSheet(
        "color: #333333; font-size: 18px; font-weight: bold; background: transparent;");
    mainLayout->addWidget(m_title);

    // Table
    m_table = new QTableWidget(this);
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels({"Rank", "Time", "Minefield", "Player"});
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->verticalHeader()->setVisible(false);
    m_table->setSelectionMode(QAbstractItemView::NoSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setStyleSheet(
        "QTableWidget { border: 1px solid #cccccc; border-radius: 4px; background: #ffffff; }"
        "QHeaderView::section { background: #f5f5f5; color: #333333; font-weight: bold;"
        "  border: none; border-bottom: 1px solid #cccccc; padding: 6px; }");
    mainLayout->addWidget(m_table, 1);

    // Bottom button
    auto *bottomLayout = new QHBoxLayout;
    bottomLayout->addStretch();

    m_actionButton = new QPushButton("Exit", this);
    m_actionButton->setFixedSize(100, 36);
    m_actionButton->setCursor(Qt::PointingHandCursor);
    m_actionButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #333333; color: #ffffff;"
        "  border: none; border-radius: 8px;"
        "  font-size: 14px; font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #444444; }"
        "QPushButton:pressed { background-color: #222222; }");
    bottomLayout->addWidget(m_actionButton);
    mainLayout->addLayout(bottomLayout);

    connect(m_actionButton, &QPushButton::clicked, this, &MVC_BestTimesDialog::onDoneClicked);
}

void MVC_BestTimesDialog::showBestTimes(const std::vector<BestTimeEntry> times)
{
    m_title->setText("Best Times");
    m_table->setRowCount(0);

    for (size_t i = 0; i < times.size(); ++i) {
        const auto &t = times[i];
        const int row = m_table->rowCount();
        m_table->insertRow(row);

        auto *rankItem = new QTableWidgetItem(QString::number(row + 1));
        auto *timeItem = new QTableWidgetItem(formatTime(t.seconds));
        auto *mineItem = new QTableWidgetItem(QString::fromStdString(t.minefieldText()));
        auto *playItem = new QTableWidgetItem(QString::fromStdString(t.playerName));

        for (auto *item : {rankItem, timeItem, mineItem, playItem})
            item->setTextAlignment(Qt::AlignCenter);

        m_table->setItem(row, 0, rankItem);
        m_table->setItem(row, 1, timeItem);
        m_table->setItem(row, 2, mineItem);
        m_table->setItem(row, 3, playItem);
    }

    m_mode = Mode::View;
    m_entryRow = -1;
    updateUiForMode();
}

void MVC_BestTimesDialog::enterWinMode(const BestTimeEntry entry)
{
    m_title->setText("Congratulations!");
    m_mode = Mode::Entry;

    const int row = m_table->rowCount();
    m_entryRow = row;
    m_table->insertRow(row);

    auto *rankItem = new QTableWidgetItem(QString::number(row + 1));
    auto *timeItem = new QTableWidgetItem(formatTime(entry.seconds));
    auto *mineItem = new QTableWidgetItem(QString::fromStdString(entry.minefieldText()));

    for (auto *item : {rankItem, timeItem, mineItem})
        item->setTextAlignment(Qt::AlignCenter);

    auto *playerEdit = new QLineEdit(this);
    playerEdit->setPlaceholderText("Enter your name");
    playerEdit->setMaxLength(16);
    playerEdit->setStyleSheet(
        "QLineEdit { border: 1.5px solid #999999; border-radius: 4px; padding: 4px; }");

    m_table->setItem(row, 0, rankItem);
    m_table->setItem(row, 1, timeItem);
    m_table->setItem(row, 2, mineItem);
    m_table->setCellWidget(row, 3, playerEdit);

    m_table->scrollToBottom();
    playerEdit->setFocus();
    updateUiForMode();
}

void MVC_BestTimesDialog::updateUiForMode()
{
    m_actionButton->setText(m_mode == Mode::Entry ? "Done" : "Exit");
}

void MVC_BestTimesDialog::onDoneClicked()
{
    if (m_mode == Mode::View) {
        reject();
        return;
    }

    auto *editor = qobject_cast<QLineEdit*>(m_table->cellWidget(m_entryRow, 3));
    if (!editor)
        return;

    const std::string playerName = editor->text().trimmed().toStdString();
    if (playerName.empty())
        return;

    BestTimeEntry entry;
    entry.seconds = parseTime(m_table->item(m_entryRow, 1)->text());
    parseMinefield(m_table->item(m_entryRow, 2)->text(), entry.size, entry.mines);
    entry.playerName = playerName;

    emit entryConfirmed(entry);
    accept();
}

void MVC_BestTimesDialog::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    centerOnParent();
}

void MVC_BestTimesDialog::centerOnParent()
{
    QWidget *anchor = parentWidget();
    if (anchor)
        anchor = anchor->window();
    if (!anchor)
        return;

    const QRect anchorRect = anchor->geometry();
    move(anchorRect.center().x() - width() / 2,
         anchorRect.center().y() - height() / 2);
}

void MVC_BestTimesDialog::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Shadow
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0, 0, 0, 30));
    painter.drawRoundedRect(rect().adjusted(4, 4, 0, 0), 12, 12);

    // Background
    painter.setBrush(QColor("#ffffff"));
    painter.setPen(QPen(QColor("#cccccc"), 1));
    painter.drawRoundedRect(rect().adjusted(0, 0, -4, -4), 12, 12);
}
