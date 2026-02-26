/*
 * Movalyzer, an application to analyze movement patterns.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 *
 * Coder: meinkore <metin.ozer@oist.jp>
 */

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
