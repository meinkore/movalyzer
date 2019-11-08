#include <QApplication>

#include "cmainwindow.h"


int main(int argc, char *argv[])
{
	QApplication app(argc, argv);
	CMainWindow movalyzer;

	movalyzer.show();

	return app.exec();
} // main
