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

protected:
	// These 4 member varialbles are 4 corner indexes for the markers vector.
	// They specify the direction by marking the corners of the mouse.
	unsigned int m_forwardLeft;
	unsigned int m_forwardRight;
	unsigned int m_backLeft;
	unsigned int m_backRight;
	int m_frameSkip;
	QVector<QVector3D> m_markerCenters;
	QVector<QVector3D> m_forwardVectors;
	QVector<QVector3D> m_crossProducts;

	void computeMarkerCenters(EMarkerOption);
	void computeForwardVectors();
	void computeCrossProducts();
}; // CSpeedAnalysis

#endif // CSPEEDANALYSIS_H
