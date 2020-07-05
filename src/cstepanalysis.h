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
