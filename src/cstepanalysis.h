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

#ifndef CSTEPANALYSIS_H
#define CSTEPANALYSIS_H

#include <QVector>
#include <QDebug>

#include "cspeedanalysis.h"
#include "cmotion.h"


/**
 * @brief Class to detect the steps the mouse takes.
 * 
 * The method used here is to find the center of the markers
 * and try to detect the forward movement.
 * Markers pointing forward and backward must be supplied by
 * the user.
 */
class CStepAnalysis
	:public CSpeedAnalysis
{
public:
	CStepAnalysis(CMotion*);
	virtual ~CStepAnalysis();

	virtual void saveResults(QString);
	virtual void plot(QwtPlot*);
	virtual void populate(QTableWidget*);
	virtual bool analyze();
	virtual void loadSettings(QSettings*) override;
	virtual void saveSettings(QSettings*) override;
	virtual QVector<QPair<int, int>> getResults() override;

	void detectSteps();
	double getSkipTimeGap();
	void setSkipTimeGap(double);
	int getMinStepLength();
	void setMinStepLength(int);

protected:
	double m_skipTimeGap;
	int m_minStepLength;
	QVector<QPair<int, int>> m_steps;

	QVector<QPointF> convertStepsIntoPoints(QVector<QPair<int, int>>);
}; // CStepAnalysis

#endif // CSTEPANALYSIS_H
