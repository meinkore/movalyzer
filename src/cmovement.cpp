#include <iostream>
#include <sstream>

#include <libfccp/csv.h>
#include "cmovement.h"


/**
 * @brief Default constructor.
 * 
 * @param a_filename Input filename
 */
CMovement::CMovement(QString a_filename)
	:m_fileName(a_filename.toStdString())
{
	readTsvFile();

//	m_frames.push_back(*(new CFrame));
//	m_frames[0].m_markerData[0].x;
} // CMovement::CMovement


/**
 * @brief Default destructor.
 * 
 */
CMovement::~CMovement()
{

} // CMovement::CMovement


/**
 * @brief Reads the marker data from the file.
 * 
 */
void CMovement::readTsvFile()
{
	io::CSVReader<30, io::trim_chars<>, io::no_quote_escape<'\t'>> inFile(m_fileName);
//	float a0, a1, a2, b0, b1, b2, c0, c1, c2, d0, d1, d2, e0, e1, e2, f0, f1, f2, g0, g1, g2, h0, h1, h2, i0, i1, i2, j0, j1, j2;
	std::string tmp;


// Parse file header for information.
	// Read total number of frames information.
	std::istringstream nFramesSs(inFile.next_line());
	nFramesSs >> tmp >> m_nFrames; // Get total number of frames in the file.
#ifndef NDEBUG
	std::cout << m_nFrames << std::endl;
#endif //NDEBUG

	for (int i = 2; i > 0; i--) { // Skip unused (for now) lines of information.
		inFile.next_line();
	}// for

	// Read frames per second data.
	std::istringstream fpsSs(inFile.next_line());
	fpsSs >> tmp >> m_fps; // Get frames per second.
#ifndef NDEBUG
	std::cout << m_fps << std::endl;
#endif //NDEBUG

	for (int i = 5; i > 0; i--) { // Skip more unused (for now) lines of information.
		inFile.next_line();
	}// for

	// Read the marker data.
	std::istringstream markerNamesSs(inFile.next_line());
	markerNamesSs >> tmp; // Skip definition.

	for (int i = 10; i > 0; i--) { // Loop through the marker names.
		markerNamesSs >> tmp;
		m_markerNames.push_back(tmp);
#ifndef NDEBUG
		std::cout << tmp << std::endl;
#endif //NDEBUG
	}// for

	// Read frame data.
	m_frames.resize(m_nFrames);
	for (int i = 0; i < m_nFrames; i++) { // Read the marker data into frame object.
		m_frames[i].m_iFrame = i;
		inFile.read_row(m_frames[i].m_markerData[0].x, m_frames[i].m_markerData[0].y, m_frames[i].m_markerData[0].z,
						m_frames[i].m_markerData[1].x, m_frames[i].m_markerData[1].y, m_frames[i].m_markerData[1].z,
						m_frames[i].m_markerData[2].x, m_frames[i].m_markerData[2].y, m_frames[i].m_markerData[2].z,
						m_frames[i].m_markerData[3].x, m_frames[i].m_markerData[3].y, m_frames[i].m_markerData[3].z,
						m_frames[i].m_markerData[4].x, m_frames[i].m_markerData[4].y, m_frames[i].m_markerData[4].z,
						m_frames[i].m_markerData[5].x, m_frames[i].m_markerData[5].y, m_frames[i].m_markerData[5].z,
						m_frames[i].m_markerData[6].x, m_frames[i].m_markerData[6].y, m_frames[i].m_markerData[6].z,
						m_frames[i].m_markerData[7].x, m_frames[i].m_markerData[7].y, m_frames[i].m_markerData[7].z,
						m_frames[i].m_markerData[8].x, m_frames[i].m_markerData[8].y, m_frames[i].m_markerData[8].z,
						m_frames[i].m_markerData[9].x, m_frames[i].m_markerData[9].y, m_frames[i].m_markerData[9].z
		);

#ifndef NDEBUG
		std::cout << m_frames[i].m_markerData[0].x << ',' << m_frames[i].m_markerData[0].y << ',' << m_frames[i].m_markerData[0].z << ','
				  << m_frames[i].m_markerData[1].x << ',' << m_frames[i].m_markerData[1].y << ',' << m_frames[i].m_markerData[1].z << ','
				  << m_frames[i].m_markerData[2].x << ',' << m_frames[i].m_markerData[2].y << ',' << m_frames[i].m_markerData[2].z << ','
				  << m_frames[i].m_markerData[3].x << ',' << m_frames[i].m_markerData[3].y << ',' << m_frames[i].m_markerData[3].z << ','
				  << m_frames[i].m_markerData[4].x << ',' << m_frames[i].m_markerData[4].y << ',' << m_frames[i].m_markerData[4].z << ','
				  << m_frames[i].m_markerData[5].x << ',' << m_frames[i].m_markerData[5].y << ',' << m_frames[i].m_markerData[5].z << ','
				  << m_frames[i].m_markerData[6].x << ',' << m_frames[i].m_markerData[6].y << ',' << m_frames[i].m_markerData[6].z << ','
				  << m_frames[i].m_markerData[7].x << ',' << m_frames[i].m_markerData[7].y << ',' << m_frames[i].m_markerData[7].z << ','
				  << m_frames[i].m_markerData[8].x << ',' << m_frames[i].m_markerData[8].y << ',' << m_frames[i].m_markerData[8].z << ','
				  << m_frames[i].m_markerData[9].x << ',' << m_frames[i].m_markerData[9].y << ',' << m_frames[i].m_markerData[9].z << std::endl;
#endif //NDEBUG
	}// for

}// CMovement::readTsvFile


/**
 * @brief Returns the names of the markers.
 * 
 * @return std::vector<std::string> vector of marker names
 */
std::vector<std::string> CMovement::getMarkerNames()
{
	return m_markerNames;
} // CMovement::populateTable


/**
 * @brief Returns the total number of frames in the object.
 * 
 * @return int number of frames
 */
int CMovement::getNFrames()
{
	return m_nFrames;
} // CMovement::getNFrames


/**
 * @brief Return frame data for a specific frame.
 * 
 * @param a_iFrame index of the frame
 * @return std::vector<S3dCoords> vector of marker data
 */
std::vector<S3dCoords> CMovement::getFrameCoords(int a_iFrame)
{
	return m_frames[a_iFrame].m_markerData;
} // CMovement::getFrame
