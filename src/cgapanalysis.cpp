#include <cmath>

#include <QDebug>
#include <QTableWidget>

#include "cgapanalysis.h"
#include "cmarkerselectdialog.h"


/**
 * @brief Default constructor.
 * 
 * @param a_motion_p Pointer to the data to be analyzed
 */
CGapAnalysis::CGapAnalysis(CMotion* a_motion_p)
	:CAnalysisAbs(a_motion_p), m_marker1(-1), m_marker2(-1)
{
	m_results.resize(m_nFrames);
} // CGapAnalysis::CGapAnalysis


/**
 * @brief Default destructor.
 * 
 */
CGapAnalysis::~CGapAnalysis()
{
} // CGapAnalysis::~CGapAnalysis


/**
 * @brief This function performs the analysis by finding the distance between the 2 points in 3d space.
 * Points are stored as vectors and vector arithmetic is applied when finding the distance.
 * 
 */
void CGapAnalysis::analyze()
{
	CMarkerSelectDialog markerSelect(this);
	markerSelect.show();
	markerSelect.exec();

	if (m_marker1 >= 0 && m_marker1 >= 0)
		for (int i = 0; i < m_nFrames; i++) {
			m_results[i].iFrame = i;
			m_results[i].gap = m_frames_r[i].m_markerData[m_marker1].distanceToPoint(m_frames_r[i].m_markerData[m_marker2]);

			qDebug() << m_results[i].iFrame << m_results[i].gap;
		}// for
} // CGapAnalysis::analyze


/**
 * @brief Member function to list the results.
 * 
 * @param a_resultsTable_p Pointer to the table
 */
void CGapAnalysis::populate(QTableWidget* a_resultsTable_p)
{
	a_resultsTable_p->setRowCount(m_results.size());
	a_resultsTable_p->setColumnCount(1);

	QStringList headers;
	headers << QString("Gap"); // TODO: Also display marker IDs.
	a_resultsTable_p->setHorizontalHeaderLabels(headers);

	for (int iRow = 0; iRow < m_results.size(); iRow++)
		a_resultsTable_p->setItem(iRow, 1, new QTableWidgetItem(QString::number(m_results[iRow].gap, 'f', 4)));
} // CGapAnalysis::populate


/**
 * @brief Member function to plot the results.
 * 
 * @param a_resultsGraph_p Pointer to the graphics
 */
void CGapAnalysis::plot(QGraphicsView* a_resultsGraph_p)
{
	
} // CGapAnalysis::plot


/**
 * @brief Function to save the results.
 * 
 */
void CGapAnalysis::saveResults()
{

} // CGapAnalysis::saveResults


/**
 * @brief Returns the marker names as a vector.
 * 
 * @return QVector<QString> Vector of marker names
 */
QVector<QString> CGapAnalysis::getMarkerNames()
{
	return m_markerNames;
} // CGapAnalysis::getMarkerNames


/**
 * @brief Set which markers will be used for analysis.
 * 
 * @param a_marker1 Marker 1
 * @param a_marker2 Marker 2
 */
void CGapAnalysis::setMarkers(int a_marker1, int a_marker2)
{
	m_marker1 = a_marker1;
	m_marker2 = a_marker2;
} // CGapAnalysis::setMarkers
