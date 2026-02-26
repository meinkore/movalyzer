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
#include <qwt_plot_canvas.h>
#include <qwt_legend.h>
#include <qwt_plot_grid.h>
#include <qwt_plot_curve.h>
#include <qwt_symbol.h>

#include "cgapanalysis.h"
#include "cmarkerselectdialog.h"


/**
 * @brief Default constructor.
 * 
 * @param a_motion_p Pointer to the data to be analyzed
 */
CGapAnalysis::CGapAnalysis(CMotion* a_motion_p)
	:CAnalysisAbs(a_motion_p), m_marker1(-1), m_marker2(-1)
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
 * @brief This function performs the analysis by finding the distance between the 2 points in 3d space.
 * Points are stored as vectors and vector arithmetic is applied when finding the distance.
 * 
 */
bool CGapAnalysis::analyze()
{
	CMarkerSelectDialog markerSelect(this);
	markerSelect.show();

	if (markerSelect.exec() == QDialog::Accepted) {
		if (m_marker1 >= 0 && m_marker1 >= 0) {
			for (int i = 0; i < m_nFrames; i++) {
				m_results[i].iFrame = i;
				m_results[i].gap = m_frames_r[i].m_markerData[m_marker1].distanceToPoint(m_frames_r[i].m_markerData[m_marker2]);

				qDebug() << m_results[i].iFrame << m_results[i].gap;
			}// for

			return true;
		}// if
		else
			return false;
	}// if
	else
		return false;
} // CGapAnalysis::analyze


/**
 * @brief Member function to list the results.
 * 
 * @param a_resultsTable_p Pointer to the table
 */
void CGapAnalysis::populate(QTableWidget* a_resultsTable_p)
{
	a_resultsTable_p->setRowCount(m_results.size());
	a_resultsTable_p->setColumnCount(1);

	QStringList headers;
	headers << QString("Gap"); // TODO: Also display marker IDs.
	a_resultsTable_p->setHorizontalHeaderLabels(headers);
	QTableWidgetItem* item_p;

	for (int iRow = 0; iRow < m_results.size(); iRow++) {
		item_p = new QTableWidgetItem(QString::number(m_results[iRow].gap, 'f', 4));
		item_p->setFlags(item_p->flags() & ~Qt::ItemIsEditable);
		a_resultsTable_p->setItem(iRow, 0, item_p);
	}// for
} // CGapAnalysis::populate


/**
 * @brief Member function to plot the results.
 * 
 * @param a_resultsGraph_p Pointer to the graphics
 */
void CGapAnalysis::plot(QwtPlot* a_resultsGraph_p)
{
	a_resultsGraph_p->setTitle(QString::fromUtf8("Gap between chosen points"));
	a_resultsGraph_p->detachItems();

	a_resultsGraph_p->setAxisTitle(QwtPlot::xBottom, QString::fromUtf8("Frame #"));
	a_resultsGraph_p->setAxisScale(QwtPlot::xBottom, 0.0, m_nFrames);
	a_resultsGraph_p->setAxisTitle(QwtPlot::yLeft, QString::fromUtf8("Gap cm?"));

	QwtPlotCurve* resultsPlot_p = new QwtPlotCurve(QString(""));
	resultsPlot_p->setPen(QPen(Qt::white));
	resultsPlot_p->setSamples(getResultsVector());
	resultsPlot_p->attach(a_resultsGraph_p);

	a_resultsGraph_p->replot();
} // CGapAnalysis::plot


/**
 * @brief Member function to save the results in a CSV formatted file.
 * 
 */
void CGapAnalysis::saveResults(QString a_fileName)
{
	QFile outFile(a_fileName);

	if (outFile.open(QFile::WriteOnly | QFile::Truncate)) {
		QTextStream outStream(&outFile);

		// Write header information.
		outStream << "Frame#" << "," << "Gap" << endl;

		// Stream out analysis data.
		for (int i = 0; i < m_results.size(); i++)
			outStream << (m_results[i].iFrame + 1) << "," << m_results[i].gap << endl;

		outFile.close();
	}// if
	else
		qDebug() << "File cannot be opened:" << a_fileName;
} // CGapAnalysis::saveResults


/**
 * @brief Returns the marker names as a vector.
 * 
 * @return QVector<QString> Vector of marker names
 */
QVector<QString> CGapAnalysis::getMarkerNames()
{
	return m_markerNames;
} // CGapAnalysis::getMarkerNames


/**
 * @brief Set which markers will be used for analysis.
 * 
 * @param a_marker1 Marker 1
 * @param a_marker2 Marker 2
 */
void CGapAnalysis::setMarkers(int a_marker1, int a_marker2)
{
	m_marker1 = a_marker1;
	m_marker2 = a_marker2;
} // CGapAnalysis::setMarkers


/**
 * @brief Returns the analysis results as a QPointF vector.
 * 
 * @return const QVector<QPointF>& Reference to the results vector
 */
const QVector<QPointF> CGapAnalysis::getResultsVector()
{
	QVector<QPointF> results(m_results.size());

	for (int i = 0; i < m_results.size(); i++) {
		results[i].rx() = m_results[i].iFrame;
		results[i].ry() = m_results[i].gap;
	}// for

	return results;
} // CGapAnalysis::getResultsVector
