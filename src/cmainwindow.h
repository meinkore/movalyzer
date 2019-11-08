#ifndef C_MAINWINDOW_H
#define C_MAINWINDOW_H

#include <QMainWindow>
#include <QScopedPointer>

#include "ui_cmainwindow.h"


/**
 * @brief Main GUI window class.
 * 
 * This class is responsible for the main GUI style.
 * 
 */
class CMainWindow
	:public QMainWindow, private Ui::CMainWindow
{
	Q_OBJECT

public:
	explicit CMainWindow(QWidget *parent = nullptr);
	virtual ~CMainWindow() override;

public slots:

signals:

protected:

private slots:

private:

}; // CMainWindow

#endif // C_MAINWINDOW_H
