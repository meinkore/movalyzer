#include <cmath>

#include <QDebug>

#include "cgapanalysis.h"


/**
 * @brief Default constructor.
 * 
 * @param a_motion_p Pointer to the data to be analyzed
 */
CGapAnalysis::CGapAnalysis(CMotion* a_motion_p)
	:CAnalysisAbs(a_motion_p)
{
	m_results.resize(m_nFrames);
} // CGapAnalysis::CGapAnalysis


/**
 * @brief Default destructor.
 * 
 */
CGapAnalysis::~CGapAnalysis()
{
} // CGapAnalysis::~CGapAnalysis


/**
 * @brief Function to perform the analysis.
 * 
 */
void CGapAnalysis::analyze()
{
	m_marker1 = 3;
	m_marker2 = 5;

	for (int i = 0; i < m_nFrames; i++) {
		m_results[i].iFrame = i;
		m_results[i].gap = sqrt(pow((m_frames_r[i].m_markerData[m_marker1].x() - m_frames_r[i].m_markerData[m_marker2].x()), 2) +
		                        pow((m_frames_r[i].m_markerData[m_marker1].y() - m_frames_r[i].m_markerData[m_marker2].y()), 2) +
		                        pow((m_frames_r[i].m_markerData[m_marker1].z() - m_frames_r[i].m_markerData[m_marker2].z()), 2));

		qDebug() << m_results[i].iFrame << m_results[i].gap;
	}// for

} // CGapAnalysis::analyze


/**
 * @brief Function to plot the results.
 * 
 */
void CGapAnalysis::plot()
{

} // CGapAnalysis::plot


/**
 * @brief Function to save the results.
 * 
 */
void CGapAnalysis::saveResults()
{

} // CGapAnalysis::saveResults
