#ifndef CFRAME_H
#define CFRAME_H

#include <QVector>
#include <QVector3D>


/**
 * @brief Container class for frame data.
 * 
 */
class CFrame
{
public:
	CFrame(int =10);
	CFrame(const CFrame&);
	~CFrame();
	int m_iFrame; // Frame index.
	QVector<QVector3D> m_markerData;

private:
}; // CFrame

#endif // CFRAME_H
