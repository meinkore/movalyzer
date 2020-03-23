#ifndef CMOTION_H
#define CMOTION_H

#include <QVector>
#include <QString>
#include <QFile>

#include "cframe.h"

class CAnalysisAbs;


/**
 * @brief Class to store the movement data.
 * 
 */
class CMotion
{
friend class CAnalysisAbs;

public:
	CMotion(QString);
	~CMotion();

	int getNFrames();
	int getFps();
	QVector<QString> getMarkerNames();
	QVector<S3dCoords> getFrameCoords(int);

protected:

private:
	int m_nFrames;
	int m_fps;
	QVector<QString> m_markerNames;
	QVector<CFrame> m_frames;

	void readTsvFile(QString);
}; // CMotion

#endif // CMOTION_H
