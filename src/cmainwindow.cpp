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

#include <QMessageBox>
#include <QSettings>

#include <qwt_plot_picker.h>
#include <qwt_picker_machine.h>
#include <qwt_plot_magnifier.h>
#include <qwt_plot_zoomer.h>
#include <qwt_plot_panner.h>
#include <qwt_plot_marker.h>
#include <qwt_symbol.h>

#include "cmainwindow.h"


/**
 * @brief Default constructor.
 * 
 * @param parent Pointer to the parent object.
 */
CMainWindow::CMainWindow(QWidget* a_parent_p)
	:QMainWindow(a_parent_p), m_motion_p(nullptr), m_analysis_p(nullptr), m_iResults(0)
{
	setupUi(this);

	// Deactivate icons.
	setVideoState(EVideoState::DEACTIVATED);

	// Load settings.
	m_settings_p = new QSettings(QSettings::IniFormat, QSettings::UserScope, "OIST", "Movalyzer");
	loadSettings();

// Graph setup.
	/**
	* Pushing left mouse button while holding shift inserts markers at the borders of the selected area.
	*/
	QwtPlotPicker* picker_p = new QwtPlotPicker(QwtPlot::xBottom, QwtPlot::yLeft, QwtPlotPicker::RectRubberBand, QwtPicker::AlwaysOn, m_uiPltResults_p->canvas());
	picker_p->setStateMachine(new QwtPickerDragRectMachine);
	picker_p->setMousePattern(QwtEventPattern::MouseSelect1, Qt::LeftButton, Qt::ShiftModifier);
	picker_p->setMousePattern(QwtEventPattern::MouseSelect2, Qt::LeftButton, Qt::ShiftModifier);
	picker_p->setMousePattern(QwtEventPattern::MouseSelect3, Qt::LeftButton, Qt::ShiftModifier);
	picker_p->setRubberBandPen(QColor(Qt::darkCyan));
	picker_p->setTrackerPen(QColor(Qt::green));
//	connect(picker_p, SIGNAL(appended(QPointF)), this, SLOT(onPickerAppended(QPointF)));
	connect(picker_p, SIGNAL(selected(QRectF)), this, SLOT(onPickerSelected(QRectF)));

	// Graph zoom setup.
	/**
	* Mouse scroll with NoModifier zooms in/out horizontally.
	* Mouse scroll with ControlModifier zooms in/out vertically.
	*/
	QwtPlotMagnifier* hMagnifier_p = new QwtPlotMagnifier(m_uiPltResults_p->canvas());
	hMagnifier_p->setWheelModifiers(Qt::NoModifier); // Zoom horizontally when no button is pressed.
	hMagnifier_p->setAxisEnabled(Qt::XAxis, false);
	hMagnifier_p->setAxisEnabled(Qt::YAxis, true);
	QwtPlotMagnifier* vMagnifier_p = new QwtPlotMagnifier(m_uiPltResults_p->canvas());
	vMagnifier_p->setWheelModifiers(Qt::ControlModifier); // Zoom vertically when Ctrl is pressed.
	vMagnifier_p->setAxisEnabled(QwtPlot::xBottom, false);
	vMagnifier_p->setAxisEnabled(QwtPlot::yLeft, true);

	// Graph panning setup.
	/**
	* Holding middle mouse button and moving the mouse pans the graph.
	*/
	QwtPlotPanner* panner_p = new QwtPlotPanner(m_uiPltResults_p->canvas());
	panner_p->setMouseButton(Qt::MidButton);
	panner_p->setAxisEnabled(QwtPlot::yRight, false);
	panner_p->setCursor(QCursor(Qt::ClosedHandCursor));

	// Graph area selection setup.
	/**
	* Selecting an area with left mouse button zooms into the selected area.
	*/
	QwtPlotZoomer* zoomer_p = new QwtPlotZoomer(m_uiPltResults_p->canvas());
    zoomer_p->setMousePattern(QwtEventPattern::MouseSelect1, Qt::LeftButton);
    zoomer_p->setMousePattern(QwtEventPattern::MouseSelect2, Qt::LeftButton, Qt::ControlModifier);
    zoomer_p->setMousePattern(QwtEventPattern::MouseSelect3, Qt::LeftButton, Qt::ControlModifier);

// Plot marker setup.
	// Create markers to mark the start and end of the user selected area.
	QwtSymbol* sym1_p = new QwtSymbol(QwtSymbol::VLine, QBrush(Qt::cyan), QPen(Qt::cyan), QSize(5, 5));
	m_rangeMarker1_p = new QwtPlotMarker;
	m_rangeMarker1_p->setSymbol(sym1_p);
	m_rangeMarker1_p->setLineStyle(QwtPlotMarker::VLine);
	m_rangeMarker1_p->hide();

	QwtSymbol* sym2_p = new QwtSymbol(QwtSymbol::VLine, QBrush(Qt::cyan), QPen(Qt::cyan), QSize(5, 5));
	m_rangeMarker2_p = new QwtPlotMarker;
	m_rangeMarker2_p->setSymbol(sym2_p);
	m_rangeMarker2_p->setLineStyle(QwtPlotMarker::VLine);
	m_rangeMarker2_p->hide();

	// Create a marker to mark the current position of the video.
	QwtSymbol* sym3_p = new QwtSymbol(QwtSymbol::Triangle, QBrush(Qt::red), QPen(Qt::red), QSize(5, 5));
	m_videoMarker_p = new QwtPlotMarker;
	m_videoMarker_p->setSymbol(sym3_p);
	m_videoMarker_p->hide();

// Video processor setup.
	// Connect processor frame output to main window.
	m_video_p = new CVideoProcessor(this);
	connect(m_video_p, &CVideoProcessor::frameReady, this, &CMainWindow::onFrameReady);

	// Video control buttons setup.
	connect(m_uiBtnPlay_p, &QPushButton::clicked, this, &CMainWindow::onPlayClicked);
	connect(m_uiBtnPlayR_p, &QPushButton::clicked, this, &CMainWindow::onPlayRangeClicked);
	connect(m_uiBtnPlayA_p, &QPushButton::clicked, this, &CMainWindow::onPlayAnalysisClicked);
	connect(m_uiBtnStop_p, &QPushButton::clicked, this, &CMainWindow::onStopClicked);
	connect(m_uiBtnPrevious_p, &QPushButton::clicked, this, &CMainWindow::onPreviousClicked);
	connect(m_uiBtnNext_p, &QPushButton::clicked, this, &CMainWindow::onNextClicked);

// Menu items setup.
	// File menu.
	connect(m_uiActOpenFile_p, &QAction::triggered, this, &CMainWindow::onActOpenFileTriggered);
	connect(m_uiActCloseFile_p, &QAction::triggered, this, &CMainWindow::onActCloseFileTriggered);
	connect(m_uiActSaveAnalysis_p, &QAction::triggered, this, &CMainWindow::onActSaveAnalysisTriggered);
	connect(m_uiActQuit_p, &QAction::triggered, this, &CMainWindow::onActQuitTriggered);

	// Video menu.
	connect(m_uiActOpenVideo_p, &QAction::triggered, this, &CMainWindow::onActOpenVideoTriggered);

	// Analysis menu.
	connect(m_uiActGapAnalysis_p, &QAction::triggered, this, &CMainWindow::onActGapAnalysisTriggered);
	connect(m_uiActSpeedAnalysis_p, &QAction::triggered, this, &CMainWindow::onActSpeedAnalysisTriggered);
	connect(m_uiActStepAnalysis_p, &QAction::triggered, this, &CMainWindow::onActStepAnalysisTriggered);

	// Help menu.
	connect(m_uiActAbout_p, &QAction::triggered, this, &CMainWindow::onActAboutTriggered);

	// Initialize menu state.
	setMenuState(EMenuState::INITIALIZE);
} // CMainWindow::CMainWindow


/**
 * @brief Default destructor.
 * 
 */
CMainWindow::~CMainWindow()
{
	if (m_motion_p)
		delete m_motion_p;

	if (m_analysis_p) {
		m_analysis_p->saveSettings(m_settings_p);
		delete m_analysis_p;
		m_uiPltResults_p->detachItems();
	}// if

	if (m_video_p)
		delete m_video_p;

	delete m_settings_p;
} // CMainWindow::~CMainWindow


/**
 * @brief Slot for the frame ready signal from the video processor. This function processes the
 * frame and displays it.
 * 
 * @param a_qtFrame Frame in QImage format
 * @param a_msPos Position of the frame in video in milliseconds
 */
void CMainWindow::onFrameReady(QImage a_qtFrame, double a_msPos)
{
	if (a_msPos >= 0) { // If the frame is valid,
		// Display the frame.
		m_uiLbl3dView_p->setAlignment(Qt::AlignCenter);
		m_uiLbl3dView_p->setPixmap(QPixmap::fromImage(a_qtFrame).scaled(m_uiLbl3dView_p->size(), Qt::KeepAspectRatio, Qt::FastTransformation));

		if (m_motion_p) { // If motion data is loaded,
			// Scroll to the current data and highlight the associated row.
			m_uiTblData_p->scrollToItem(m_uiTblData_p->item((int) (a_msPos * m_motion_p->getFps() / 1000), 0), QAbstractItemView::PositionAtCenter);
			m_uiTblData_p->selectRow((int) (a_msPos * m_motion_p->getFps() / 1000));
		}// if

		if (m_analysis_p) { // If there is an analysis,
			setVideoMarkerLocation(a_msPos); // Set the video marker position.
			// Scroll to the current data and highlight the associated row.
			m_uiTblResults_p->scrollToItem(m_uiTblResults_p->item((int) (a_msPos * m_motion_p->getFps() / 1000), 0), QAbstractItemView::PositionAtCenter);
			m_uiTblResults_p->selectRow((int)(a_msPos * m_motion_p->getFps() / 1000));
		}// if
	}// if
	else // If the frame is not valid,
		setVideoState(EVideoState::STOPPED); // Stop.
} // CMainWindow::onFrameReady


/**
 * @brief File->Open menu item.
 * 
 */
void CMainWindow::onActOpenFileTriggered()
{
	QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), m_filePath, tr("TSV Files (*.tsv)"));

	if (!fileName.isEmpty()) {
		m_filePath = QFileInfo(fileName).absolutePath();

		if (m_motion_p)
			delete m_motion_p;

		m_motion_p = new CMotion(fileName);

		if(m_motion_p->readFile()) {
			m_motion_p->populate(m_uiTblData_p);
			setMenuState(EMenuState::FILE_LOADED);
		}// if
		else {
			delete m_motion_p;
			setMenuState(EMenuState::INITIALIZE);
		}// else
	}// if
} // CMainWindow::onActOpenFileTriggered


/**
 * @brief File->Close menu item.
 * 
 */
void CMainWindow::onActCloseFileTriggered()
{
	if (m_analysis_p)
		removeAnalysis();

	if (m_motion_p) {
		delete m_motion_p;
		m_motion_p = nullptr;
		m_uiTblData_p->setRowCount(0);
		m_uiTblResults_p->setRowCount(0);
		setMenuState(EMenuState::INITIALIZE);
	}// if
} // CMainWindow::onActCloseFileTriggered


/**
 * @brief File->Save Analysis menu item.
 * 
 */
void CMainWindow::onActSaveAnalysisTriggered()
{
	QString fileName = QFileDialog::getSaveFileName(this, tr("Save File"), m_filePath, tr("CSV Files (*.csv)"));

	if (!fileName.isEmpty())
		m_filePath = QFileInfo(fileName).absolutePath();

		if (m_analysis_p)
			m_analysis_p->saveResults(fileName);
} // CMainWindow::onActSaveAnalysisTriggered


/**
 * @brief File->Quit menu item.
 * 
 */
void CMainWindow::onActQuitTriggered()
{
	saveSettings();
	QApplication::quit();
} // CMainWindow::onActQuitTriggered


/**
 * @brief Video->Open Video menu item.
 * 
 */
void CMainWindow::onActOpenVideoTriggered()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open Video"), m_videoPath, tr("Video Files (*.avi *.mpg *.mp4)"));

	if (!fileName.isEmpty()) {
		m_videoPath = QFileInfo(fileName).absolutePath();

		if (!m_video_p->loadVideo(fileName)) { // If the video cannot be loaded,
			// Hide the video marker and reset it.
			m_videoMarker_p->hide();
			m_videoMarker_p->setXValue(0);

			// Display a message box about the failure.
			QMessageBox msgBox;
			msgBox.setText("The selected video could not be opened!");
			msgBox.exec();
		}// if
		else { // If the video is loaded,
			setVideoState(EVideoState::STOPPED);

			// Show the video marker and reset it.
			m_videoMarker_p->show();
			m_videoMarker_p->setXValue(0);
		}// else
	}// if
} // CMainWindow::onActOpenVideoTriggered


/**
 * @brief Analyze->Gap Analysis menu item.
 * 
 */
void CMainWindow::onActGapAnalysisTriggered()
{
	if (m_analysis_p)
		removeAnalysis();

	m_analysis_p = new CGapAnalysis(m_motion_p);

	doAnalyze();
} // CMainWindow::onActGapAnalysisTriggered


/**
 * @brief Analyze->Speed Analysis menu item.
 * 
 */
void CMainWindow::onActSpeedAnalysisTriggered()
{
	if (m_analysis_p)
		removeAnalysis();

	m_analysis_p = new CSpeedAnalysis(m_motion_p);

	doAnalyze();
} // CMainWindow::onActSpeedAnalysisTriggered


/**
 * @brief Analyze->Step Analysis menu item.
 * 
 */
void CMainWindow::onActStepAnalysisTriggered()
{
	if (m_analysis_p)
		removeAnalysis();

	m_analysis_p = new CStepAnalysis(m_motion_p);

	doAnalyze();
} // CMainWindow::onActStepAnalysisTriggered


/**
 * @brief Help->About menu item.
 * 
 */
void CMainWindow::onActAboutTriggered()
{
	QMessageBox aboutMsg;
	aboutMsg.setWindowTitle("About Movalyzer");
	aboutMsg.setText("Coded by Metin OZER (OIST)\nFor the amazing people of Yoe Unit of OIST");
	aboutMsg.exec();
} // CMainWindow::onActAboutTriggered


/**
 * @brief This function is called when the user press the 'X' (close) button.
 * 
 * @param a_event_p Event pointer
 */
void CMainWindow::closeEvent(QCloseEvent* a_event_p)
{
	onActQuitTriggered();
} // CMainWindow::closeEvent


/**
 * @brief Video 'Play' button clicked.
 * 
 */
void CMainWindow::onPlayClicked()
{
	switch (m_videoState) {
		case EVideoState::STOPPED:
			setVideoState(EVideoState::PLAYING);
			m_video_p->playFromStart();
			break;

		case EVideoState::PLAYING:
			setVideoState(EVideoState::PLAYING_PAUSED);
			m_video_p->pause();
			break;

		case EVideoState::PLAYING_PAUSED:
			setVideoState(EVideoState::PLAYING);
			m_video_p->play();
			break;

		default:
			break;
	}// switch
} // CMainWindow::onPlayClicked


/**
 * @brief Video 'Play Range' clicked.
 * 
 */
void CMainWindow::onPlayRangeClicked()
{
	switch (m_videoState) {
		case EVideoState::STOPPED:
			if (m_rangeMarker1_p->isVisible()) {
				setVideoState(EVideoState::PLAYING_REGION);
				m_video_p->playRange(m_rangeMarker1_p->xValue() / m_motion_p->getFps() * 1000, m_rangeMarker2_p->xValue() / m_motion_p->getFps() * 1000); // Convert frames to milliseconds.
			}// if

			break;

		case EVideoState::PLAYING_REGION:
			setVideoState(EVideoState::PLAYING_REGION_PAUSED);
			m_video_p->pause();
			break;

		case EVideoState::PLAYING_REGION_PAUSED:
			setVideoState(EVideoState::PLAYING_REGION);
			m_video_p->play();
			break;

		default:
			break;
	}// switch
} // CMainWindow::onPlayRangeClicked


/**
 * @brief Video 'Play Analysis' clicked.
 * 
 */
void CMainWindow::onPlayAnalysisClicked()
{
	switch (m_videoState) {
		case EVideoState::STOPPED:
			setVideoState(EVideoState::PLAYING_RESULTS);
			m_video_p->playRange(((double) m_results[m_iResults].first) / m_motion_p->getFps() * 1000, ((double) m_results[m_iResults].second) / m_motion_p->getFps() * 1000); // Convert frames to milliseconds.
			break;

		case EVideoState::PLAYING_RESULTS:
			setVideoState(EVideoState::PLAYING_RESULTS_PAUSED);
			m_video_p->pause();
			break;

		case EVideoState::PLAYING_RESULTS_PAUSED:
			setVideoState(EVideoState::PLAYING_RESULTS);
			m_video_p->play();
			break;

		default:
			break;
	}// switch
} // CMainWindow::onPlayAnalysisClicked


/**
 * @brief Video 'Stop' button clicked.
 * 
 */
void CMainWindow::onStopClicked()
{
	setVideoState(EVideoState::STOPPED);
	m_video_p->stop();
} // CMainWindow::onStopClicked


/**
 * @brief Video 'Previous' button clicked.
 * 
 */
void CMainWindow::onPreviousClicked()
{
	if (--m_iResults < 0)
		m_iResults = 0;
} // CMainWindow::onPreviousClicked


/**
 * @brief Video 'Next' button clicked.
 * 
 */
void CMainWindow::onNextClicked()
{
	if (++m_iResults == m_results.size())
		m_iResults--;
} // CMainWindow::onNextClicked


/**
 * @brief This slot is called when a point on the graph is clicked.
 * 
 * @param a_point Coordinates of clicked point
 */
void CMainWindow::onPickerAppended(QPointF a_point)
{
	// Delete the markers if there are any.
	m_rangeMarker1_p->hide();
	m_rangeMarker2_p->hide();
	m_uiPltResults_p->replot();

	qDebug() << a_point.x() << a_point.y();
} // CMainWindow::onPickerAppended


/**
 * @brief This slot is called when an area on the plot is selected.
 * 
 * @param a_rect Rectangle matching the selected area
 */
void CMainWindow::onPickerSelected(QRectF a_rect)
{
	if (a_rect.left() == a_rect.right()) { // If the selected area is a point,
		// Hide the markers.
		m_rangeMarker1_p->hide();
		m_rangeMarker2_p->hide();
	}// if
	else {		
		// Set the markers to the left and right coordinates of the selected area.
		m_rangeMarker1_p->show();
		m_rangeMarker1_p->setXValue(a_rect.left());

		m_rangeMarker2_p->show();
		m_rangeMarker2_p->setXValue(a_rect.right());
	}// else

	m_uiPltResults_p->replot();

	qDebug() << m_rangeMarker1_p->xValue();
	qDebug() << m_rangeMarker2_p->xValue();
} // CMainWindow::onPickerSelected


/**
 * @brief Sets the state of the menus depending on the loaded data, analysis etc...
 * 
 * @param a_menuState New state of the menus
 */
void CMainWindow::setMenuState(EMenuState a_menuState)
{
	switch (a_menuState) {
		case EMenuState::INITIALIZE:
			m_uiActCloseFile_p->setEnabled(false);
			m_uiActSaveAnalysis_p->setEnabled(false);
			m_uiMnuAnalyze_p->setEnabled(false);
			break;

		case EMenuState::FILE_LOADED:
			m_uiActCloseFile_p->setEnabled(true);
			m_uiActSaveAnalysis_p->setEnabled(false);
			m_uiMnuAnalyze_p->setEnabled(true);
			break;

		case EMenuState::ANALYZED:
			m_uiActCloseFile_p->setEnabled(true);
			m_uiActSaveAnalysis_p->setEnabled(true);
			m_uiMnuAnalyze_p->setEnabled(true);
			break;

		default:
			break;
	}// switch

	m_menuState = a_menuState;
} // CMainWindow::setMenuState


/**
 * @brief Sets the state of the video player to arrange the state of icons.
 * 
 * @param a_videoState New state of video player
 */
void CMainWindow::setVideoState(EVideoState a_videoState)
{
	switch (a_videoState) { // This switch structure is to set the state of video icons.
		case EVideoState::DEACTIVATED:
			m_uiBtnPlay_p->setDisabled(true);
			m_uiBtnStop_p->setDisabled(true);
			m_uiBtnPlayR_p->setDisabled(true);
			m_uiBtnPlayA_p->setDisabled(true);
			m_uiBtnPrevious_p->setDisabled(true);
			m_uiBtnNext_p->setDisabled(true);
			break;

		case EVideoState::STOPPED:
			m_uiBtnPlay_p->setDisabled(false);
			m_uiBtnStop_p->setDisabled(true);
			m_uiBtnPlayR_p->setDisabled(false);

			if (m_results.size() != 0) {
				m_uiBtnPlayA_p->setDisabled(false);
				m_uiBtnPrevious_p->setDisabled(false);
				m_uiBtnNext_p->setDisabled(false);
			}// if
			else {
				m_uiBtnPlayA_p->setDisabled(true);
				m_uiBtnPrevious_p->setDisabled(true);
				m_uiBtnNext_p->setDisabled(true);
			}// else
			
			break;

		case EVideoState::PLAYING:
			m_uiBtnPlay_p->setDisabled(false);
			m_uiBtnStop_p->setDisabled(false);
			m_uiBtnPlayR_p->setDisabled(true);
			m_uiBtnPlayA_p->setDisabled(true);
			m_uiBtnPrevious_p->setDisabled(true);
			m_uiBtnNext_p->setDisabled(true);
			break;

		case EVideoState::PLAYING_PAUSED:
			m_uiBtnPlay_p->setDisabled(false);
			m_uiBtnStop_p->setDisabled(false);
			m_uiBtnPlayR_p->setDisabled(true);
			m_uiBtnPlayA_p->setDisabled(true);
			m_uiBtnPrevious_p->setDisabled(true);
			m_uiBtnNext_p->setDisabled(true);
			break;

		case EVideoState::PLAYING_REGION:
			m_uiBtnPlay_p->setDisabled(true);
			m_uiBtnStop_p->setDisabled(false);
			m_uiBtnPlayR_p->setDisabled(false);
			m_uiBtnPlayA_p->setDisabled(true);
			m_uiBtnPrevious_p->setDisabled(true);
			m_uiBtnNext_p->setDisabled(true);
			break;

		case EVideoState::PLAYING_REGION_PAUSED:
			m_uiBtnPlay_p->setDisabled(true);
			m_uiBtnStop_p->setDisabled(false);
			m_uiBtnPlayR_p->setDisabled(false);
			m_uiBtnPlayA_p->setDisabled(true);
			m_uiBtnPrevious_p->setDisabled(true);
			m_uiBtnNext_p->setDisabled(true);
			break;

		case EVideoState::PLAYING_RESULTS:
			m_uiBtnPlay_p->setDisabled(true);
			m_uiBtnStop_p->setDisabled(false);
			m_uiBtnPlayR_p->setDisabled(true);
			m_uiBtnPlayA_p->setDisabled(false);
			m_uiBtnPrevious_p->setDisabled(false);
			m_uiBtnNext_p->setDisabled(false);
			break;

		case EVideoState::PLAYING_RESULTS_PAUSED:
			m_uiBtnPlay_p->setDisabled(true);
			m_uiBtnStop_p->setDisabled(false);
			m_uiBtnPlayR_p->setDisabled(true);
			m_uiBtnPlayA_p->setDisabled(false);
			m_uiBtnPrevious_p->setDisabled(false);
			m_uiBtnNext_p->setDisabled(false);
			break;

		default:
			break;
	}// switch

	m_videoState = a_videoState;
} // CMainWindow::setVideoState


/**
 * @brief Attach the markers to the plot.
 * 
 */
void CMainWindow::attachMarkers()
{
	m_rangeMarker1_p->attach(m_uiPltResults_p);
	m_rangeMarker2_p->attach(m_uiPltResults_p);
	m_videoMarker_p->attach(m_uiPltResults_p);
} // CMainWindow::attachMarkers


/**
 * @brief Helper function to reset the analysis results.
 * 
 */
void CMainWindow::removeAnalysis()
{
	m_analysis_p->saveSettings(m_settings_p);
	delete m_analysis_p;
	m_analysis_p = nullptr;
	m_uiPltResults_p->detachItems(QwtPlotItem::Rtti_PlotItem, false); // Markers aren't deleted when detached.
	m_uiPltResults_p->replot();
	m_uiTblResults_p->setRowCount(0);
} // CMainWindow::removeAnalysis


/**
 * @brief Helper function to execute analysis.
 * 
 */
void CMainWindow::doAnalyze()
{
	m_analysis_p->loadSettings(m_settings_p);

	if (m_analysis_p->analyze()) {
		m_analysis_p->populate(m_uiTblResults_p);
		m_analysis_p->plot(m_uiPltResults_p);
		m_results = m_analysis_p->getResults();
		setMenuState(EMenuState::ANALYZED);
		setVideoState(m_videoState);
		attachMarkers();
	}// if
} // CMainWindow::doAnalyze


/**
 * @brief Sets the state of the video player to arrange the state of icons.
 * 
 * @param a_msPos Position in video in milliseconds
 */
void CMainWindow::setVideoMarkerLocation(int a_msPos)
{
	m_videoMarker_p->setXValue(a_msPos * m_motion_p->getFps() / 1000);
	m_uiPltResults_p->replot();
} // CMainWindow::setVideoMarkerLocation


/**
 * @brief Load application settings.
 * 
 */
void CMainWindow::loadSettings()
{
	m_filePath = m_settings_p->value("data/path", QDir::homePath()).toString();
	m_videoPath = m_settings_p->value("video/path", QDir::homePath()).toString();
	this->restoreGeometry(m_settings_p->value("gui/geometry").toByteArray());
	this->restoreState(m_settings_p->value("gui/windowState").toByteArray());
	m_uiSptVMain_p->restoreState(m_settings_p->value("gui/splitterVMain").toByteArray());
	m_uiSptHTop_p->restoreState(m_settings_p->value("gui/splitterHTop").toByteArray());
	m_uiSptHBottom_p->restoreState(m_settings_p->value("gui/splitterHBottom").toByteArray());
} // CMainWindow::loadSettings


/**
 * @brief Save application settings.
 * 
 */
void CMainWindow::saveSettings()
{
	m_settings_p->setValue("data/path", m_filePath);
	m_settings_p->setValue("video/path", m_videoPath);
	m_settings_p->setValue("gui/geometry", this->saveGeometry());
	m_settings_p->setValue("gui/windowState", this->saveState());
	m_settings_p->setValue("gui/splitterVMain", m_uiSptVMain_p->saveState());
	m_settings_p->setValue("gui/splitterHTop", m_uiSptHTop_p->saveState());
	m_settings_p->setValue("gui/splitterHBottom", m_uiSptHBottom_p->saveState());
} // CMainWindow::saveSettings
