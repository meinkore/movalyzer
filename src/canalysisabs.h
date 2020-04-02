#ifndef CANALYSISABS_H
#define CANALYSISABS_H

#include <QString>
#include <QVector>

#include "cmotion.h"

class QTableWidget;
class QGraphicsView;


/**
 * @brief Abstract class for analysis functions.
 */
class CAnalysisAbs
{
public:
    CAnalysisAbs(CMotion*);
    virtual ~CAnalysisAbs();
	virtual void analyze() = 0;
	virtual void populate(QTableWidget*) = 0;
	virtual void plot(QGraphicsView*) = 0;
	virtual void saveResults() = 0;

protected:
	int m_nFrames;
	int m_fps;
	QVector<QString> m_markerNames;
	const QVector<CFrame>& m_frames_r;

private:
}; // CAnalysisAbs

#endif // CANALYSISABS_H
