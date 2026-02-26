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

#include "canalysisabs.h"


/**
 * @brief Default constructor.
 * 
 */
CAnalysisAbs::CAnalysisAbs(CMotion* a_motion_p)
	:m_frames_r(a_motion_p->getFrameData())
{
// Copy data to internal variables for analysis.
	m_nFrames = a_motion_p->getNFrames();
	m_fps = a_motion_p->getFps();
	m_markerNames = a_motion_p->getMarkerNames();
}// CAnalysisAbs::CAnalysisAbs


/**
 * @brief Default destructor.
 * 
 */
CAnalysisAbs::~CAnalysisAbs()
{
}// CAnalysisAbs::~CAnalysisAbs


/**
 * @brief Returns analysis results if there is any. Returns an empty
 * vector otherwise.
 * 
 * @return QVector<QPair<int, int>>
 */
QVector<QPair<int, int>> CAnalysisAbs::getResults()
{
	return QVector<QPair<int, int>>();
} // CAnalysisAbs::getResults


/**
 * @brief Load the analysis settings.
 * 
 * @param a_settings_p Pointer to settings object
 */
void CAnalysisAbs::loadSettings(QSettings* a_settings_p)
{
} // CAnalysisAbs::loadSettings


/**
 * @brief Save the analysis settings.
 * 
 * @param a_settings_p Pointer to the settings object
 */
void CAnalysisAbs::saveSettings(QSettings* a_settings_p)
{
} // CAnalysisAbs::saveSettings
