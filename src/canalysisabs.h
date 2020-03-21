#ifndef CANALYSISABS_H
#define CANALYSISABS_H

#include "cmotion.h"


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

private:
}; // CAnalysisAbs

#endif // CANALYSISABS_H
