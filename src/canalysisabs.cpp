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
