#include <QDebug>
#include <QTableWidget>
#include <QGraphicsView>
#include <QFile>
#include <QTextStream>

#include "cstepanalysis.h"

/**
 * @brief Default construtor.
 * 
 * @param a_motion_p Pointer to the data to be analyzed
 */
CStepAnalysis::CStepAnalysis(CMotion* a_motion_p)
	:CSpeedAnalysis(a_motion_p)
{

} // CStepAnalysis::CStepAnalysis


/**
 * @brief Default destructor.
 * 
 */
CStepAnalysis::~CStepAnalysis()
{

} // CStepAnalysis::~CStepAnalysis


/**
 * @brief Member function to save the results in a CSV formatted file.
 * 
 */
void CStepAnalysis::saveResults(QString a_fileName)
{

} // CStepAnalysis::saveResults


/**
 * @brief Member function to plot the results.
 * 
 * @param a_resultsGraph_p Pointer to the graphics
 */
void CStepAnalysis::plot(QwtPlot* a_resultsGraph_p)
{

} // CStepAnalysis::plot


/**
 * @brief Member function to list the results.
 * 
 * @param a_resultsTable_p Pointer to the table
 */
void CStepAnalysis::populate(QTableWidget* a_resultsTable_p)
{
	a_resultsTable_p->setRowCount(m_markerCenters.size());
	a_resultsTable_p->setColumnCount(1);

	QStringList headers;
	headers << QString("Centers");
	a_resultsTable_p->setHorizontalHeaderLabels(headers);
	QTableWidgetItem* item_p;

	QString cellText;
	QTextStream cellStreamer(&cellText);
	cellStreamer.setRealNumberPrecision(1);
	cellStreamer.setRealNumberNotation(QTextStream::FixedNotation);

	for (int iRow = 0; iRow < m_markerCenters.size(); iRow++) {
		cellText.clear();
		cellStreamer << m_markerCenters[iRow].x() << " "
					 << m_markerCenters[iRow].y() << " "
					 << m_markerCenters[iRow].z();
		item_p = new QTableWidgetItem(cellText);
		item_p->setFlags(item_p->flags() & ~Qt::ItemIsEditable);
		a_resultsTable_p->setItem(iRow, 0, item_p);
	}// for
} // CStepAnalysis::populate


/**
 * @brief This function performs the step detection.
 * 
 * Analysis steps in order are:
 * 1- Center of markers are determined,
 * 2- The data is scanned for any forward movement relative to the forward and backward markers provided by the user,
 * 3- Movement is averaged over certain frames and checked for a certain threshold.
 */
void CStepAnalysis::analyze()
{
	computeMarkerCenters(EMarkerOption::DISCARD_FRAME);
} // CStepAnalysis::analyze
