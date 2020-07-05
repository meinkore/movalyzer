#ifndef CSTEPANALYSISCONFIG_H
#define CSTEPANALYSISCONFIG_H

#include "cspeedanalysisconfig.h"
#include "cstepanalysis.h"


/**
 * @brief Step Analysis Configuration Dialog class.
 * 
 * This class provides a dialog to select the directional markers
 * and configure some other parameters required for step analysis.
 */
class CStepAnalysisConfig
	:public CSpeedAnalysisConfig
{
public:
    CStepAnalysisConfig(CStepAnalysis*, QWidget* = nullptr);
    virtual ~CStepAnalysisConfig();

protected:
	QLabel* m_uiLblSkipTimeGap_p;
	QDoubleSpinBox* m_uiSpnSkipTimeGap_p;
	QLabel* m_uiLblMinStep_p;
	QSpinBox* m_uiSpnMinStep_p;
	virtual void onDialogAccepted() override;

private:
	CStepAnalysis* m_stepAnalysis_p;
}; // CStepAnalysisConfig

#endif // CSTEPANALYSISCONFIG_H
