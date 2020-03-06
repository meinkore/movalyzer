#ifndef CMOVEMENT_H
#define CMOVEMENT_H

#include <vector>

#include <QString>
#include <QFile>

#include "cframe.h"


/**
 * @brief Class to store the movement data.
 * 
 */
class CMovement
{
public:
	CMovement(QString a_filename);
	~CMovement();

	std::vector<CFrame> m_frames;

private:
	std::string m_fileName;
	int m_nFrames;
	int m_fps;
	std::vector<std::string> m_markerNames;

	void readTsvFile();

}; // CMovement

#endif // CMOVEMENT_H
