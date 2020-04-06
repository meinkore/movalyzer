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

//	io::CSVReader<30, io::trim_chars<>, io::no_quote_escape<'\t'>> inFile(m_fileName.toStdString());
//	float a0, a1, a2, b0, b1, b2, c0, c1, c2, d0, d1, d2, e0, e1, e2, f0, f1, f2, g0, g1, g2, h0, h1, h2, i0, i1, i2, j0, j1, j2;
	QString tmp;


// Parse file header for information.
	// Read total number of frames information.
	QTextStream nFramesSs(QByteArray(file.readLine()));
	nFramesSs >> tmp >> m_nFrames; // Get total number of frames in the file.
	qDebug() << m_nFrames;

	for (int i = 2; i > 0; i--) { // Skip unused (for now) lines of information.
		file.readLine();
	}// for

	// Read frames per second data.
	QTextStream fpsSs(QByteArray(file.readLine()));
	fpsSs >> tmp >> m_fps; // Get frames per second.
	qDebug() << m_fps;

	for (int i = 5; i > 0; i--) { // Skip more unused (for now) lines of information.
		file.readLine();
	}// for

	// Read the marker data.
	QTextStream markerNamesSs(QByteArray(file.readLine()));
	markerNamesSs >> tmp; // Skip definition.

	for (int i = 10; i > 0; i--) { // Loop through the marker names.
		markerNamesSs >> tmp;
		m_markerNames.push_back(tmp);
		qDebug() << tmp;
	}// for

	// Read frame data.
	m_frames.resize(m_nFrames);
	m_nMarkers = 10;
	for (int i = 0; i < m_nFrames; i++) { // Read the marker data into frame object.
		m_frames[i].m_iFrame = i;
		QTextStream markerData(QByteArray(file.readLine()));

		for (int j = 0; j < m_nMarkers; j++)
			markerData >> m_frames[i].m_markerData[j][0] >> m_frames[i].m_markerData[j][1] >> m_frames[i].m_markerData[j][2];
			
/*		inFile.read_row(m_frames[i].m_markerData[0][0], m_frames[i].m_markerData[0][1], m_frames[i].m_markerData[0][2],
						m_frames[i].m_markerData[1][0], m_frames[i].m_markerData[1][1], m_frames[i].m_markerData[1][2],
						m_frames[i].m_markerData[2][0], m_frames[i].m_markerData[2][1], m_frames[i].m_markerData[2][2],
						m_frames[i].m_markerData[3][0], m_frames[i].m_markerData[3][1], m_frames[i].m_markerData[3][2],
						m_frames[i].m_markerData[4][0], m_frames[i].m_markerData[4][1], m_frames[i].m_markerData[4][2],
						m_frames[i].m_markerData[5][0], m_frames[i].m_markerData[5][1], m_frames[i].m_markerData[5][2],
						m_frames[i].m_markerData[6][0], m_frames[i].m_markerData[6][1], m_frames[i].m_markerData[6][2],
						m_frames[i].m_markerData[7][0], m_frames[i].m_markerData[7][1], m_frames[i].m_markerData[7][2],
						m_frames[i].m_markerData[8][0], m_frames[i].m_markerData[8][1], m_frames[i].m_markerData[8][2],
						m_frames[i].m_markerData[9][0], m_frames[i].m_markerData[9][1], m_frames[i].m_markerData[9][2]
		);
*/
		qDebug() << m_frames[i].m_markerData[0].x() << ',' << m_frames[i].m_markerData[0].y() << ',' << m_frames[i].m_markerData[0].z() << ','
				 << m_frames[i].m_markerData[1].x() << ',' << m_frames[i].m_markerData[1].y() << ',' << m_frames[i].m_markerData[1].z() << ','
				 << m_frames[i].m_markerData[2].x() << ',' << m_frames[i].m_markerData[2].y() << ',' << m_frames[i].m_markerData[2].z() << ','
				 << m_frames[i].m_markerData[3].x() << ',' << m_frames[i].m_markerData[3].y() << ',' << m_frames[i].m_markerData[3].z() << ','
				 << m_frames[i].m_markerData[4].x() << ',' << m_frames[i].m_markerData[4].y() << ',' << m_frames[i].m_markerData[4].z() << ','
				 << m_frames[i].m_markerData[5].x() << ',' << m_frames[i].m_markerData[5].y() << ',' << m_frames[i].m_markerData[5].z() << ','
				 << m_frames[i].m_markerData[6].x() << ',' << m_frames[i].m_markerData[6].y() << ',' << m_frames[i].m_markerData[6].z() << ','
				 << m_frames[i].m_markerData[7].x() << ',' << m_frames[i].m_markerData[7].y() << ',' << m_frames[i].m_markerData[7].z() << ','
				 << m_frames[i].m_markerData[8].x() << ',' << m_frames[i].m_markerData[8].y() << ',' << m_frames[i].m_markerData[8].z() << ','
				 << m_frames[i].m_markerData[9].x() << ',' << m_frames[i].m_markerData[9].y() << ',' << m_frames[i].m_markerData[9].z();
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

	for (int iRow = 0; iRow < m_nFrames; iRow++) {
		for (int iCol = 0; iCol < m_markerNames.size(); iCol++) {
			cellText.clear();
			cellStreamer << "x:" << m_frames[iRow].m_markerData[iCol].x()
			             << " y:" << m_frames[iRow].m_markerData[iCol].y()
			             << " z:" << m_frames[iRow].m_markerData[iCol].z();
			a_table_p->setItem(iRow, iCol, new QTableWidgetItem(cellText));
		}// for
	}// for
} // CMotion::populate
