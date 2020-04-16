#ifndef CVIDEOPROCESSOR_H
#define CVIDEOPROCESSOR_H

#include <QMutex>
#include <QThread>
#include <QImage>
#include <QWaitCondition>

#include <opencv2/core/core.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/highgui/highgui.hpp>


/**
 * @brief This class is responsible for playing the loaded video.
 * It also runs in another thread to leave GUI alone (responsive).
 * 
 */
class CVideoProcessor : public QThread
{
	Q_OBJECT
public:
    CVideoProcessor(QObject* = nullptr);
    ~CVideoProcessor();
	bool loadVideo(QString);
	void play();
	void stop();
	bool isStopped() const;

signals:
	void frameReady(const QImage);

protected:
	void run();
	void msleep(int);

private:
    bool m_stopped;
    int m_fps;

    QImage m_qtFrame;
    QWaitCondition m_condition;
    QMutex m_mutex;

	cv::VideoCapture m_cap;
    cv::Mat m_cvFrame;
	cv::Mat m_rgbFrame;
};

#endif // CVIDEOPROCESSOR_H
