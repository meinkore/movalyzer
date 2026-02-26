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

#ifndef CMARKERSELECTDIALOG_H
#define CMARKERSELECTDIALOG_H

#include <QDialog>
#include <QButtonGroup>

#include "ui_cmarkerselectdialog.h"
#include "cgapanalysis.h"


/**
 * @brief Marker Selection Dialog class.
 * 
 * This class provides a dialog to select the markers for analysis.
 * 
 */
class CMarkerSelectDialog
	:public QDialog, private Ui::CMarkerSelectDialog
{
	Q_OBJECT

public:
    CMarkerSelectDialog(CGapAnalysis*, QWidget* = nullptr);
    ~CMarkerSelectDialog();

private slots:
	void onDialogAccepted();

private:
	int m_marker1;
	int m_marker2;
	// Button groups are used to determine which radio button is checked.
	QButtonGroup m_markerGroup1;
	QButtonGroup m_markerGroup2;

	void setupMarkers();
	QVector<QString> m_markerNames;
	CGapAnalysis* m_analysis_p;
}; // CMarkerSelectDialog

#endif // CMARKERSELECTDIALOG_H
