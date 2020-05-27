#include <QDebug>
#include <QTableWidget>
#include <QGraphicsView>
#include <QFile>
#include <QTextStream>

#include "cspeedanalysis.h"

/**
 * @brief Default construtor.
 * 
 * @param a_motion_p Pointer to the data to be analyzed
 */
CSpeedAnalysis::CSpeedAnalysis(CMotion* a_motion_p)
	:CAnalysisAbs(a_motion_p)
{
	m_markerCenters.resize(m_nFrames);
} // CSpeedAnalysis::CSpeedAnalysis


/**
 * @brief Default destructor.
 * 
 */
CSpeedAnalysis::~CSpeedAnalysis()
{

} // CSpeedAnalysis::~CSpeedAnalysis


/**
 * @brief Member function to save the results in a CSV formatted file.
 * 
 */
void CSpeedAnalysis::saveResults(QString a_fileName)
{

} // CSpeedAnalysis::saveResults


/**
 * @brief Member function to plot the results.
 * 
 * @param a_resultsGraph_p Pointer to the graphics
 */
void CSpeedAnalysis::plot(QwtPlot* a_resultsGraph_p)
{

} // CSpeedAnalysis::plot


/**
 * @brief Member function to list the results.
 * 
 * @param a_resultsTable_p Pointer to the table
 */
void CSpeedAnalysis::populate(QTableWidget* a_resultsTable_p)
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
} // CSpeedAnalysis::populate


/**
 * @brief This function performs the speed calculation.
 * 
 * Analysis steps in order are:
 * 1- Center of markers are determined,
 * 2- The data is scanned for any forward movement relative to the forward and backward markers provided by the user,
 * 3- Movement is averaged over certain frames and checked for a certain threshold.
 */
void CSpeedAnalysis::analyze()
{
	computeMarkerCenters(EMarkerOption::DISCARD_FRAME);
} // CSpeedAnalysis::analyze


/**
 * @brief As the name suggests this function computes the center of markers.
 * 
 * The computation is done by averaging each direction of the vector and
 * creating a new vector from the averages.
 * 
 * @param a_markerOption Determines what to do with missing markers
 */
void CSpeedAnalysis::computeMarkerCenters(EMarkerOption a_markerOption)
{
	int nMarkers = m_markerNames.size();
	int nValidMarkers = 0;

	switch (a_markerOption) {
		case EMarkerOption::DISCARD_MARKER:
			for (int iFrame = 0; iFrame < m_nFrames; iFrame++) { // Loop through all the frames.
				nValidMarkers = 0; // This var caounts the number of valid markers.

				for (int iMarker = 0; iMarker < nMarkers; iMarker++) { // Loop through all the markers.
					if (m_frames_r[iFrame].m_markerData[iMarker].isNull()) // Check if the marker is 0,
						continue; // Skip the marker if it is 0.

					m_markerCenters[iFrame] += m_frames_r[iFrame].m_markerData[iMarker];
					nValidMarkers++;
				}// for

				if (nValidMarkers != 0) // Prevent a division by 0.
					m_markerCenters[iFrame] /= nValidMarkers;
			}// for
			break;

		case EMarkerOption::DISCARD_FRAME:
			for (int iFrame = 0; iFrame < m_nFrames; iFrame++) { // Loop through all the frames.

				for (int iMarker = 0; iMarker < nMarkers; iMarker++) { // Loop through all the markers.
					if (m_frames_r[iFrame].m_markerData[iMarker].isNull()) { // Check if the marker is 0,
						m_markerCenters[iFrame] = QVector3D();
						break; // Skip the frame if it is 0.
					}// if

					m_markerCenters[iFrame] += m_frames_r[iFrame].m_markerData[iMarker];
				}// for

				m_markerCenters[iFrame] /= nMarkers;
			}// for
			break;

		case EMarkerOption::CONSIDER_ZERO:
			for (int iFrame = 0; iFrame < m_nFrames; iFrame++) { // Loop through all the frames.

				for (int iMarker = 0; iMarker < nMarkers; iMarker++) // Loop through all the markers.
					m_markerCenters[iFrame] += m_frames_r[iFrame].m_markerData[iMarker];

				m_markerCenters[iFrame] /= nMarkers;
			}// for
			break;

		default:
			qDebug() << "Undefined EMarkerOption.";
			break;
	}// switch

} // CSpeedAnalysis::computeMarkerCenters
