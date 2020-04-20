#include "cvideoprocessor.h"


/**
 * @brief Default constructor.
 * 
 * @param a_parent_p Pointer to the parent object
 */
CVideoProcessor::CVideoProcessor(QObject* a_parent_p)
	:QThread(a_parent_p), m_stopped(true)
{
} // CVideoProcessor::CVideoProcessor


/**
 * @brief Default destructor.
 * 
 */
CVideoProcessor::~CVideoProcessor()
{
	m_mutex.lock();
	m_stopped = true;
	m_cap.release();
	m_condition.wakeOne();
	m_mutex.unlock();
	wait();
} // CVideoProcessor::~CVideoProcessor


/**
 * @brief Try to load the video associated with the a_fileName.
 * 
 * @param a_fileName Name of the file
 * @return bool Returns true if successfully opened, false otherwise
 */
bool CVideoProcessor::loadVideo(QString a_fileName)
{
	m_cap.open(a_fileName.toStdString());

	if (m_cap.isOpened()) {
		m_fps = (int) m_cap.get(cv::CAP_PROP_FRAME_COUNT);
		return true;
	}// if
	else
		return false;
} // CVideoProcessor::loadVideo


/**
 * @brief Starts playing the video.
 * 
 */
void CVideoProcessor::play()
{
	if (!isRunning()) {
		if (isStopped())
			m_stopped = false;

		start(NormalPriority);
	}// if
} // CVideoProcessor::play


/**
 * @brief Overriden function to comply with the threading.
 * 
 */
void CVideoProcessor::run()
{
	// TODO: Implement QTimer to play the video.
	int delay = (1000 / m_fps);

	while (!m_stopped) {
		if (!m_cap.read(m_cvFrame))
			m_stopped = true;

		cv::cvtColor(m_cvFrame, m_rgbFrame, cv::COLOR_BGR2RGB);
		m_qtFrame = QImage((const unsigned char*)(m_rgbFrame.data), m_rgbFrame.cols, m_rgbFrame.rows, QImage::Format_RGB888);

		emit frameReady(m_qtFrame);
		this->msleep(delay);
	}// while
} // CVideoProcessor::run


/**
 * @brief Stops playing the video.
 * 
 */
void CVideoProcessor::stop()
{
	m_stopped = true;
} // CVideoProcessor::stop


void CVideoProcessor::msleep(int ms)
{
	struct timespec ts = {ms / 1000, (ms % 1000) * 1000 * 1000};
	nanosleep(&ts, NULL);
} // CVideoProcessor::msleep


/**
 * @brief Getter for m_stopped.
 * 
 * @return bool
 */
bool CVideoProcessor::isStopped() const
{
	return this->m_stopped;
} // CVideoProcessor::isStopped
