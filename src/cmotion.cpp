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

#include <QFile>
#include <QTextStream>
#include <QTableWidget>
#include <QDebug>

#include "cmotion.h"


/**
 * @brief Default constructor.
 * 
 * @param a_filename Input filename
 */
CMotion::CMotion(QString a_fileName)
	:m_fileName(a_fileName)
{	
} // CMotion::CMotion


/**
 * @brief Default destructor.
 * 
 */
CMotion::~CMotion()
{

} // CMotion::CMotion


/**
 * @brief Reads the file based on the file extension.
 * 
 * @return bool returns true if the file is read successfully
 */
bool CMotion::readFile()
{
	return readTsvFile();
} // CMotion::readFile


/**
 * @brief Reads the marker data from the file.
 * 
 */
bool CMotion::readTsvFile()
{
	QFile file(m_fileName);

	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
		return false;

	QString tmp;

// Parse file header for information.
	// Read total number of frames information.
	QTextStream(QByteArray(file.readLine())) >> tmp >> m_nFrames; // Get total number of frames in the file.
	qDebug() << "Total number of frames:" << m_nFrames;

	for (int i = 2; i > 0; i--) { // Skip unused (for now) lines of information.
		file.readLine();
	}// for

	// Read frames per second data.
	QTextStream(QByteArray(file.readLine())) >> tmp >> m_fps; // Get frames per second.
	qDebug() << "Frames per second:" << m_fps;

	for (int i = 5; i > 0; i--) { // Skip more unused (for now) lines of information.
		file.readLine();
	}// for

	// Read the marker data.
	QTextStream markerNamesSs(QByteArray(file.readLine().trimmed()));
	markerNamesSs >> tmp; // Skip definition.

	while (!markerNamesSs.atEnd()) {
		markerNamesSs >> tmp;
		m_markerNames.push_back(tmp);
	}// while

	m_nMarkers = m_markerNames.size();
	qDebug() << "Number of markers found:" << m_nMarkers;

	// Reallocate memory before reading the data into memory for faster operation.
	m_frames.resize(m_nFrames);
	resizeBuffer();

	// Read frame data.
	for (int i = 0; i < m_nFrames; i++) { // Read the marker data into frame object.
		m_frames[i].m_iFrame = i;
		QTextStream markerData(QByteArray(file.readLine()));

		for (int j = 0; j < m_nMarkers; j++)
			markerData >> m_frames[i].m_markerData[j][0] >> m_frames[i].m_markerData[j][1] >> m_frames[i].m_markerData[j][2];

#ifndef NDEBUG
		for (int j = 0; j < m_nMarkers; j++)
			qDebug() << "Frame" << i << m_markerNames[j] << m_frames[i].m_markerData[j].x() << m_frames[i].m_markerData[j].y() << m_frames[i].m_markerData[j].z();
#endif
	}// for

	return true;
}// CMotion::readTsvFile


/**
 * @brief Returns the names of the markers.
 * 
 * @return QVector<QString> vector of marker names
 */
QVector<QString> CMotion::getMarkerNames()
{
	return m_markerNames;
} // CMotion::populateTable


/**
 * @brief Returns the total number of frames in the object.
 * 
 * @return int number of frames
 */
int CMotion::getNFrames()
{
	return m_nFrames;
} // CMotion::getNFrames


/**
 * @brief Returns frame data for a specific frame.
 * 
 * @param a_iFrame index of the frame
 * @return QVector<S3dCoords> vector of marker data
 */
QVector<QVector3D> CMotion::getFrameCoords(int a_iFrame)
{
	return m_frames[a_iFrame].m_markerData;
} // CMotion::getFrame


/**
 * @brief Return frames per second value.
 * 
 * @return int frames per second
 */
int CMotion::getFps()
{
	return m_fps;
} // CMotion::getFps


/**
 * @brief Returns the total number of markers in the object.
 * 
 * @return int
 */
int CMotion::getNMarkers()
{
	return m_nMarkers;
} // CMotion::getNMarkers


/**
 * @brief Returns a const reference to the frame data vector.
 * 
 * @return const QVector<CFrame>& Reference to the frame data vector
 */
const QVector<CFrame>& CMotion::getFrameData()
{
	return m_frames;
} // CMotion::getFrameData


/**
 * @brief Display motion data on the GUI.
 * 
 * @param a_table_p Pointer to the GUI table
 */
void CMotion::populate(QTableWidget* a_table_p)
{
	QStringList tableHeaders;

	for (unsigned int i = 0; i < m_markerNames.size(); i++)
		tableHeaders << m_markerNames[i];

	a_table_p->setRowCount(m_nFrames);
	a_table_p->setColumnCount(m_markerNames.size());
	a_table_p->setHorizontalHeaderLabels(tableHeaders);

	QString cellText;
	QTextStream cellStreamer(&cellText);
	cellStreamer.setRealNumberPrecision(1);
	cellStreamer.setRealNumberNotation(QTextStream::FixedNotation);
	QTableWidgetItem* item_p;

	for (int iRow = 0; iRow < m_nFrames; iRow++) {
		for (int iCol = 0; iCol < m_markerNames.size(); iCol++) {
			cellText.clear();
			cellStreamer << m_frames[iRow].m_markerData[iCol].x() << " "
			             << m_frames[iRow].m_markerData[iCol].y() << " "
			             << m_frames[iRow].m_markerData[iCol].z();
			item_p = new QTableWidgetItem(cellText);
			item_p->setFlags(item_p->flags() & ~Qt::ItemIsEditable);
			a_table_p->setItem(iRow, iCol, item_p);
		}// for
	}// for
} // CMotion::populate


/**
 * @brief Resizes the marker buffer per frame.
 * 
 */
void CMotion::resizeBuffer()
{
	// Don't resize if it's the default size.
	if (m_nMarkers != 10)
		for (int i = 0; i < m_nFrames; i++)
			m_frames[i].m_markerData.resize(m_nMarkers);
} // CMotion::resizeBuffer
