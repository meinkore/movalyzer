#include "cframe.h"


/**
 * @brief Default constructor.
 * 
 * @param a_size Number of markers
 */
CFrame::CFrame(int a_size)
	:m_markerData(a_size)
{
} // CFrame::CFrame


/**
 * @brief Copy constructor.
 * 
 * @param a_obj Object to be copied
 */
CFrame::CFrame(const CFrame& a_obj)
	:m_markerData(a_obj.m_markerData.size())
{
	m_iFrame = a_obj.m_iFrame;
	m_markerData = a_obj.m_markerData;
} // CFrame::CFrame


/**
 * @brief Default destructor.
 * 
 */
CFrame::~CFrame()
{

} // CFrame::CFrame
