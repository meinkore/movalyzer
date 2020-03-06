#ifndef CFRAME_H
#define CFRAME_H

#include <vector>


struct S3dCoors
{
	double x;
	double y;
	double z;
}; // S3dCoors


/**
 * @brief Container class for frame data.
 * 
 */
class CFrame
{
public:
	CFrame();
	~CFrame();
	friend class CMovement;

private:
	int m_iFrame; // Frame index.
	std::vector<S3dCoors> m_markerData;
}; // CFrame

#endif // CFRAME_H
