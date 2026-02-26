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

#ifndef CVIDEOPROCESSOR_H
#define CVIDEOPROCESSOR_H

#include <QMutex>
#include <QThread>
#include <QImage>
#include <QTimer>

#include <opencv2/core/core.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/highgui/highgui.hpp>


/**
 * @brief This class is responsible for playing the loaded video.
 * It also runs in another thread to leave GUI alone (responsive).
 * 
 */
class CVideoProcessor
	:public QObject
{
	Q_OBJECT
public:
    CVideoProcessor(QObject* = nullptr);
    ~CVideoProcessor();
	bool loadVideo(QString);
	void play();
	void playFromStart();
	void playRange(double, double);
	void pause();
	void stop();
	bool isRunning() const;

signals:
	void frameReady(const QImage, double);
	void startTimer();
	void stopTimer();

protected:

private slots:
	void onTimeout();

private:
    int m_fps;
	double m_msPos;
	double m_msStart;
	double m_msStop;

    QImage m_qtFrame;
	QMutex m_mutex;
	QThread* m_processThread_p;
	QTimer* m_fpsTimer_p;

	cv::VideoCapture m_cap;
    cv::Mat m_cvFrame;
	cv::Mat m_rgbFrame;

	bool getNextFrame();
}; // CVideoProcessor

#endif // CVIDEOPROCESSOR_H
