#pragma once

#include <QDialog>
#include "domain/BackupJob.h"

QT_BEGIN_NAMESPACE
namespace Ui { class RestoreDialog; }
QT_END_NAMESPACE

class RestoreDialog : public QDialog {
    Q_OBJECT

public:
    RestoreDialog(const BackupJob& job, QWidget* parent = nullptr);
    ~RestoreDialog();

    std::string getSelectedPointId() const;

private:
    Ui::RestoreDialog* ui;
};
