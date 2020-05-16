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
