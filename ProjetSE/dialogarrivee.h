#ifndef DIALOGARRIVEE_H
#define DIALOGARRIVEE_H

#include <QDialog>

namespace Ui {
class DialogArrivee;
}

class DialogArrivee : public QDialog
{
    Q_OBJECT

public:
    explicit DialogArrivee(QWidget *parent = nullptr);
    ~DialogArrivee();

    int getReponseArrivee();


private slots:

    void on_validerArrivee_clicked();

private:
    Ui::DialogArrivee *ui;

private:
    int reponseArrivee;
};




#endif // DIALOGARRIVEE_H
