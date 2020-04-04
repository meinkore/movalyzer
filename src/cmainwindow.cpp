#include <iostream>
#include <sstream>
#include <iomanip>

#include <QMessageBox>

#include "cmainwindow.h"


/**
 * @brief Default constructor.
 * 
 * @param parent Pointer to the parent object.
 */
CMainWindow::CMainWindow(QWidget* a_parent_p)
	:QMainWindow(a_parent_p), m_motion_p(nullptr)
{
	setupUi(this);

	// File menu.
	connect(m_uiActOpenFile_p, &QAction::triggered, this, &CMainWindow::onActOpenFileTriggered);
	connect(m_uiActCloseFile_p, &QAction::triggered, this, &CMainWindow::onActCloseFileTriggered);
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

	if (m_analysis_p)
		delete m_analysis_p;

	m_uiPltResults_p->detachItems();
} // CMainWindow::~CMainWindow


/**
 * @brief File->Open menu item.
 * 
 */
void CMainWindow::onActOpenFileTriggered()
{
	QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), QDir::homePath(), tr("TSV Files (*.tsv)"));
	m_motion_p = new CMotion(fileName);

	populateTable();
} // CMainWindow::onActOpenFileTriggered


/**
 * @brief File->Close menu item.
 * 
 */
void CMainWindow::onActCloseFileTriggered()
{
	if (m_analysis_p)
		delete m_analysis_p;

	if (m_motion_p)
		delete m_motion_p;

	m_uiTblData_p->setRowCount(0);
	m_uiTblResults_p->setRowCount(0);
	m_uiPltResults_p->detachItems();
	m_uiPltResults_p->replot();
} // CMainWindow::onActCloseFileTriggered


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


/**
 * @brief Display movement data on the GUI.
 * 
 */
void CMainWindow::populateTable()
{
	QVector<QString> markerNames = m_motion_p->getMarkerNames();
	QStringList tableHeaders;

	for (unsigned int i = 0; i < markerNames.size(); i++)
		tableHeaders << markerNames[i];

	m_uiTblData_p->setRowCount(m_motion_p->getNFrames());
	m_uiTblData_p->setColumnCount(markerNames.size());
	m_uiTblData_p->setHorizontalHeaderLabels(tableHeaders);

	for (int iRow = 0; iRow < m_motion_p->getNFrames(); iRow++) {
		QVector<QVector3D> tFrame = m_motion_p->getFrameCoords(iRow);

		for (int iCol = 0; iCol < markerNames.size(); iCol++) {
			std::ostringstream cellText;
			cellText << std::fixed << std::setprecision(1) << "x:" << tFrame[iCol].x() << " y:" << tFrame[iCol].y() << " z:" << tFrame[iCol].z();
			m_uiTblData_p->setItem(iRow, iCol, new QTableWidgetItem(QString::fromStdString(cellText.str())));
		}// for
	}// for

} // CMainWindow::populateTable
