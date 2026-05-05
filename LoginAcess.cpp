#pragma execution_character_set("utf-8")
#include "LoginAcess.h"
#include "VNID_Family.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QCoreApplication>
LoginAcess::LoginAcess(QWidget* parent) : QMainWindow(parent) {
    ui.setupUi(this);
    this->setStyleSheet(
        "QMainWindow { background-color: #121212; }"
        "QLineEdit { "
        "   background-color: #1e1e1e; border: 2px solid #333; border-radius: 8px; "
        "   padding: 8px; color: white; font-size: 14px; "
        "} "
        "QLineEdit:focus { border: 2px solid #00adb5; } "
        "QComboBox { "
        "   background-color: #1e1e1e; border: 2px solid #333; border-radius: 8px; "
        "   padding: 5px; color: white; "
        "} "
        "QPushButton { "
        "   background-color: #00adb5; color: #eeeeee; border-radius: 8px; "
        "   font-weight: bold; font-size: 15px; padding: 10px; "
        "} "
        "QPushButton:hover { background-color: #008f95; } "
        "QLabel { color: #888; font-size: 12px; }"
    );
    ui.cbProvince->addItems({
    "TP Hà Nội",
    "TP Huế",
    "Quảng Ninh",
    "Cao Bằng",
    "Lạng Sơn",
    "Lai Châu",
    "Điện Biên",
    "Sơn La",
    "Thanh Hóa",
    "Nghệ An",
    "Hà Tĩnh",
    "Tuyên Quang",
    "Lào Cai",
    "Thái Nguyên",
    "Phú Thọ",
    "Bắc Ninh",
    "Hưng Yên",
    "TP Hải Phòng",
    "Ninh Bình",
    "Quảng Trị",
    "TP Đà Nẵng",
    "Quảng Ngãi",
    "Gia Lai",
    "Khánh Hòa",
    "Lâm Đồng",
    "Đắk Lắk",
    "TPHCM",
    "Đồng Nai",
    "Tây Ninh",
    "TP Cần Thơ",
    "Vĩnh Long",
    "Đồng Tháp",
    "Cà Mau",
    "An Giang"
        });
}
LoginAcess::~LoginAcess(){}
void LoginAcess::on_btnLogin_clicked() {
    QString u = ui.txtUser->text();
    QString p = ui.txtPass->text();
    QString t = ui.cbProvince->currentText();

    QFile file(QCoreApplication::applicationDirPath() + "/accounts.txt");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Lỗi", "Không tìm thấy file accounts.txt tại: " + QCoreApplication::applicationDirPath());
        return;
    }
    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    bool isSuccess = false;
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(" ", Qt::SkipEmptyParts);
        if (parts.size() >= 3) {
            QString username = parts[0];
            QString password = parts[1];
            QString province = "";
            for (int i = 2; i < parts.size(); ++i) {
                province += parts[i];
                if (i < parts.size() - 1) province += " ";
            }
            if (username == u && password == p && province == t) {
                isSuccess = true;
                break;
            }
        }
    }
    file.close();

    if (isSuccess) {
        VNID_Family* mainWin = new VNID_Family();
        mainWin->setWindowTitle("Hệ thống quản lý: " + t);
        mainWin->showMaximized();
        this->close();
    }
    else {
        QMessageBox::warning(this, "Thất bại", "Tài khoản, mật khẩu hoặc Tỉnh/Thành không khớp!");
    }
}