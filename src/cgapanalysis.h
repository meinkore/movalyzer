#ifndef CGAPANANLYSIS_H
#define CGAPANANLYSIS_H

#include "canalysisabs.h"
#include "cmotion.h"


class CGapAnalysis
	:public CAnalysisAbs
{
public:
	CGapAnalysis(CMotion*);
	virtual ~CGapAnalysis();
	virtual void analyze();
	virtual void plot();
	virtual void saveResults();

private:
}; // CGapAnalysis

#endif // CGAPANANLYSIS_H
