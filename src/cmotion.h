#ifndef CMOTION_H
#define CMOTION_H

#include <vector>

#include <QString>
#include <QFile>

#include "cframe.h"


/**
 * @brief Class to store the movement data.
 * 
 */
class CMotion
{
public:
	   CMotion(QString);
	   ~CMotion();

	std::vector<std::string> getMarkerNames();
	int getNFrames();
	std::vector<S3dCoords> getFrameCoords(int);

protected:
	int m_nFrames;
	int m_fps;
	std::vector<std::string> m_markerNames;
	std::vector<CFrame> m_frames;

private:
	std::string m_fileName;

	void readTsvFile();
}; // CMotion

#endif // CMOTION_H
