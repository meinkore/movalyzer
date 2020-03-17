#include <iostream>
#include <sstream>
#include <iomanip>

#include "cmainwindow.h"


/**
 * @brief Default constructor.
 * 
 * @param parent Pointer to the parent object.
 */
CMainWindow::CMainWindow(QWidget *parent)
	:QMainWindow(parent), m_movement_p(nullptr)
{
	setupUi(this);

	connect(m_uiActOpenFile_p, &QAction::triggered, this, &CMainWindow::onActOpenFileTriggered);
} // CMainWindow::CMainWindow


/**
 * @brief Default destructor.
 * 
 */
CMainWindow::~CMainWindow()
{
	if (m_movement_p)
		delete m_movement_p;
	
} // CMainWindow::~CMainWindow


/**
 * @brief File->Open menu item.
 * 
 */
void CMainWindow::onActOpenFileTriggered()
{
	QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), QDir::homePath(), tr("TSV Files (*.tsv)"));
	m_movement_p = new CMovement(fileName);

	populateTable();
} // CMainWindow::onActOpenFileTriggered


/**
 * @brief Display movement data on the GUI.
 * 
 */
void CMainWindow::populateTable()
{
	std::vector<std::string> markerNames = m_movement_p->getMarkerNames();
	QStringList tableHeaders;

	for (unsigned int i = 0; i < markerNames.size(); i++)
		tableHeaders << QString::fromStdString(markerNames[i]);

	m_uiTblData_p->setRowCount(m_movement_p->getNFrames());
	m_uiTblData_p->setColumnCount(markerNames.size());
	m_uiTblData_p->setHorizontalHeaderLabels(tableHeaders);

	for (int iRow = 0; iRow < m_movement_p->getNFrames(); iRow++) {
		std::vector<S3dCoords> tFrame = m_movement_p->getFrameCoords(iRow);

		for (int iCol = 0; iCol < markerNames.size(); iCol++) {
			std::ostringstream cellText;
			cellText << std::fixed << std::setprecision(1) << "x:" << tFrame[iCol].x << " y:" << tFrame[iCol].y << " z:" << tFrame[iCol].z;
			m_uiTblData_p->setItem(iRow, iCol, new QTableWidgetItem(QString::fromStdString(cellText.str())));
		}// for
	}// for

} // CMainWindow::populateTable
