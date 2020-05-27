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
	virtual void analyze();

protected:
	QVector<QVector3D> m_markerCenters;

	void computeMarkerCenters(EMarkerOption);
}; // CSpeedAnalysis

#endif // CSPEEDANALYSIS_H
