#include <QApplication>
#include "hashcomparisondialog.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    HashComparisonDialog dialog;
    dialog.show();
    
    return app.exec();
} 