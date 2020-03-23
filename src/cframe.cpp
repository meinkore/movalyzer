#include "cframe.h"


/**
 * @brief Default constructor.
 * 
 */
CFrame::CFrame()
{
	m_markerData.resize(10); // TODO : Fix this per the size of markers.
} // CFrame::CFrame


/**
 * @brief Copy constructor.
 * 
 * @param a_obj Object to be copied
 */
CFrame::CFrame(const CFrame& a_obj)
{
	m_markerData.resize(10);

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
