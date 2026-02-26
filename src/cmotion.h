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
