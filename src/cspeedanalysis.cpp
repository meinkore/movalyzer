/*
 * Movalyzer, an application to analyze movement patterns.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 *
 * Coder: meinkore <metin.ozer@oist.jp>
 */

#include <QDebug>
#include <QTableWidget>
#include <QGraphicsView>
#include <QFile>
#include <QTextStream>

#include <qwt_plot.h>
#include <qwt_plot_curve.h>
#include <qwt_legend.h>

#include "cspeedanalysis.h"
#include "cspeedanalysisconfig.h"


/**
 * @brief Default construtor.
 * 
 * @param a_motion_p Pointer to the data to be analyzed
 */
CSpeedAnalysis::CSpeedAnalysis(CMotion* a_motion_p)
	:CAnalysisAbs(a_motion_p), m_frontLeft(0), m_frontRight(0), m_backLeft(0), m_backRight(0), m_frameSkip(10), m_threshold(1), m_markerOption(EMarkerOption::DISCARD_FRAME)
{
	m_markerCenters.resize(m_nFrames);
	m_forwardVectors.resize(m_nFrames);
	m_crossProducts.resize(m_nFrames);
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
	QFile outFile(a_fileName);

	if (outFile.open(QFile::WriteOnly | QFile::Truncate)) {
		QTextStream outStream(&outFile);

		// Write header information.
		outStream << "Frame#" << "," << "Center" << "," << "Forward Vector" << ","
		          << "Magnitude" << "," << "Distance" << "," << "Speed" << endl;

		int j = 0; // This is to index the distance and speed vectors as they don't include all the frames.

		// Stream out analysis data.
		for (int i = 0; i < m_nFrames; i++) {
			outStream << (i + 1) << ",";
			outStream << m_markerCenters[i].x() << ";" << m_markerCenters[i].y() << ";" << m_markerCenters[i].z() << ",";
			outStream << m_forwardVectors[i].x() << ";" << m_forwardVectors[i].y() << ";" << m_forwardVectors[i].z() << ",";
			outStream << m_crossProducts[i].length() << ",";

			if (j != m_distances.size() && m_distances[j].first == i) { // If there is an entry for the current frame,
				outStream << m_distances[j].second << "," << m_speeds[j].second; // Then save it.
				j++;
			}// if
			else
				outStream << ","; // Otherwise save empty columns.

			outStream << endl;
		}// for

		outFile.close();
	}// if
	else
		qDebug() << "File cannot be opened:" << a_fileName;
} // CSpeedAnalysis::saveResults


/**
 * @brief Member function to plot the results.
 * 
 * @param a_resultsGraph_p Pointer to the graphics
 */
void CSpeedAnalysis::plot(QwtPlot* a_resultsGraph_p)
{
	a_resultsGraph_p->setTitle(QString::fromUtf8("Movement, Speed Analysis"));
	a_resultsGraph_p->detachItems();

	a_resultsGraph_p->setAxisTitle(QwtPlot::xBottom, QString::fromUtf8("Frame #"));
	a_resultsGraph_p->setAxisScale(QwtPlot::xBottom, 0.0, m_nFrames);
	a_resultsGraph_p->setAxisTitle(QwtPlot::yLeft, QString::fromUtf8("Value"));

	QwtPlotCurve* distancesPlot_p = new QwtPlotCurve(QString("Distance"));
	distancesPlot_p->setPen(QPen(Qt::red));
	distancesPlot_p->setStyle(QwtPlotCurve::Steps);
	distancesPlot_p->setSamples(getResultsVector(m_distances));
	distancesPlot_p->attach(a_resultsGraph_p);

	QwtPlotCurve* speedsPlot_p = new QwtPlotCurve(QString("Speed"));
	speedsPlot_p->setPen(QPen(Qt::green));
	speedsPlot_p->setStyle(QwtPlotCurve::Steps);
	speedsPlot_p->setSamples(getResultsVector(m_speeds));
	speedsPlot_p->attach(a_resultsGraph_p);

	QwtLegend* legend_p = new QwtLegend();
	a_resultsGraph_p->insertLegend(legend_p, QwtPlot::RightLegend);

	a_resultsGraph_p->replot();
} // CSpeedAnalysis::plot


/**
 * @brief Member function to list the results.
 * 
 * @param a_resultsTable_p Pointer to the table
 */
void CSpeedAnalysis::populate(QTableWidget* a_resultsTable_p)
{
	a_resultsTable_p->setColumnCount(5);
	a_resultsTable_p->setRowCount(m_nFrames);

	QStringList headers;
	headers << QString("Centers") << QString("Fwd Vec") << QString("Magnitude") << QString("Distance") << QString("Speed");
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

	for (int iRow = 0; iRow < m_forwardVectors.size(); iRow++) {
		cellText.clear();
		cellStreamer << m_forwardVectors[iRow].x() << " "
		             << m_forwardVectors[iRow].y() << " "
		             << m_forwardVectors[iRow].z();
		item_p = new QTableWidgetItem(cellText);
		item_p->setFlags(item_p->flags() & ~Qt::ItemIsEditable);
		a_resultsTable_p->setItem(iRow, 1, item_p);
	}// for

	for (int iRow = 0; iRow < m_crossProducts.size(); iRow++) {
		item_p = new QTableWidgetItem(QString::number(m_crossProducts[iRow].length(), 'f', 4));
		item_p->setFlags(item_p->flags() & ~Qt::ItemIsEditable);
		a_resultsTable_p->setItem(iRow, 2, item_p);
	}// for

	for (int i = 0; i < m_distances.size(); i++) {
		item_p = new QTableWidgetItem(QString::number(m_distances[i].second, 'f', 4));
		item_p->setFlags(item_p->flags() & ~Qt::ItemIsEditable);
		a_resultsTable_p->setItem(m_distances[i].first, 3, item_p);
	}// for

	for (int i = 0; i < m_speeds.size(); i++) {
		item_p = new QTableWidgetItem(QString::number(m_speeds[i].second, 'f', 4));
		item_p->setFlags(item_p->flags() & ~Qt::ItemIsEditable);
		a_resultsTable_p->setItem(m_speeds[i].first, 4, item_p);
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
bool CSpeedAnalysis::analyze()
{
	CSpeedAnalysisConfig speedConfig(this);
	speedConfig.show();
	
	if (speedConfig.exec() == QDialog::Accepted) {
		computeMarkerCenters();
		computeForwardVectors();
		computeCrossProducts();
		computeForwardMovement();
		computeForwardSpeed();
		return true;
	}// if
	else
		return false;
} // CSpeedAnalysis::analyze


/**
 * @brief As the name suggests this function computes the center of markers.
 * 
 * The computation is done by averaging each direction of the vector and
 * creating a new vector from the averages.
 * 
 * @param a_markerOption Determines what to do with missing markers
 */
void CSpeedAnalysis::computeMarkerCenters()
{
	int nMarkers = m_markerNames.size();
	int nValidMarkers = 0;

	switch (m_markerOption) {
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


/**
 * @brief This function computes the forward vector.
 * 
 * The forward vector is calculated by using the markers designated by the user.
 * It is the vector between the middle point of the front and back markers.
 */
void CSpeedAnalysis::computeForwardVectors()
{
	for (int iFrame = 0; iFrame < m_nFrames; iFrame++)
		m_forwardVectors[iFrame] = ((m_frames_r[iFrame].m_markerData[m_frontLeft] + m_frames_r[iFrame].m_markerData[m_frontRight]) / 2) -
		                           ((m_frames_r[iFrame].m_markerData[m_backLeft] + m_frames_r[iFrame].m_markerData[m_backRight]) / 2);
} // CSpeedAnalysis::computeForwardVector


/**
 * @brief This function computes the cross product between the forward vectors and the
 * difference vector of marker centers between the 'range' number of consecutive frames.
 * 
 * The idea is to check the magnitude of the cross product to decide if the motion was
 * parallel with the forward direction. The cross products of 2 vectors that are parallel
 * is 0. The magnitude of the cross product is directly proportional with the angle
 * between the 2 vectors thus an easy way to check how parallel they are.
 * 
 * The number of frames averaged is determined by the m_frameSkip member variable.
 */
void CSpeedAnalysis::computeCrossProducts()
{
	int iFrame = 0;
	int rangeEnd = iFrame + m_frameSkip;

	while (rangeEnd < m_nFrames) {
		m_crossProducts[rangeEnd] = QVector3D::crossProduct(m_forwardVectors[rangeEnd], (m_markerCenters[rangeEnd] - m_markerCenters[iFrame]));
		iFrame += m_frameSkip;
		rangeEnd = iFrame + m_frameSkip;
	}// while
} // CSpeedAnalysis::computeCrossProducts


/**
 * @brief This function computes the forward movement by checking the direction of
 * movement using the magnitude of the cross products vector.
 * 
 * The number of frames averaged is determined by the m_frameSkip member variable.
 */
void CSpeedAnalysis::computeForwardMovement()
{
	int iFrame = 0;
	int rangeEnd = iFrame + m_frameSkip;
	int nMatches = 0;
	m_distances.resize((int) (m_nFrames / m_frameSkip));

	while (rangeEnd < m_nFrames) {
		if (!m_markerCenters[rangeEnd].isNull() && !m_markerCenters[iFrame].isNull())
			if (m_crossProducts[rangeEnd].length() <= m_threshold) {
				m_distances[nMatches].first = rangeEnd;
				m_distances[nMatches].second = (m_markerCenters[rangeEnd] - m_markerCenters[iFrame]).length();
				nMatches++;
			}// if

		iFrame += m_frameSkip;
		rangeEnd = iFrame + m_frameSkip;
	}// while

	m_distances.resize(nMatches); // Remove the empty values not used at the end of the vector.
	m_distances.squeeze(); // Reduce memory allocation.
} // CSpeedAnalysis::computeForwardMovement


/**
 * @brief Computes the forward speeds by using the forward movement data.
 * 
 * m_frameSkip member variable is used to calculate the speed.
 */
void CSpeedAnalysis::computeForwardSpeed()
{
	double timeElapsed = (double) m_frameSkip / m_fps; // time elapsed = number of frames scanned / frames per second
	m_speeds.resize(m_distances.size());

	qDebug() << "Time elapsed:" << timeElapsed;

	for (int i = 0; i < m_speeds.size(); i++) {
		m_speeds[i].first = m_distances[i].first;
		m_speeds[i].second = m_distances[i].second / timeElapsed;

		qDebug() << "Speed at frame #" << m_speeds[i].first << "is:" << m_speeds[i].second;
	}// for
} // CSpeedAnalysis::computeForwardSpeeds


/**
 * @brief Returns the marker names as a vector.
 * 
 * @return QVector<QString> Vector of marker names
 */
QVector<QString> CSpeedAnalysis::getMarkerNames()
{
	return m_markerNames;
} // CSpeedAnalysis::getMarkerNames


/**
 * @brief Get the marker indexes.
 * 
 * @return QVector<unsigned int> Vector containing the marker indexes
 */
QVector<unsigned int> CSpeedAnalysis::getMarkerIndexes()
{
	QVector<unsigned int> markerIndexes;

	markerIndexes.append(m_frontLeft);
	markerIndexes.append(m_frontRight);
	markerIndexes.append(m_backLeft);
	markerIndexes.append(m_backRight);

	return markerIndexes;
} // CSpeedAnalysis::getMarkerIndexes


/**
 * @brief Returns the frame skip value.
 * 
 * @return int Frame skip value
 */
int CSpeedAnalysis::getFrameSkip()
{
	return m_frameSkip;
} // CSpeedAnalysis::getFrameSkip


/**
 * @brief Returns the threshold value.
 * 
 * @return double Threshold value
 */
double CSpeedAnalysis::getThreshold()
{
	return m_threshold;
} // CSpeedAnalysis::getThreshold


/**
 * @brief Return the marker option value.
 * 
 * @return EMarkerOption Marker option value
 */
EMarkerOption CSpeedAnalysis::getMarkerOption()
{
	return m_markerOption;
} // CSpeedAnalysis::getMarkerOption


/**
 * @brief Set which markers will be used to determine forward direction.
 * 
 * @param a_frontLeft Marker at the front left location
 * @param a_frontRight Marker at the front right location
 * @param a_backLeft Marker at the back left location
 * @param a_backRight Marker at the back right location
 */
void CSpeedAnalysis::setMarkerIndexes(unsigned int a_frontLeft, unsigned int a_frontRight, unsigned int a_backLeft, unsigned int a_backRight)
{
	m_frontLeft = a_frontLeft;
	m_frontRight = a_frontRight;
	m_backLeft = a_backLeft;
	m_backRight = a_backRight;
} // CSpeedAnalysis::setMarkerIndexes


/**
 * @brief Set the frame skip value.
 * 
 * @param a_frameSkip New value for frame skip
 */
void CSpeedAnalysis::setFrameSkip(int a_frameSkip)
{
	m_frameSkip = a_frameSkip;
} // CSpeedAnalysis::setFrameSkip


/**
 * @brief Set the threshold value.
 * 
 * @param a_threshold New value for threshold
 */
void CSpeedAnalysis::setThreshold(double a_threshold)
{
	m_threshold = a_threshold;
} // CSpeedAnalysis::setThreshold


/**
 * @brief Set the marker option value.
 * 
 * @param a_markerOption New value for marker option
 */
void CSpeedAnalysis::setMarkerOption(EMarkerOption a_markerOption)
{
	m_markerOption = a_markerOption;
} // CSpeedAnalysis::setMarkerOption


/**
 * @brief Converts the data from QPair vector to QPointF vector required by the QwtPlot.
 * 
 * @param a_results Input data in QPair vector form
 * @return const QVector< QPointF > Returns a QPointF vector
 */
const QVector<QPointF> CSpeedAnalysis::getResultsVector(QVector<QPair<int, double>> a_results)
{
	QVector<QPointF> results(a_results.size());

	for (int i = 0; i < a_results.size(); i++) {
		results[i].rx() = a_results[i].first;
		results[i].ry() = a_results[i].second;
	}// for

	return results;
} // CSpeedAnalysis::getResultsVector


/**
 * @brief Load the settings for the analysis.
 * 
 * @param a_settings_p Pointer to the settings object
 */
void CSpeedAnalysis::loadSettings(QSettings* a_settings_p)
{
	m_frontLeft = a_settings_p->value("speedAnalysis/frontLeftMarkerIndex", 0).toInt();
	m_frontRight = a_settings_p->value("speedAnalysis/frontRightMarkerIndex", 1).toInt();
	m_backLeft = a_settings_p->value("speedAnalysis/backLeftMarkerIndex", 2).toInt();
	m_backRight = a_settings_p->value("speedAnalysis/backRightMarkerIndex", 3).toInt();
	m_frameSkip = a_settings_p->value("speedAnalysis/frameSkip", 10).toInt();
	m_threshold = a_settings_p->value("speedAnalysis/threshold", 1).toDouble();
	m_markerOption = static_cast<EMarkerOption>(a_settings_p->value("speedAnalysis/markerOption", 0).toInt());
} // CSpeedAnalysis::loadSettings


/**
 * @brief Save the settings for the analysis.
 * 
 * @param a_settings_p Pointer to the settings object
 */
void CSpeedAnalysis::saveSettings(QSettings* a_settings_p)
{
	a_settings_p->setValue("speedAnalysis/frontLeftMarkerIndex", m_frontLeft);
	a_settings_p->setValue("speedAnalysis/frontRightMarkerIndex", m_frontRight);
	a_settings_p->setValue("speedAnalysis/backLeftMarkerIndex", m_backLeft);
	a_settings_p->setValue("speedAnalysis/backRightMarkerIndex", m_backRight);
	a_settings_p->setValue("speedAnalysis/frameSkip", m_frameSkip);
	a_settings_p->setValue("speedAnalysis/threshold", m_threshold);
	a_settings_p->setValue("speedAnalysis/markerOption", m_markerOption);
} // CSpeedAnalysis::saveSettings
