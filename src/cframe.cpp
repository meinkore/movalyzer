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
