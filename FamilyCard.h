#ifndef FAMILYCARD_H
#define FAMILYCARD_H

#include <QFrame>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QList>
#include "MemberWidget.h"
class FamilyData {
public:
	QString familyName;
	QList<MemberData> members;
};
class FamilyCard:public QFrame {
	Q_OBJECT
public:
	explicit FamilyCard(QWidget* parent = nullptr);
	FamilyData getData() const;
	void setData(const FamilyData& data);
	void addMemberUI(const MemberData* md = nullptr);
signals:
	void deleteFamilyRequested();
private:
	QLineEdit* txtFamilyName;
	QVBoxLayout* membersLayout;
	QWidget* scrollWidget;
};
#endif