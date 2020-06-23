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
