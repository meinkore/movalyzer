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
#include "cvideoprocessor.h"

class QSettings;
class QwtPlotMarker;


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
	void onActAboutTriggered();
	void closeEvent(QCloseEvent*) override;

	// Media control functions.
	void onPlayClicked();
	void onStopClicked();
	void onPlayRangeClicked();
	void onPlayAnalysisClicked();

	// Plot functions.
	void onPickerAppended(QPointF);
	void onPickerSelected(QRectF);

private:
	CMotion* m_motion_p;
	CAnalysisAbs* m_analysis_p;
	QSettings* m_settings_p;
	QString m_filePath;
	QString m_videoPath;

	QwtPlotMarker* m_marker1_p;
	QwtPlotMarker* m_marker2_p;

	CVideoProcessor* m_video_p;

	void loadSettings();
	void saveSettings();
}; // CMainWindow

#endif // C_MAINWINDOW_H
