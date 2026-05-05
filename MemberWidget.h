#ifndef MEMBERWIDGET_H
#define MEMBERWIDGET_H

#include <QFrame>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QFormLayout>
#include <QPushButton>
#include <QDate>
#include <QString>
#include <QLabel>
class MemberData {
public:
	QString CCCD, Name, Race;
	QDate BDate, DDate;
	int Gender, Relation, Status;

};
class MemberWidget :public QFrame {
	Q_OBJECT
public:
	MemberWidget(QWidget* parent = nullptr);
	MemberData getData() const;            
	void setData(const MemberData& s);
signals:
	void removeMemberRequested();//ting ting
private:
	QLineEdit* Wet_CCCD, * Wet_Name, * Wet_Race;
	QDateEdit* Wet_BDate, * Wet_DDate;
	QLabel* Death;
	QComboBox* Wet_Gender, * Wet_Status, * Wet_Relation;
};


#endif
