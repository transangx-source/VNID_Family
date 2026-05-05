#include "VNID_Family.h"
#include "LoginAcess.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    LoginAcess login;
    login.showNormal();
    //VNID_Family window;
    //window.showMaximized();//ko dc dung full
    return app.exec();
}
