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

#ifndef CSPEEDANALYSIS_H
#define CSPEEDANALYSIS_H

#include <QVector>
#include <QDebug>

#include "canalysisabs.h"
#include "cmotion.h"


enum EMarkerOption
{
	DISCARD_MARKER,
	DISCARD_FRAME,
	CONSIDER_ZERO
}; // EMarkerOption


/**
 * @brief Class to detect the speed of the mouse in various directions.
 * 
 * Speed is computed by finding the center of the markers first and then
 * checking which directions it moves provided that the forward and back
 * markers on the mouse is selected by user input.
 */
class CSpeedAnalysis
	:public CAnalysisAbs
{
public:
	CSpeedAnalysis(CMotion*);
	virtual ~CSpeedAnalysis();

	virtual void saveResults(QString);
	virtual void plot(QwtPlot*);
	virtual void populate(QTableWidget*);
	virtual bool analyze();
	virtual void loadSettings(QSettings*) override;
	virtual void saveSettings(QSettings*) override;

	QVector<QString> getMarkerNames();
	QVector<unsigned int> getMarkerIndexes();
	int getFrameSkip();
	double getThreshold();
	EMarkerOption getMarkerOption();
	void setMarkerIndexes(unsigned int, unsigned int, unsigned int, unsigned int);
	void setFrameSkip(int);
	void setThreshold(double);
	void setMarkerOption(EMarkerOption);

protected:
	// These 4 member varialbles are 4 corner indexes for the markers vector.
	// They specify the direction by marking the corners of the mouse.
	unsigned int m_frontLeft;
	unsigned int m_frontRight;
	unsigned int m_backLeft;
	unsigned int m_backRight;
	int m_frameSkip; // Number of frames to average.
	double m_threshold; // Threshold magnitude value to determine the parallelism of the vectors.
	EMarkerOption m_markerOption;
	QVector<QVector3D> m_markerCenters;
	QVector<QVector3D> m_forwardVectors;
	QVector<QVector3D> m_crossProducts;
	QVector<QPair<int, double>> m_distances;
	QVector<QPair<int, double>> m_speeds;

	void computeMarkerCenters();
	void computeForwardVectors();
	void computeCrossProducts();
	void computeForwardMovement();
	void computeForwardSpeed();
	const QVector<QPointF> getResultsVector(QVector<QPair<int, double>>);
}; // CSpeedAnalysis

#endif // CSPEEDANALYSIS_H
