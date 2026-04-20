#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QInputDialog>
#include <QFileDialog>
#include <QMessageBox>
#include <QtConcurrent>
#include <chrono>

#include "dto/JobConverter.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow) {

    ui->setupUi(this);

    connect(ui->createBtn, &QPushButton::clicked, this, &MainWindow::onCreate);
    connect(ui->deleteBtn, &QPushButton::clicked, this, &MainWindow::onDelete);
    connect(ui->runBtn, &QPushButton::clicked, this, &MainWindow::onRun);
    connect(ui->restoreBtn, &QPushButton::clicked, this, &MainWindow::onRestore);

    timer.start(10000);
    connect(&timer, &QTimer::timeout, this, &MainWindow::onTimer);

    loadJobs();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::loadJobs() {
    auto& jobs = facade.getJobs();

    ui->jobTable->setRowCount(jobs.size());
    ui->jobTable->setColumnCount(3);
    ui->jobTable->setHorizontalHeaderLabels({"ID", "Name", "Enabled"});

    for (int i = 0; i < jobs.size(); i++) {
        auto dto = JobConverter::toDTO(jobs[i]);

        ui->jobTable->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(dto.id)));
        ui->jobTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(dto.name)));
        ui->jobTable->setItem(i, 2, new QTableWidgetItem(dto.enabled ? "Yes" : "No"));
    }
}

void MainWindow::onCreate() {
    QString name = QInputDialog::getText(this, "Name", "Enter job name:");
    if (name.isEmpty()) return;

    QString source = QFileDialog::getExistingDirectory(this, "Select source");
    QString target = QFileDialog::getExistingDirectory(this, "Select target");

    BackupJobDTO dto;
    dto.id = std::to_string(rand());
    dto.name = name.toStdString();
    dto.source = source.toStdString();
    dto.target = target.toStdString();
    dto.enabled = true;

    auto job = JobConverter::fromDTO(dto);
    facade.createJob(job);

    loadJobs();
}

void MainWindow::onDelete() {
    int row = ui->jobTable->currentRow();
    if (row < 0) return;

    auto id = ui->jobTable->item(row, 0)->text().toStdString();
    facade.deleteJob(id);

    loadJobs();
}

void MainWindow::onRun() {
    int row = ui->jobTable->currentRow();
    if (row < 0) return;

    auto id = ui->jobTable->item(row, 0)->text().toStdString();

    QtConcurrent::run([=]() {
        try {
            facade.runBackup(id);
            QMetaObject::invokeMethod(this, [=]() {
                QMessageBox::information(this, "Success", "Backup completed");
            });
        } catch (...) {
            QMetaObject::invokeMethod(this, [=]() {
                QMessageBox::critical(this, "Error", "Backup failed");
            });
        }
    });
}

void MainWindow::onRestore() {
    int row = ui->jobTable->currentRow();
    if (row < 0) return;

    auto id = ui->jobTable->item(row, 0)->text().toStdString();

    QString point = QInputDialog::getText(this, "Restore", "Enter restore point ID:");

    QtConcurrent::run([=]() {
        try {
            facade.restore(id, point.toStdString());
            QMetaObject::invokeMethod(this, [=]() {
                QMessageBox::information(this, "Success", "Restore completed");
            });
        } catch (...) {
            QMetaObject::invokeMethod(this, [=]() {
                QMessageBox::critical(this, "Error", "Restore failed");
            });
        }
    });
}

void MainWindow::onTimer() {
    auto& jobs = facade.getJobs();

    for (auto& job : jobs) {
        if (job.getSchedule().shouldRun(std::chrono::system_clock::now())) {
            QtConcurrent::run([=]() mutable {
                facade.runBackup(job.getId());
            });
        }
    }
}
