#include "FamilyCard.h"
#include <QScrollArea>
#include <QPushButton>
FamilyCard::FamilyCard(QWidget* parent) : QFrame(parent) {
    setStyleSheet(
        "FamilyCard { background-color: #181818; border: 1px solid #2d2d2d; border-radius: 16px; } "
        "QScrollArea { border: none; background: transparent; }"
    );
    setFixedWidth(360);
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(12, 20, 12, 20);
    QHBoxLayout* header = new QHBoxLayout();
    txtFamilyName = new QLineEdit("Hộ gia đình");
    txtFamilyName->setStyleSheet("font-size: 18px; font-weight: bold; color: #00adb5; border: none; background: transparent;");
    QPushButton* btnDel = new QPushButton("✕");
    btnDel->setFixedSize(28, 28);
    btnDel->setStyleSheet("QPushButton { background-color: #222; color: #888; border-radius: 14px; } QPushButton:hover { background-color: #e74c3c; color: white; }");
    connect(btnDel, &QPushButton::clicked, this, &FamilyCard::deleteFamilyRequested);
    header->addWidget(txtFamilyName);
    header->addWidget(btnDel);
    mainLayout->addLayout(header);
    QScrollArea* sa = new QScrollArea();
    sa->setWidgetResizable(true);
    scrollWidget = new QWidget();
    scrollWidget->setStyleSheet("background: transparent;");
    membersLayout = new QVBoxLayout(scrollWidget);
    membersLayout->setAlignment(Qt::AlignTop);
    membersLayout->setSpacing(10);
    sa->setWidget(scrollWidget);
    mainLayout->addWidget(sa);
    QPushButton* btnAdd = new QPushButton("+ THÊM THÀNH VIÊN");
    btnAdd->setFixedHeight(42);
    btnAdd->setStyleSheet(
        "QPushButton { background-color: transparent; color: #00adb5; border: 1px solid #00adb5; border-radius: 8px; font-weight: bold; margin-top: 10px; } "
        "QPushButton:hover { background-color: #00adb5; color: #121212; }"
    );
    connect(btnAdd, &QPushButton::clicked, [=]() { addMemberUI(nullptr); });
    mainLayout->addWidget(btnAdd);
}
void FamilyCard::addMemberUI(const MemberData* md) {
    MemberWidget* mw = new MemberWidget();
    if (md) mw->setData(*md);
    membersLayout->addWidget(mw);
    connect(mw, &MemberWidget::removeMemberRequested, [=]() { mw->deleteLater(); });
}
FamilyData FamilyCard::getData() const {
    FamilyData fd;
    fd.familyName = txtFamilyName->text();
    for (int i = 0; i < membersLayout->count(); ++i) {
        MemberWidget* w = qobject_cast<MemberWidget*>(membersLayout->itemAt(i)->widget());
        if (w) fd.members.append(w->getData());
    }
    return fd;
}
void FamilyCard::setData(const FamilyData& data) {
    txtFamilyName->setText(data.familyName);
    for (const MemberData& md : data.members) addMemberUI(&md);
}