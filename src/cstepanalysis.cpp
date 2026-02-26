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

#include <QDebug>
#include <QTableWidget>
#include <QGraphicsView>
#include <QFile>
#include <QTextStream>

#include <qwt_plot.h>
#include <qwt_plot_curve.h>
#include <qwt_legend.h>

#include "cstepanalysis.h"
#include "cstepanalysisconfig.h"


/**
 * @brief Default construtor.
 * 
 * @param a_motion_p Pointer to the data to be analyzed
 */
CStepAnalysis::CStepAnalysis(CMotion* a_motion_p)
	:CSpeedAnalysis(a_motion_p)
{

} // CStepAnalysis::CStepAnalysis


/**
 * @brief Default destructor.
 * 
 */
CStepAnalysis::~CStepAnalysis()
{

} // CStepAnalysis::~CStepAnalysis


/**
 * @brief Member function to save the results in a CSV formatted file.
 * 
 */
void CStepAnalysis::saveResults(QString a_fileName)
{
	QFile outFile(a_fileName);

	if (outFile.open(QFile::WriteOnly | QFile::Truncate)) {
		QTextStream outStream(&outFile);

		// Write header information.
		outStream << "Frame#" << "," << "Distance" << "," << "Speed" << "," << "Step" << endl;

		int j = 0; // This is to index the steps vector as it doesn't include all the frames.

		// Stream out analysis data.
		for (int i = 0; i < m_distances.size(); i++) {
			outStream << m_distances[i].first << ",";
			outStream << m_distances[i].second << "," << m_speeds[i].second << ",";

			if (j != m_steps.size()) { // If there is an entry for the current frame,
				if (m_distances[i].first >= m_steps[j].first && m_distances[i].first <= m_steps[j].second)
					outStream << "1";
				else if (m_distances[i].first > m_steps[j].second)
					j++;
			}// if

			outStream << endl;
		}// for

		outFile.close();
	}// if
	else
		qDebug() << "File cannot be opened:" << a_fileName;
} // CStepAnalysis::saveResults


/**
 * @brief Member function to plot the results.
 * 
 * @param a_resultsGraph_p Pointer to the graphics
 */
void CStepAnalysis::plot(QwtPlot* a_resultsGraph_p)
{
	CSpeedAnalysis::plot(a_resultsGraph_p);

	QwtPlotCurve* stepsPlot_p = new QwtPlotCurve(QString("Steps"));
	stepsPlot_p->setPen(QPen(Qt::blue));
	stepsPlot_p->setStyle(QwtPlotCurve::Steps);
	stepsPlot_p->setSamples(convertStepsIntoPoints(m_steps));
	stepsPlot_p->attach(a_resultsGraph_p);

	a_resultsGraph_p->replot();
} // CStepAnalysis::plot


/**
 * @brief Member function to list the results.
 * 
 * @param a_resultsTable_p Pointer to the table
 */
void CStepAnalysis::populate(QTableWidget* a_resultsTable_p)
{
	CSpeedAnalysis::populate(a_resultsTable_p);
} // CStepAnalysis::populate


/**
 * @brief This function performs the step detection.
 * 
 * Analysis steps in order are:
 * 1- Center of markers are determined,
 * 2- The data is scanned for any forward movement relative to the forward and backward markers provided by the user,
 * 3- Movement is averaged over certain frames and checked for a certain threshold.
 */
bool CStepAnalysis::analyze()
{
	CStepAnalysisConfig stepConfig(this);
	stepConfig.show();

	if (stepConfig.exec() == QDialog::Accepted) {
		computeMarkerCenters();
		computeForwardVectors();
		computeCrossProducts();
		computeForwardMovement();
		computeForwardSpeed();
		detectSteps();
		return true;
	}// if
	else
		return false;
} // CStepAnalysis::analyze


/**
 * @brief Load the step analysis settings.
 * 
 * @param a_settings_p Pointer to the settings object
 */
void CStepAnalysis::loadSettings(QSettings* a_settings_p)
{
	CSpeedAnalysis::loadSettings(a_settings_p);

	m_skipTimeGap = a_settings_p->value("stepAnalysis/skipTimeGap", 1).toDouble();
	m_minStepLength = a_settings_p->value("stepAnalysis/minStepLength", 10).toInt();
} // CStepAnalysis::loadSettings


/**
 * @brief Save the step analysis settings.
 * 
 * @param a_settings_p Pointer to the settings object
 */
void CStepAnalysis::saveSettings(QSettings* a_settings_p)
{
	CSpeedAnalysis::saveSettings(a_settings_p);

	a_settings_p->setValue("stepAnalysis/skipTimeGap", m_skipTimeGap);
	a_settings_p->setValue("stepAnalysis/minStepLength", m_minStepLength);
} // CStepAnalysis::saveSettings


/**
 * @brief Returns the m_steps vector for the video player.
 * 
 * @return QVector<QPair<int, int>>
 */
QVector<QPair<int, int>> CStepAnalysis::getResults()
{
	return m_steps;
} // CStepAnalysis::getResults


/**
 * @brief This function tries to detect the steps of the mouse
 * by looking for continous forward movement.
 * 
 * The idea here to loop through the forward movement and fill the missing
 * gaps per the m_skipTimeGap variable. It will try to detect the longest range
 * of forward movement taking into account the gaps resulting from missing markers.
 * m_skipTimeGap variable determines the distance that will connect consequent
 * forward movement sectors into one.
 */
void CStepAnalysis::detectSteps()
{
	bool newStep = true;
	int framesPerTimeGap = m_skipTimeGap / 1000 * m_fps; // gap time (ms) / 1000 * frames per second = gap duration in frames
	int stepStartFrame;
	int stepEndFrame;

	for (int i = 0; i < (m_distances.size() - 1); i++) { // Loop through the distances vector,
		if (newStep) { // If it's the start of a new step,
			stepStartFrame = m_distances[i].first; // Initialize the starting frame,
			stepEndFrame = m_distances[i].first; // Initialize the ending frame,
			framesPerTimeGap = m_skipTimeGap / 1000 * m_fps; // Initialize the gap duration in frames.
			newStep = false; // Clear the new step flag.
		}// if

		if (m_distances[i + 1].first == m_distances[i].first + m_frameSkip) { // If the movement is continous,
			stepEndFrame = m_distances[i + 1].first; // Set the ending frame,
			framesPerTimeGap = m_skipTimeGap / 1000 * m_fps; // Initialize the gap duration in frames,
		}// if
		else { // If the movement is not continous,
			framesPerTimeGap -= m_frameSkip; // Decrease the gap frames counter.

			if (framesPerTimeGap <= 0) { // If the allowed gap is over,
				newStep = true; // Set the new step flag.

				if ((stepEndFrame - stepStartFrame) >= m_minStepLength)
					m_steps.append(QPair<int, int>(stepStartFrame, stepEndFrame)); // Append the start and end frame as a step into the results vector.
			}// if
		}// if
	}// for
} // CStepAnalysis::detectSteps


/**
 * @brief Return skip time gap value.
 * 
 * @return double Skip time gap value
 */
double CStepAnalysis::getSkipTimeGap()
{
	return m_skipTimeGap;
} // CStepAnalysis::getSkipTimeGap


/**
 * @brief Set the value of m_skipTimeGap.
 * 
 * @param a_timeGap New value for m_skipTimeGap
 */
void CStepAnalysis::setSkipTimeGap(double a_skipTimeGap)
{
	m_skipTimeGap = a_skipTimeGap;
} // CStepAnalysis::setSkipTimeGap


/**
 * @brief Return minimum step length value.
 * 
 * @return int Minimum step length value
 */
int CStepAnalysis::getMinStepLength()
{
	return m_minStepLength;
} // CStepAnalysis::getMinStepLength


/**
 * @brief Set the value of m_minStepLength.
 * 
 * @param a_minStepLength New value for m_minStepLength
 */
void CStepAnalysis::setMinStepLength(int a_minStepLength)
{
	m_minStepLength = a_minStepLength;
} // CStepAnalysis::setMinStepLength


QVector<QPointF> CStepAnalysis::convertStepsIntoPoints(QVector<QPair<int, int>> a_steps)
{
	QVector<QPointF> stepPoints;

	for (int i = 0; i < a_steps.size(); i++) {
		if ((a_steps[i].first - 1) >= 0)
			stepPoints.append(QPointF(a_steps[i].first - 1, 0));

		stepPoints.append(QPointF(a_steps[i].first, 10));
		stepPoints.append(QPointF(a_steps[i].second, 10));

		if ((a_steps[i].second + 1) < m_nFrames)
			stepPoints.append(QPointF(a_steps[i].second + 1, 10));

		qDebug() << a_steps[i].first << a_steps[i].second;
	}// for

	return stepPoints;
} // CStepAnalysis::convertStepsIntoPoints
