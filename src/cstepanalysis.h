#ifndef CSTEPANALYSIS_H
#define CSTEPANALYSIS_H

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
 * @brief Class to detect the steps the mouse takes.
 * 
 * The method used here is to find the center of the markers
 * and try to detect the forward movement.
 * Markers pointing forward and backward must be supplied by
 * the user.
 */
class CStepAnalysis
	:public CAnalysisAbs
{
public:
	CStepAnalysis(CMotion*);
	virtual ~CStepAnalysis();

	virtual void saveResults(QString);
	virtual void plot(QwtPlot*);
	virtual void populate(QTableWidget*);
	virtual void analyze();

private:
	QVector<QVector3D> m_markerCenters;

	void computeMarkerCenters(EMarkerOption);
}; // CStepAnalysis

#endif // CSTEPANALYSIS_H
