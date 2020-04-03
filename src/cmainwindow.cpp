#include <iostream>
#include <sstream>
#include <iomanip>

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

	connect(m_uiActOpenFile_p, &QAction::triggered, this, &CMainWindow::onActOpenFileTriggered);
	connect(m_uiActGapAnalysis_p, &QAction::triggered, this, &CMainWindow::onActGapAnalysisTriggered);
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
