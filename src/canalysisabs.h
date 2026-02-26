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

#ifndef CANALYSISABS_H
#define CANALYSISABS_H

#include <QString>
#include <QVector>
#include <QSettings>

#include "cmotion.h"

class QTableWidget;
class QSettings;
class QwtPlot;


/**
 * @brief Abstract class for analysis functions.
 */
class CAnalysisAbs
{
public:
	CAnalysisAbs(CMotion*);
	virtual ~CAnalysisAbs();
	virtual bool analyze() = 0;
	virtual void populate(QTableWidget*) = 0;
	virtual void plot(QwtPlot*) = 0;
	virtual void saveResults(QString) = 0;
	virtual QVector<QPair<int, int>> getResults();
	virtual void loadSettings(QSettings*);
	virtual void saveSettings(QSettings*);

protected:
	int m_nFrames;
	int m_fps;
	QVector<QString> m_markerNames;
	const QVector<CFrame>& m_frames_r;

private:
}; // CAnalysisAbs

#endif // CANALYSISABS_H
