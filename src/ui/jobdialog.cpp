#include "ui/jobdialog.h"
#include "ui_JobDialog.h"

#include <QFileDialog>

JobDialog::JobDialog(QWidget* parent)
    : QDialog(parent), ui(new Ui::JobDialog), editingId("") {  // Инициализация

    ui->setupUi(this);

    connect(ui->sourceBtn, &QPushButton::clicked, this, [=]() {
        ui->sourceEdit->setText(QFileDialog::getExistingDirectory());
    });

    connect(ui->targetBtn, &QPushButton::clicked, this, [=]() {
        ui->targetEdit->setText(QFileDialog::getExistingDirectory());
    });

    connect(ui->okBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

JobDialog::JobDialog(const BackupJob& job, QWidget* parent)
    : JobDialog(parent) {
    editingId = job.getId();  // Сохраняем ID
    loadFromJob(job);
}

JobDialog::~JobDialog() {
    delete ui;
}

int JobDialog::convertToSeconds(int value, QString type) const {
    if (type == "Минуты") return value * 60;
    if (type == "Часы") return value * 3600;
    if (type == "Дни") return value * 86400;
    return value;
}

void JobDialog::loadFromJob(const BackupJob& job) {
    ui->nameEdit->setText(QString::fromStdString(job.getName()));
    ui->sourceEdit->setText(QString::fromStdString(job.getSource().string()));
    ui->targetEdit->setText(QString::fromStdString(job.getTarget().string()));

    int sec = job.getSchedule().getInterval();

    if (sec % 86400 == 0) {
        ui->intervalSpin->setValue(sec / 86400);
        ui->intervalType->setCurrentText("Дни");
    } else if (sec % 3600 == 0) {
        ui->intervalSpin->setValue(sec / 3600);
        ui->intervalType->setCurrentText("Часы");
    } else {
        ui->intervalSpin->setValue(sec / 60);
        ui->intervalType->setCurrentText("Минуты");
    }

    ui->enabledCheck->setChecked(job.isEnabled());  // Загружаем статус

    auto& r = job.getRetention();
    ui->maxSizeSpin->setValue(r.getMaxStorageSize());
    ui->maxDaysSpin->setValue(r.getMaxDays());
}

BackupJob JobDialog::getJob() const {
    // Если редактируем - используем старый ID, иначе создаём новый
    std::string id = editingId.empty() ? std::to_string(std::time(nullptr)) : editingId;

    Schedule schedule(
        convertToSeconds(ui->intervalSpin->value(),
                         ui->intervalType->currentText()),
        ui->enabledCheck->isChecked()  // Передаём статус из чекбокса
        );

    RetentionPolicy retention;
    retention.changeStorageSize(ui->maxSizeSpin->value());
    retention.changeMaxDays(ui->maxDaysSpin->value());

    return BackupJob(
        id,
        ui->nameEdit->text().toStdString(),
        ui->sourceEdit->text().toStdString(),
        ui->targetEdit->text().toStdString(),
        schedule,
        retention
        );
}
