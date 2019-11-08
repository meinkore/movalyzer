#include "cmainwindow.h"


/**
 * @brief Default contructor.
 * 
 * @param parent Pointer to the parent.
 */
CMainWindow::CMainWindow(QWidget *parent)
	:QMainWindow(parent)
{
	setupUi(this);
} // CMainWindow::CMainWindow


/**
 * @brief Default destructor.
 * 
 */
CMainWindow::~CMainWindow() = default;
