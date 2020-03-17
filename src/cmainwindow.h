#ifndef C_MAINWINDOW_H
#define C_MAINWINDOW_H

#include <QMainWindow>
#include <QScopedPointer>
#include <QFileDialog>
#include <QDir>

#include "ui_cmainwindow.h"
#include "cmovement.h"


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
	void onActOpenFileTriggered();

private:
	CMovement* m_movement_p;
	void populateTable();
}; // CMainWindow

#endif // C_MAINWINDOW_H
