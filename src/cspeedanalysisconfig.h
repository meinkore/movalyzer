#ifndef CSPEEDANALYSISCONFIG_H
#define CSPEEDANALYSISCONFIG_H

#include <QDialog>
#include <QButtonGroup>

#include "ui_cspeedanalysisconfig.h"
#include "cspeedanalysis.h"


/**
 * @brief Marker Selection Dialog class.
 * 
 * This class provides a dialog to select the markers for analysis.
 * 
 */
class CSpeedAnalysisConfig
	:public QDialog, private Ui::CSpeedAnalysisConfig
{
	Q_OBJECT

public:
    CSpeedAnalysisConfig(CSpeedAnalysis*, QWidget* = nullptr);
    ~CSpeedAnalysisConfig();

private slots:
	void onDialogAccepted();

private:
	// Button groups are used to determine which radio button is checked.
	QButtonGroup m_markerGroupFL;
	QButtonGroup m_markerGroupFR;
	QButtonGroup m_markerGroupBL;
	QButtonGroup m_markerGroupBR;
	QButtonGroup m_markerGroupMO;

	void setupMarkers();
	QVector<QString> m_markerNames;
	CSpeedAnalysis* m_analysis_p;
}; // CSpeedAnalysisConfig

#endif // CSPEEDANALYSISCONFIG_H
