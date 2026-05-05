#include "MemberWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QPushButton>
#include <QRandomGenerator>
#include <QInputDialog>
#include <QMessageBox>
static QString generateMemberCode(int len) {
    const QString possible("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");
    QString res;
    for (int i = 0; i < len; ++i) res.append(possible.at(QRandomGenerator::global()->bounded(possible.length())));
    return res;
}//juts randows ssssss "gg"
MemberWidget::MemberWidget(QWidget* parent) : QFrame(parent) {
    setStyleSheet(
        "MemberWidget { background-color: #252526; border: 1px solid #3e3e42; border-radius: 10px; } "
        "QLineEdit, QComboBox, QDateEdit { background-color: #333337; border: 1px solid #434346; color: #f1f1f1; padding: 5px; border-radius: 4px; } "
        "QLabel { color: #aaaaaa; font-size: 11px; }"
    );//border land
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QHBoxLayout* header = new QHBoxLayout();
    header->addStretch();
    QPushButton* btnDelete = new QPushButton("✕");
    btnDelete->setFixedSize(22, 22);
    btnDelete->setStyleSheet("background: transparent; color: #888;");
    connect(btnDelete, &QPushButton::clicked, [=]() {
        QString code = generateMemberCode(5);//use ranbow
        bool okk;
        QString text = QInputDialog::getText(this, "Xác nhận xóa",
            QString("Nhập mã <b>%1</b> để giết người:").arg(code), QLineEdit::Normal, "", &okk);//cuu
        if (okk && text == code) {
            emit removeMemberRequested();//tang tang
        }
        else if (okk) {
            QMessageBox::warning(this, "Sai mã", "Mã xác nhận không đúng!");
            }
        });
    header->addWidget(btnDelete);
    mainLayout->addLayout(header);
    QFormLayout* form = new QFormLayout();
    Wet_CCCD = new QLineEdit(); Wet_Name = new QLineEdit(); Wet_BDate = new QDateEdit(); Wet_BDate -> setCalendarPopup(/*1*/true);
    Wet_Gender = new QComboBox(); Wet_Gender->addItems({ "Nam","!Nam","j3" });
    Wet_Relation = new QComboBox(); Wet_Relation->addItems({ "Chủ Hộ","Vợ","Chồng","Con","..." });
    Wet_Race = new QLineEdit("");
    Wet_Status = new QComboBox(); Wet_Status->addItems({ "!Die","Died" });
    Death = new QLabel("Ngày mất");
    Wet_DDate = new QDateEdit();Wet_DDate->setCalendarPopup(true);
    Wet_DDate->setDate(QDate::currentDate());
    Death->setVisible(false);
    Wet_DDate->setVisible(false);
    connect(Wet_Status, QOverload<int>::of(&QComboBox::currentIndexChanged), [=](int index) {
        bool deceased = (index == 1);
        Death->setVisible(deceased);
        Wet_DDate->setVisible(deceased);
    });
    form->addRow("CCCD", Wet_CCCD);
    form->addRow("Name Full", Wet_Name);
    form->addRow("Date", Wet_BDate);
    form->addRow("Sex", Wet_Gender);
    form->addRow("Quan Hệ", Wet_Relation);
    form->addRow("Trang thai", Wet_Status);
    form->addRow(Death,Wet_DDate);//can fix lan 2.
    mainLayout->addLayout(form);
    //24:25 roi/ngu.
    //22:53 :)) viet tiep.
}
MemberData MemberWidget::getData() const {
    MemberData s;
    s.CCCD = Wet_CCCD->text(); s.Name = Wet_Name->text(); s.BDate = Wet_BDate->date();
    s.Gender = Wet_Gender->currentIndex(); s.Relation = Wet_Relation->currentIndex();
    s.DDate = Wet_DDate->date(); return s;//khong nhan Wet, can goi Wet.
}
void MemberWidget::setData(const MemberData& s) {
    Wet_CCCD->setText(s.CCCD); Wet_Name->setText(s.Name); Wet_BDate->setDate(s.BDate);
    Wet_Gender->setCurrentIndex(s.Gender); Wet_Relation->setCurrentIndex(s.Relation);
    Wet_Race->setText(s.Race); Wet_Status->setCurrentIndex(s.Status); Wet_DDate->setDate(s.DDate);
    bool deceased = (s.Status == 1);
    Death->setVisible(deceased);
    Wet_DDate->setVisible(deceased);

}
//1,3,4,5,9;