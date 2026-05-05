	#pragma once

#include <QMainWindow>
#include "ui_LoginAcess.h"

class LoginAcess : public QMainWindow
{
	Q_OBJECT

public:
	LoginAcess(QWidget *parent = nullptr);
	~LoginAcess();
private slots:
	void on_btnLogin_clicked();

private:
	Ui::LoginAcessClass ui;
};

