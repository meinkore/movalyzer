#include <QMessageBox>

#include "cmainwindow.h"


/**
 * @brief Default constructor.
 * 
 * @param parent Pointer to the parent object.
 */
CMainWindow::CMainWindow(QWidget* a_parent_p)
	:QMainWindow(a_parent_p), m_motion_p(nullptr), m_analysis_p(nullptr)
{
	setupUi(this);

	// File menu.
	connect(m_uiActOpenFile_p, &QAction::triggered, this, &CMainWindow::onActOpenFileTriggered);
	connect(m_uiActCloseFile_p, &QAction::triggered, this, &CMainWindow::onActCloseFileTriggered);
	connect(m_uiActSaveAnalysis_p, &QAction::triggered, this, &CMainWindow::onActSaveAnalysisTriggered);
	connect(m_uiActQuit_p, &QAction::triggered, this, &CMainWindow::onActQuitTriggered);

	// Analysis menu.
	connect(m_uiActGapAnalysis_p, &QAction::triggered, this, &CMainWindow::onActGapAnalysisTriggered);

	// Help menu.
	connect(m_uiActAbout_p, &QAction::triggered, this, &CMainWindow::onActAboutTriggered);

	// Help menu.
} // CMainWindow::CMainWindow


/**
 * @brief Default destructor.
 * 
 */
CMainWindow::~CMainWindow()
{
	if (m_motion_p)
		delete m_motion_p;

	if (m_analysis_p) {
		delete m_analysis_p;
		m_uiPltResults_p->detachItems();
	}// if
} // CMainWindow::~CMainWindow


/**
 * @brief File->Open menu item.
 * 
 */
void CMainWindow::onActOpenFileTriggered()
{
	QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), QDir::homePath(), tr("TSV Files (*.tsv)"));

	if (!fileName.isEmpty()) {
		if (m_motion_p)
			delete m_motion_p;

		m_motion_p = new CMotion(fileName);

		if(m_motion_p->readFile())
			m_motion_p->populate(m_uiTblData_p);
		else
			delete m_motion_p;
	}// if
} // CMainWindow::onActOpenFileTriggered


/**
 * @brief File->Close menu item.
 * 
 */
void CMainWindow::onActCloseFileTriggered()
{
	if (m_analysis_p) {
		delete m_analysis_p;
		m_analysis_p = nullptr;
		m_uiPltResults_p->detachItems();
		m_uiPltResults_p->replot();
	}// if

	if (m_motion_p) {
		delete m_motion_p;
		m_motion_p = nullptr;
		m_uiTblData_p->setRowCount(0);
		m_uiTblResults_p->setRowCount(0);
	}// if
} // CMainWindow::onActCloseFileTriggered


/**
 * @brief File->Save Analysis menu item.
 * 
 */
void CMainWindow::onActSaveAnalysisTriggered()
{
	QString fileName = QFileDialog::getSaveFileName(this, tr("Save File"), QDir::homePath(), tr("CSV Files (*.csv)"));

	if (!fileName.isEmpty())
		if (m_analysis_p)
			m_analysis_p->saveResults(fileName);
} // CMainWindow::onActSaveAnalysisTriggered


/**
 * @brief File->Quit menu item.
 * 
 */
void CMainWindow::onActQuitTriggered()
{
	QApplication::quit();
} // CMainWindow::onActQuitTriggered


/**
 * @brief Analyze->Gap Analysis menu item.
 * 
 */
void CMainWindow::onActGapAnalysisTriggered()
{
	if (m_analysis_p)
		delete m_analysis_p;

	m_analysis_p = new CGapAnalysis(m_motion_p);
	m_analysis_p->analyze();
	m_analysis_p->populate(m_uiTblResults_p);
	m_analysis_p->plot(m_uiPltResults_p);
} // CMainWindow::onActGapAnalysisTriggered


/**
 * @brief Help->About menu item.
 * 
 */
void CMainWindow::onActAboutTriggered()
{
	QMessageBox aboutMsg;
	aboutMsg.setWindowTitle("About Movalyzer");
	aboutMsg.setText("Coded by Metin OZER (OIST)\nFor the amazing people of Yoe Unit of OIST");
	aboutMsg.exec();
} // CMainWindow::onActAboutTriggered


/**
 * @brief This function is called when the user pressed the 'X' (close) button.
 * 
 * @param a_event_p Event pointer
 */
void CMainWindow::closeEvent(QCloseEvent* a_event_p)
{
	onActQuitTriggered();
} // CMainWindow::closeEvent
