#include "canalysisabs.h"


/**
 * @brief Default constructor.
 * 
 */
CAnalysisAbs::CAnalysisAbs(CMotion* a_motion_p)
{
// Copy data to internal variables for analysis.
	m_nFrames = a_motion_p->m_nFrames;
	m_fps = a_motion_p->m_fps;
	m_markerNames = a_motion_p->m_markerNames;
	m_frames = a_motion_p->m_frames;
}// CAnalysisAbs::CAnalysisAbs


/**
 * @brief Default destructor.
 * 
 */
CAnalysisAbs::~CAnalysisAbs()
{
}// CAnalysisAbs::~CAnalysisAbs
