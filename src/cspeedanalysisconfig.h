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
