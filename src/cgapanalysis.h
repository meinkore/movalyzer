#ifndef CGAPANANLYSIS_H
#define CGAPANANLYSIS_H

#include <QVector>
#include <QDebug>

#include "canalysisabs.h"
#include "cmotion.h"

//Forward declerations
class QTableWidget;
class QwtPlot;


struct SGap
{
	int iFrame;
	double gap;
}; // SGap


/**
 * @brief Class to analyze the gap between any 2 markers.
 * 
 */
class CGapAnalysis
	:public CAnalysisAbs
{
public:
	CGapAnalysis(CMotion*);
	virtual ~CGapAnalysis();
	virtual void analyze();
	virtual void populate(QTableWidget*);
	virtual void plot(QwtPlot*);
	virtual void saveResults(QString);
	QVector<QString> getMarkerNames();
	void setMarkers(int, int);
	const QVector<QPointF> getResultsVector();

private:
	int m_marker1;
	int m_marker2;
	QVector<SGap> m_results;
}; // CGapAnalysis

#endif // CGAPANANLYSIS_H
