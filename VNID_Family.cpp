#include "VNID_Family.h"
#include <QSettings>
#include <QCoreApplication>
#include <QRandomGenerator>
#include <QInputDialog>
#include <QMessageBox>
static QString generateRandomCode(int length) {
    const QString possible("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");
    QString res;
    for (int i = 0; i < length; ++i) res.append(possible.at(QRandomGenerator::global()->bounded(possible.length())));
    return res;
}
VNID_Family::VNID_Family(QWidget* parent) : QMainWindow(parent) {
    ui.setupUi(this);
    this->setStyleSheet(
        "QMainWindow { background-color: #0d0d0d; } "
        "QScrollBar:vertical { border: none; background: #181818; width: 8px; } "
        "QScrollBar::handle:vertical { background: #333; border-radius: 4px; }"
    );
    ui.btnAddTable->setStyleSheet("QPushButton { background-color: #0078d4; color: white; border-radius: 8px; font-weight: bold; padding: 10px; }");
    QString filePath = QCoreApplication::applicationDirPath() + "/dataapp.txt";
    QSettings settings(filePath, QSettings::IniFormat);

    int familyCount = settings.beginReadArray("families");
    for (int i = 0; i < familyCount; ++i) {
        settings.setArrayIndex(i);
        FamilyData fd;
        fd.familyName = settings.value("familyName").toString();

        int memberCount = settings.beginReadArray("members");
        for (int j = 0; j < memberCount; ++j) {
            settings.setArrayIndex(j);
            MemberData md;
            md.CCCD = settings.value("CCCD").toString();
            md.Name = settings.value("Name").toString();
            md.BDate = settings.value("BDate").toDate();
            md.Gender = settings.value("Gender").toInt();
            md.Relation = settings.value("Relation").toInt();
            md.Race = settings.value("Race").toString();
            md.Status = settings.value("Status").toInt();
            fd.members.append(md);
        }
        settings.endArray();
        addCardToUI(&fd);
    }
    //mu ca mat.
    settings.endArray();
    connect(ui.btnAddTable, &QPushButton::clicked, [=]() { addCardToUI(nullptr); });
}
VNID_Family::~VNID_Family(){}
void VNID_Family::addCardToUI(const FamilyData* data) {
    FamilyCard* card = new FamilyCard();
    if (data) card->setData(*data);
    else card->addMemberUI(nullptr);
    ui.cardLayout->addWidget(card);
    connect(card, &FamilyCard::deleteFamilyRequested, [=]() {
        QString code = generateRandomCode(4);
        bool okk;
        QString text = QInputDialog::getText(this, "Xác nhận", QString("Nhập mã <b>%1</b> để xóa:").arg(code), QLineEdit::Normal, "", &okk);
        if (okk && text == code) {
            ui.cardLayout->removeWidget(card);
            card->deleteLater();
        }});
}

void VNID_Family::saveAllToSettings() {
    QString filePath = QCoreApplication::applicationDirPath() + "/dataapp.txt";
    QSettings settings(filePath, QSettings::IniFormat);
    settings.beginWriteArray("families");

    int count = 0;
    for (int i = 0; i < ui.cardLayout->count(); ++i) {
        FamilyCard* card = qobject_cast<FamilyCard*>(ui.cardLayout->itemAt(i)->widget());
        if (card) {
            settings.setArrayIndex(count++);
            FamilyData fd = card->getData();
            settings.setValue("familyName", fd.familyName);
            settings.beginWriteArray("members");
            for (int j = 0; j < fd.members.size(); ++j) {
                settings.setArrayIndex(j);
                settings.setValue("CCCD", fd.members[j].CCCD);
                settings.setValue("Name", fd.members[j].Name);
                settings.setValue("BDate", fd.members[j].BDate);
                settings.setValue("Gender", fd.members[j].Gender);
                settings.setValue("Relation", fd.members[j].Relation);
                settings.setValue("Race", fd.members[j].Race);
                settings.setValue("Status", fd.members[j].Status);
            }
            settings.endArray();
        }
    }
    settings.endArray();
}

void VNID_Family::closeEvent(QCloseEvent* event) {
    saveAllToSettings();
    QMainWindow::closeEvent(event);
}