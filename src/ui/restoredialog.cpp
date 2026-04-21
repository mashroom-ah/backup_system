#include "ui/restoredialog.h"
#include "ui_RestoreDialog.h"

RestoreDialog::RestoreDialog(const BackupJob& job, QWidget* parent)
    : QDialog(parent), ui(new Ui::RestoreDialog) {

    ui->setupUi(this);

    for (const auto& p : job.getRestorePoints()) {

        QString text = QString::fromStdString(p.getFormattedTime());

        QListWidgetItem* item = new QListWidgetItem(text);

        item->setData(Qt::UserRole, QString::fromStdString(p.getId()));

        ui->listWidget->addItem(item);
    }

    connect(ui->okBtn, &QPushButton::clicked, this, &QDialog::accept);
}

RestoreDialog::~RestoreDialog() {
    delete ui;
}

std::string RestoreDialog::getSelectedPointId() const {

    auto item = ui->listWidget->currentItem();
    if (!item) return "";

    return item->data(Qt::UserRole).toString().toStdString();
}
