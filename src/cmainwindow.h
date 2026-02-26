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

#ifndef C_MAINWINDOW_H
#define C_MAINWINDOW_H

#include <QMainWindow>
#include <QScopedPointer>
#include <QFileDialog>
#include <QDir>
#include <QCloseEvent>
#include <QImage>

#include "ui_cmainwindow.h"
#include "cmotion.h"
#include "cgapanalysis.h"
#include "cspeedanalysis.h"
#include "cstepanalysis.h"
#include "cvideoprocessor.h"

class QSettings;
class QwtPlotMarker;


enum EMenuState
{
	INITIALIZE,
	FILE_LOADED,
	ANALYZED
}; // EMenuState


enum EVideoState
{
	DEACTIVATED,
	STOPPED,
	PLAYING,
	PLAYING_PAUSED,
	PLAYING_REGION,
	PLAYING_REGION_PAUSED,
	PLAYING_RESULTS,
	PLAYING_RESULTS_PAUSED
}; // EIconState


/**
 * @brief Main GUI window class.
 * 
 * This class is responsible for the main GUI style.
 * 
 */
class CMainWindow
	:public QMainWindow, private Ui::CMainWindow
{
	Q_OBJECT

public:
	explicit CMainWindow(QWidget* = nullptr);
	virtual ~CMainWindow() override;

public slots:
	void onFrameReady(QImage, double);

signals:

protected:

private slots:
	// Menu functions.
	void onActOpenFileTriggered();
	void onActCloseFileTriggered();
	void onActSaveAnalysisTriggered();
	void onActQuitTriggered();
	void onActOpenVideoTriggered();
	void onActGapAnalysisTriggered();
	void onActSpeedAnalysisTriggered();
	void onActStepAnalysisTriggered();
	void onActAboutTriggered();
	void closeEvent(QCloseEvent*) override;

	// Media control functions.
	void onPlayClicked();
	void onPlayRangeClicked();
	void onPlayAnalysisClicked();
	void onStopClicked();
	void onPreviousClicked();
	void onNextClicked();

	// Plot functions.
	void onPickerAppended(QPointF);
	void onPickerSelected(QRectF);

private:
	EMenuState m_menuState;
	EVideoState m_videoState;
	CMotion* m_motion_p;
	CAnalysisAbs* m_analysis_p;
	QSettings* m_settings_p;
	QString m_filePath;
	QString m_videoPath;
	int m_iResults;
	QVector<QPair<int, int>> m_results;

	QwtPlotMarker* m_rangeMarker1_p;
	QwtPlotMarker* m_rangeMarker2_p;
	QwtPlotMarker* m_videoMarker_p;

	CVideoProcessor* m_video_p;

	void attachMarkers();
	void removeAnalysis();
	void doAnalyze();
	void setMenuState(EMenuState);
	void setVideoState(EVideoState);
	void setVideoMarkerLocation(int);
	void loadSettings();
	void saveSettings();
}; // CMainWindow

#endif // C_MAINWINDOW_H
