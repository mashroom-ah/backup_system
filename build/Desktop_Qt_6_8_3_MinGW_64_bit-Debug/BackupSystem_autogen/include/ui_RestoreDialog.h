/********************************************************************************
** Form generated from reading UI file 'restoredialog.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_RESTOREDIALOG_H
#define UI_RESTOREDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_RestoreDialog
{
public:
    QVBoxLayout *vboxLayout;
    QListWidget *listWidget;
    QPushButton *okBtn;

    void setupUi(QDialog *RestoreDialog)
    {
        if (RestoreDialog->objectName().isEmpty())
            RestoreDialog->setObjectName("RestoreDialog");
        vboxLayout = new QVBoxLayout(RestoreDialog);
        vboxLayout->setObjectName("vboxLayout");
        listWidget = new QListWidget(RestoreDialog);
        listWidget->setObjectName("listWidget");

        vboxLayout->addWidget(listWidget);

        okBtn = new QPushButton(RestoreDialog);
        okBtn->setObjectName("okBtn");

        vboxLayout->addWidget(okBtn);


        retranslateUi(RestoreDialog);

        QMetaObject::connectSlotsByName(RestoreDialog);
    } // setupUi

    void retranslateUi(QDialog *RestoreDialog)
    {
        okBtn->setText(QCoreApplication::translate("RestoreDialog", "\320\222\320\276\321\201\321\201\321\202\320\260\320\275\320\276\320\262\320\270\321\202\321\214", nullptr));
        (void)RestoreDialog;
    } // retranslateUi

};

namespace Ui {
    class RestoreDialog: public Ui_RestoreDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_RESTOREDIALOG_H
