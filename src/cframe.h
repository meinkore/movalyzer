#ifndef CFRAME_H
#define CFRAME_H

#include <QVector>


struct S3dCoords
{
	double x;
	double y;
	double z;
}; // S3dCoords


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
	QVector<S3dCoords> m_markerData;

private:
}; // CFrame

#endif // CFRAME_H
