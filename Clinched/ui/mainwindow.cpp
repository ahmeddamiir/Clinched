#include "mainwindow.h"
#include "datamanager.h"
#include "diettab.h"
#include "workoutstab.h"
#include "profiledialog.h"

#include <QAction>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QTabWidget>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Clinched");
    resize(800, 600);

    m_data = new DataManager(this);

    createTabs();
    createMenus();

    if (!m_data->hasProfile())
        QTimer::singleShot(0, this, &MainWindow::showProfile);
}

void MainWindow::createTabs()
{
    m_tabs = new QTabWidget(this);

    // Temporary pages: each is just a centered label for now
    auto *dashboardPage = new QLabel("Dashboard page");
    dashboardPage->setAlignment(Qt::AlignCenter);

    m_tabs->addTab(dashboardPage, "Dashboard");
    m_tabs->addTab(new DietTab(m_data), "Diet");
    m_tabs->addTab(new WorkoutsTab(m_data), "Workouts");

    setCentralWidget(m_tabs);
}

void MainWindow::createMenus()
{
    // One QAction = one command (text + shortcut + what it does)
    auto *profileAction = new QAction("&Profile...", this);
    profileAction->setShortcut(QKeySequence("Ctrl+P"));
    connect(profileAction, &QAction::triggered, this, &MainWindow::showProfile);

    auto *quitAction = new QAction("&Quit", this);
    quitAction->setShortcut(QKeySequence("Ctrl+Q"));
    connect(quitAction, &QAction::triggered, this, &QWidget::close);

    QMenu *fileMenu = menuBar()->addMenu("&File");
    fileMenu->addAction(profileAction);
    fileMenu->addSeparator();
    fileMenu->addAction(quitAction);
}

void MainWindow::showProfile()
{
    const Profile current = m_data->profile();
    ProfileDialog dialog(current, this);

    if (dialog.exec() == QDialog::Accepted)
        m_data->saveProfile(dialog.profile());
}