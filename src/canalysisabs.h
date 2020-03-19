#ifndef CANALYSISABS_H
#define CANALYSISABS_H

#include "cmovement.h"


/**
 * @brief Abstract class for analysis functions.
 */
class CAnalysisAbs
{
public:
    CAnalysisAbs();
    ~CAnalysisAbs();
	virtual void analyze() = 0;
	virtual void plot() = 0;

protected:
    CMovement* m_motionData_p;
}; // CAnalysisAbs

#endif // CANALYSISABS_H
