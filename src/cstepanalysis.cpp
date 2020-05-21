#include "cstepanalysis.h"

/**
 * @brief Default construtor.
 * 
 * @param a_motion_p Pointer to the data to be analyzed
 */
CStepAnalysis::CStepAnalysis(CMotion* a_motion_p)
	:CAnalysisAbs(a_motion_p)
{

} // CStepAnalysis::CStepAnalysis


/**
 * @brief Default destructor.
 * 
 */
CStepAnalysis::~CStepAnalysis()
{

} // CStepAnalysis::~CStepAnalysis


/**
 * @brief Member function to save the results in a CSV formatted file.
 * 
 */
void CStepAnalysis::saveResults(QString a_fileName)
{

} // CStepAnalysis::saveResults


/**
 * @brief Member function to plot the results.
 * 
 * @param a_resultsGraph_p Pointer to the graphics
 */
void CStepAnalysis::plot(QwtPlot* a_resultsGraph_p)
{

} // CStepAnalysis::plot


/**
 * @brief Member function to list the results.
 * 
 * @param a_resultsTable_p Pointer to the table
 */
void CStepAnalysis::populate(QTableWidget* a_resultsTable_p)
{

} // CStepAnalysis::populate


/**
 * @brief This function performs the step detection.
 * 
 * First center of markers are determined. Then the data
 * is scanned for any forward movement relative to the forward and
 * backward markers provided by the user.
 */
void CStepAnalysis::analyze()
{

} // CStepAnalysis::analyze
