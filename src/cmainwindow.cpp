#include <QMessageBox>
#include <QSettings>

#include <qwt_plot_picker.h>
#include <qwt_picker_machine.h>
#include <qwt_plot_magnifier.h>
#include <qwt_plot_zoomer.h>
#include <qwt_plot_panner.h>

#include "cmainwindow.h"


/**
 * @brief Default constructor.
 * 
 * @param parent Pointer to the parent object.
 */
CMainWindow::CMainWindow(QWidget* a_parent_p)
	:QMainWindow(a_parent_p), m_motion_p(nullptr), m_analysis_p(nullptr)
{
	setupUi(this);

	// Load settings.
	m_settings_p = new QSettings(QSettings::IniFormat, QSettings::UserScope, "OIST", "Movalyzer");
	loadSettings();

// Graph setup.
	QwtPlotPicker* picker_p = new QwtPlotPicker(m_uiPltResults_p->canvas());
	picker_p->setStateMachine(new QwtPickerClickPointMachine);
	connect(picker_p, SIGNAL(appended(QPointF)), this, SLOT(onPickerAppended(QPointF)));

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
	* Holding left mouse button and moving the mouse pans the graph.
	*/
	QwtPlotPanner* panner_p = new QwtPlotPanner(m_uiPltResults_p->canvas());
	panner_p->setMouseButton(Qt::LeftButton);
	panner_p->setCursor(QCursor(Qt::ClosedHandCursor));

	// Graph area selection setup.
	/**
	* Area selection with middle mouse zooms into the selected area.
	*/
	QwtPlotZoomer* zoomer_p = new QwtPlotZoomer(m_uiPltResults_p->canvas());
    zoomer_p->setMousePattern(QwtEventPattern::MouseSelect1, Qt::MiddleButton);
    zoomer_p->setMousePattern(QwtEventPattern::MouseSelect2, Qt::MiddleButton, Qt::ControlModifier);
    zoomer_p->setMousePattern(QwtEventPattern::MouseSelect3, Qt::MiddleButton, Qt::ShiftModifier);

	// File menu.
	connect(m_uiActOpenFile_p, &QAction::triggered, this, &CMainWindow::onActOpenFileTriggered);
	connect(m_uiActCloseFile_p, &QAction::triggered, this, &CMainWindow::onActCloseFileTriggered);
	connect(m_uiActSaveAnalysis_p, &QAction::triggered, this, &CMainWindow::onActSaveAnalysisTriggered);
	connect(m_uiActQuit_p, &QAction::triggered, this, &CMainWindow::onActQuitTriggered);

	// Analysis menu.
	connect(m_uiActGapAnalysis_p, &QAction::triggered, this, &CMainWindow::onActGapAnalysisTriggered);

	// Help menu.
	connect(m_uiActAbout_p, &QAction::triggered, this, &CMainWindow::onActAboutTriggered);

	// Help menu.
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
		delete m_analysis_p;
		m_uiPltResults_p->detachItems();
	}// if

	delete m_settings_p;
} // CMainWindow::~CMainWindow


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

		if(m_motion_p->readFile())
			m_motion_p->populate(m_uiTblData_p);
		else
			delete m_motion_p;
	}// if
} // CMainWindow::onActOpenFileTriggered


/**
 * @brief File->Close menu item.
 * 
 */
void CMainWindow::onActCloseFileTriggered()
{
	if (m_analysis_p) {
		delete m_analysis_p;
		m_analysis_p = nullptr;
		m_uiPltResults_p->detachItems();
		m_uiPltResults_p->replot();
	}// if

	if (m_motion_p) {
		delete m_motion_p;
		m_motion_p = nullptr;
		m_uiTblData_p->setRowCount(0);
		m_uiTblResults_p->setRowCount(0);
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
 * @brief Analyze->Gap Analysis menu item.
 * 
 */
void CMainWindow::onActGapAnalysisTriggered()
{
	if (m_analysis_p)
		delete m_analysis_p;

	m_analysis_p = new CGapAnalysis(m_motion_p);
	m_analysis_p->analyze();
	m_analysis_p->populate(m_uiTblResults_p);
	m_analysis_p->plot(m_uiPltResults_p);
} // CMainWindow::onActGapAnalysisTriggered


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


void CMainWindow::onPickerAppended(QPointF a_point)
{
	qDebug() << a_point.x() << a_point.y();
} // CMainWindow::onPickerAppended


/**
 * @brief Load application settings.
 * 
 */
void CMainWindow::loadSettings()
{
	m_filePath = m_settings_p->value("data/path", QDir::homePath()).toString();
} // CMainWindow::loadSettings


/**
 * @brief Save application settings.
 * 
 */
void CMainWindow::saveSettings()
{
	m_settings_p->setValue("data/path", m_filePath);
} // CMainWindow::saveSettings
