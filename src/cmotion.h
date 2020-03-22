#ifndef CMOTION_H
#define CMOTION_H

#include <QVector>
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
	QVector<S3dCoords> getFrameCoords(int);

protected:

private:
	int m_nFrames;
	int m_fps;
	std::vector<std::string> m_markerNames;
	QVector<CFrame> m_frames;

	void readTsvFile(QString);
}; // CMotion

#endif // CMOTION_H
