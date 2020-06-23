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
