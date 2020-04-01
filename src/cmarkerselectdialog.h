#ifndef CMARKERSELECTDIALOG_H
#define CMARKERSELECTDIALOG_H

#include <QDialog>
#include <QButtonGroup>

#include "ui_cmarkerselectdialog.h"
#include "cgapanalysis.h"


/**
 * @brief Marker Selection Dialog class.
 * 
 * This class provides a dialog to select the markers for analysis.
 * 
 */
class CMarkerSelectDialog
	:public QDialog, private Ui::CMarkerSelectDialog
{
	Q_OBJECT

public:
    CMarkerSelectDialog(CGapAnalysis*, QWidget* = nullptr);
    ~CMarkerSelectDialog();

private slots:
	void onDialogAccepted();

private:
	int m_marker1;
	int m_marker2;
	// Button groups are used to determine which radio button is checked.
	QButtonGroup m_markerGroup1;
	QButtonGroup m_markerGroup2;

	void setupMarkers();
	QVector<QString> m_markerNames;
	CGapAnalysis* m_analysis_p;
}; // CMarkerSelectDialog

#endif // CMARKERSELECTDIALOG_H
