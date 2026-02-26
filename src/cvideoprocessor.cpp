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

#include "cvideoprocessor.h"


/**
 * @brief Default constructor.
 * 
 * @param a_parent_p Pointer to the parent object
 */
CVideoProcessor::CVideoProcessor(QObject* a_parent_p)
	:QObject(a_parent_p), m_msStop(0)
{
	m_processThread_p = new QThread(this);
	m_fpsTimer_p = new QTimer(nullptr);
	m_fpsTimer_p->moveToThread(m_processThread_p); // Move the timer into the processing thread.

	// Timer is controlled by start and stop signals (QueuedConnection) becuase it's running in another thread. 
	// Casting (QOverload) is required to distinguish between the 2 start slots.
	// DirectConnection makes sure the timeout is processed in the processing thread.
	connect(this, &CVideoProcessor::startTimer, m_fpsTimer_p, QOverload<>::of(&QTimer::start), Qt::QueuedConnection);
	connect(this, &CVideoProcessor::stopTimer, m_fpsTimer_p, &QTimer::stop, Qt::QueuedConnection);
	connect(m_fpsTimer_p, &QTimer::timeout, this, &CVideoProcessor::onTimeout, Qt::DirectConnection);

	m_processThread_p->start(); // Video thread is started.
} // CVideoProcessor::CVideoProcessor


/**
 * @brief Default destructor.
 * 
 */
CVideoProcessor::~CVideoProcessor()
{
	emit stopTimer();

	while (m_fpsTimer_p->isActive());

	m_cap.release();
	m_processThread_p->quit();
	m_processThread_p->wait();
} // CVideoProcessor::~CVideoProcessor


/**
 * @brief Try to load the video associated with the a_fileName.
 * 
 * @param a_fileName Name of the file
 * @return bool Returns true if successfully opened, false otherwise
 */
bool CVideoProcessor::loadVideo(QString a_fileName)
{
	m_cap.open(a_fileName.toStdString()); // Try to load the video file.

	if (m_cap.isOpened()) {
		m_fps = (int) m_cap.get(cv::CAP_PROP_FPS); // Get the fps value.
		m_fpsTimer_p->setInterval(1000 / m_fps); // Set the calculated timeout value.

		if (getNextFrame())
			emit frameReady(m_qtFrame, m_msPos);

		qDebug() << "FPS:" << m_fps;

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
	if (!m_fpsTimer_p->isActive())
		emit startTimer();
} // CVideoProcessor::play


void CVideoProcessor::playFromStart()
{
	if (!m_fpsTimer_p->isActive()) {
		m_cap.set(cv::CAP_PROP_POS_MSEC, 0);
		emit startTimer();
	}// if
} // CVideoProcessor::playFromStart


/**
 * @brief Starts and plays the specified portion of the video.
 * 
 * @param a_msStart Start position of the portion to be played in milliseconds
 * @param a_msStop Stop position of the portion to be played in milliseconds
 */
void CVideoProcessor::playRange(double a_msStart, double a_msStop)
{
	if (!m_fpsTimer_p->isActive()) {
		m_msStart = a_msStart;
		m_msStop = a_msStop;
		m_cap.set(cv::CAP_PROP_POS_MSEC, m_msStart);

		if (getNextFrame())
			emit frameReady(m_qtFrame, m_msPos);

		emit startTimer();
	}// if
} // CVideoProcessor::playRange


/**
 * @brief Pauses the video and keeps the frame number.
 * 
 */
void CVideoProcessor::pause()
{
	if (m_fpsTimer_p->isActive())
		emit stopTimer();
} // CVideoProcessor::pause


/**
 * @brief Stops playing the video and sets the video to the 1st frame.
 * 
 */
void CVideoProcessor::stop()
{
	m_msStop = 0;

	m_mutex.lock(); // Prevent capture machine to be accessed from multiple threads.
	m_cap.set(cv::CAP_PROP_POS_MSEC, m_msStop);
	m_mutex.unlock();

	emit stopTimer();

	if (getNextFrame())
		emit frameReady(m_qtFrame, m_msPos);
} // CVideoProcessor::stop


/**
 * @brief Returns the status of the video thread.
 * 
 * @return bool Returns true if the thread running, false otherwise
 */
bool CVideoProcessor::isRunning() const
{
	return m_fpsTimer_p->isActive();
} // CVideoProcessor::isStopped


/**
 * @brief This slot is called when the timer times out to publish the next frame.
 * 
 */
void CVideoProcessor::onTimeout()
{
	emit frameReady(m_qtFrame, m_msPos);

	if ((m_msStop > 0) && (m_msStop <= m_msPos)) { // If end of the range is hit,
		qDebug() << "Range end point is hit, position:" << m_msPos;

		m_fpsTimer_p->stop();
		m_msStop = 0;
		emit frameReady(m_qtFrame, -1);
	}// eif
	else { // If there is no specified range or end point not hit yet,
		qDebug() << "Range not set or end point not hit, position:" << m_msPos;

		if (!getNextFrame()) {
			m_fpsTimer_p->stop();
			emit frameReady(m_qtFrame, -1);
		}// if
	}// else
} // CVideoProcessor::onTimeout


/**
 * @brief Grabs and prepares the next frame from the video stream for publishing.
 * 
 * @return int Returns the frame number, -1 otherwise
 */
bool CVideoProcessor::getNextFrame()
{
	m_mutex.lock(); // Prevent capture machine to be accessed from multiple threads.
	bool isFrame = m_cap.read(m_cvFrame);
	m_mutex.unlock();

	if (!isFrame)
		return false;
	else {
		cv::cvtColor(m_cvFrame, m_rgbFrame, cv::COLOR_BGR2RGB);
		m_qtFrame = QImage((const unsigned char*)(m_rgbFrame.data), m_rgbFrame.cols, m_rgbFrame.rows, QImage::Format_RGB888);

		m_mutex.lock(); // Prevent capture machine to be accessed from multiple threads.
		m_msPos = m_cap.get(cv::CAP_PROP_POS_MSEC);
		m_mutex.unlock();

		return true;
	}// else
} // CVideoProcessor::getNextFrame
