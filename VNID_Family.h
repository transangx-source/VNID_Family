#ifndef VNID_Family_h
#define VNID_Family_h

#include <QMainWindow>
#include <QCloseEvent>
#include "ui_VNID_Family.h"
#include "FamilyCard.h"

class VNID_Family : public QMainWindow{
    Q_OBJECT
public:
    explicit VNID_Family(QWidget *parent = nullptr);
    ~VNID_Family();
protected:
    void closeEvent(QCloseEvent* event)override;
private:
    Ui::VNID_FamilyClass ui;
    void addCardToUI(const FamilyData* data = nullptr);
    void saveAllToSettings();
};
#endif
