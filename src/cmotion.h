#ifndef CMOTION_H
#define CMOTION_H

#include <QVector>
#include <QString>
#include <QFile>

#include "cframe.h"

class QTableWidget;


/**
 * @brief Class to store the movement data.
 * 
 */
class CMotion
{
public:
	CMotion(QString);
	~CMotion();

	int getNFrames();
	int getFps();
	int getNMarkers();
	QVector<QString> getMarkerNames();
	QVector<QVector3D> getFrameCoords(int);
	const QVector<CFrame>& getFrameData();
	void populate(QTableWidget*);
	bool readFile();

protected:

private:
	int m_nFrames;
	int m_fps;
	int m_nMarkers;
	const QString m_fileName;
	QVector<QString> m_markerNames;
	QVector<CFrame> m_frames;

	bool readTsvFile();
	void resizeBuffer();
}; // CMotion

#endif // CMOTION_H
