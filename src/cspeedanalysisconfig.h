#ifndef CSPEEDANALYSISCONFIG_H
#define CSPEEDANALYSISCONFIG_H

#include <QDialog>
#include <QButtonGroup>

#include "ui_cspeedanalysisconfig.h"
#include "cspeedanalysis.h"


/**
 * @brief Speed Analysis Configuration Dialog class.
 * 
 * This class provides a dialog to select the directional markers
 * and configure some other parameters required for speed analysis.
 */
class CSpeedAnalysisConfig
	:public QDialog, protected Ui::CSpeedAnalysisConfig
{
	Q_OBJECT

public:
    CSpeedAnalysisConfig(CSpeedAnalysis*, QWidget* = nullptr);
    virtual ~CSpeedAnalysisConfig();

protected slots:
	virtual void onDialogAccepted();

protected:
	// Button groups are used to determine which radio button is checked.
	QButtonGroup m_markerGroupFL;
	QButtonGroup m_markerGroupFR;
	QButtonGroup m_markerGroupBL;
	QButtonGroup m_markerGroupBR;
	QButtonGroup m_markerGroupMO;

	void setupMarkers();
	QVector<QString> m_markerNames;

private:
	CSpeedAnalysis* m_speedAnalysis_p;
}; // CSpeedAnalysisConfig

#endif // CSPEEDANALYSISCONFIG_H
