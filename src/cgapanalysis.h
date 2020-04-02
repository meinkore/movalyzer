#ifndef CGAPANANLYSIS_H
#define CGAPANANLYSIS_H

#include "canalysisabs.h"
#include "cmotion.h"

class QTableWidget;
class QGraphicsView;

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
	virtual void plot(QGraphicsView*);
	virtual void saveResults();
	QVector<QString> getMarkerNames();
	void setMarkers(int, int);

private:
	int m_marker1;
	int m_marker2;
	QVector<SGap> m_results;
}; // CGapAnalysis

#endif // CGAPANANLYSIS_H
