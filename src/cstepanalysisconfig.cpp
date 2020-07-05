#include "cstepanalysisconfig.h"


/**
 * @brief Default constructor.
 * 
 * @param a_analysis_p Pointer to analysis class
 * @param a_parent_p Pointer to parent object
 */
CStepAnalysisConfig::CStepAnalysisConfig(CStepAnalysis* a_analysis_p, QWidget* a_parent_p)
	:CSpeedAnalysisConfig(dynamic_cast<CSpeedAnalysis*>(a_analysis_p), a_parent_p), m_stepAnalysis_p(a_analysis_p)
{
	// Setup the UI.
	// Add extra parameters on top of the speed configuration dialog.
	m_uiLblSkipTimeGap_p = new QLabel("Skip Time Gap (ms)");
	m_uiVbxOptionLayout_p->insertWidget(5, m_uiLblSkipTimeGap_p);

	m_uiSpnSkipTimeGap_p = new QDoubleSpinBox();
	m_uiSpnSkipTimeGap_p->setValue(m_stepAnalysis_p->getSkipTimeGap());
	m_uiSpnSkipTimeGap_p->setSingleStep(.1);
	m_uiSpnSkipTimeGap_p->setMaximum(1000);
	m_uiVbxOptionLayout_p->insertWidget(6, m_uiSpnSkipTimeGap_p);

	m_uiLblMinStep_p = new QLabel("Minimum Step Length");
	m_uiVbxOptionLayout_p->insertWidget(7, m_uiLblMinStep_p);

	m_uiSpnMinStep_p = new QSpinBox();
	m_uiSpnMinStep_p->setValue(m_stepAnalysis_p->getMinStepLength());
	m_uiSpnMinStep_p->setSingleStep(10);
	m_uiSpnMinStep_p->setMaximum(1000);
	m_uiVbxOptionLayout_p->insertWidget(8, m_uiSpnMinStep_p);
} // CStepAnalysisConfig::CStepAnalysisConfig


/**
 * @brief Default destructor.
 * 
 */
CStepAnalysisConfig::~CStepAnalysisConfig()
{
} // CStepAnalysisConfig::~CStepAnalysisConfig


/**
 * @brief Get selected markers from the dialog when OK button is clicked.
 * 
 */
void CStepAnalysisConfig::onDialogAccepted()
{
	CSpeedAnalysisConfig::onDialogAccepted();

	m_stepAnalysis_p->setSkipTimeGap(m_uiSpnSkipTimeGap_p->value());
	m_stepAnalysis_p->setMinStepLength(m_uiSpnMinStep_p->value());

	qDebug() << m_uiSpnSkipTimeGap_p->value();
	qDebug() << m_uiSpnMinStep_p->value();
} // CStepAnalysis::onDialogAccepted
