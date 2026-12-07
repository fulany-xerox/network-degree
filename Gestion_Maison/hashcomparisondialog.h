#ifndef HASHCOMPARISONDIALOG_H
#define HASHCOMPARISONDIALOG_H

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include "hashcomparisonwidget.h"

class HashComparisonDialog : public QDialog
{
    Q_OBJECT

public:
    explicit HashComparisonDialog(QWidget *parent = nullptr);
    ~HashComparisonDialog();

private slots:
    void closeDialog();

private:
    HashComparisonWidget *hashWidget;
    QPushButton *closeButton;
    QLabel *descriptionLabel;
};

#endif // HASHCOMPARISONDIALOG_H 