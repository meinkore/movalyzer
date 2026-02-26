/*
 * Movalyzer, an application to analyze movement patterns.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 *
 * Coder: meinkore <metin.ozer@oist.jp>
 */

#include <QGroupBox>
#include <QRadioButton>
#include <QGridLayout>
#include <QDebug>

#include "cspeedanalysisconfig.h"


/**
 * @brief Default constructor.
 * 
 * @param a_analysis_p Pointer to analysis class
 * @param a_parent_p Pointer to parent object
 */
CSpeedAnalysisConfig::CSpeedAnalysisConfig(CSpeedAnalysis* a_analysis_p, QWidget* a_parent_p)
	:QDialog(a_parent_p), m_markerNames(a_analysis_p->getMarkerNames()), m_speedAnalysis_p(a_analysis_p)
{
	// Setup the UI.
	setupUi(this);
	setupMarkers();
	this->setModal(true);
	connect(m_uiBbxSpeedAnalysisConfig_p, &QDialogButtonBox::accepted, this, &CSpeedAnalysisConfig::onDialogAccepted);
} // CSpeedAnalysisConfig::CSpeedAnalysisConfig


/**
 * @brief Default destructor.
 * 
 */
CSpeedAnalysisConfig::~CSpeedAnalysisConfig()
{
} // CSpeedAnalysisConfig::~CSpeedAnalysisConfig


/**
 * @brief Display marker names as radio buttons.
 * 
 */
void CSpeedAnalysisConfig::setupMarkers()
{
	// Setup front left marker column.
	QVBoxLayout* groupFLVBox_p = new QVBoxLayout;

	for (int i = 0; i < m_markerNames.size(); i++) {
		QRadioButton* rb_p = new QRadioButton(m_markerNames[i]);
		groupFLVBox_p->addWidget(rb_p);
		m_markerGroupFL.addButton(rb_p, i);

		if (i == m_speedAnalysis_p->getMarkerIndexes()[0])
			rb_p->setChecked(true);
	}// for

	groupFLVBox_p->addStretch(1);
	m_uiGrbFrontLeft_p->setLayout(groupFLVBox_p);

	// Setup front right marker column.
	QVBoxLayout* groupFRVBox_p = new QVBoxLayout;

	for (int i = 0; i < m_markerNames.size(); i++) {
		QRadioButton* rb_p = new QRadioButton(m_markerNames[i]);
		groupFRVBox_p->addWidget(rb_p);
		m_markerGroupFR.addButton(rb_p, i);

		if (i == m_speedAnalysis_p->getMarkerIndexes()[1])
			rb_p->setChecked(true);
	}// for

	groupFRVBox_p->addStretch(1);
	m_uiGrbFrontRight_p->setLayout(groupFRVBox_p);

	// Setup back left marker column.
	QVBoxLayout* groupBLVBox_p = new QVBoxLayout;
	
	for (int i = 0; i < m_markerNames.size(); i++) {
		QRadioButton* rb_p = new QRadioButton(m_markerNames[i]);
		groupBLVBox_p->addWidget(rb_p);
		m_markerGroupBL.addButton(rb_p, i);
		
		if (i == m_speedAnalysis_p->getMarkerIndexes()[2])
			rb_p->setChecked(true);
	}// for
	
	groupBLVBox_p->addStretch(1);
	m_uiGrbBackLeft_p->setLayout(groupBLVBox_p);
	
	// Setup back right marker column.
	QVBoxLayout* groupBRVBox_p = new QVBoxLayout;
	
	for (int i = 0; i < m_markerNames.size(); i++) {
		QRadioButton* rb_p = new QRadioButton(m_markerNames[i]);
		groupBRVBox_p->addWidget(rb_p);
		m_markerGroupBR.addButton(rb_p, i);
		
		if (i == m_speedAnalysis_p->getMarkerIndexes()[3])
			rb_p->setChecked(true);
	}// for
	
	groupBRVBox_p->addStretch(1);
	m_uiGrbBackRight_p->setLayout(groupBRVBox_p);

	// Setup marker option group box.
	QVBoxLayout* groupMOVBox_p = new QVBoxLayout;

	QVector<QString> markerOptions; // Keep this synced with the analysis options.
	markerOptions.resize(3);
	markerOptions[0] = "Discard Marker";
	markerOptions[1] = "Discard Frame";
	markerOptions[2] = "Do Nothing";

	for (int i = 0; i < markerOptions.size(); i++) {
		QRadioButton* rb_p = new QRadioButton(markerOptions[i]);
		groupMOVBox_p->addWidget(rb_p);
		m_markerGroupMO.addButton(rb_p, i);

		if (i == m_speedAnalysis_p->getMarkerOption())
			rb_p->setChecked(true);
	}// for

	groupMOVBox_p->addStretch(1);
	m_uiGrbMarkerOption_p->setLayout(groupMOVBox_p);

	m_uiSpnFrameSkip_p->setValue(m_speedAnalysis_p->getFrameSkip());
	m_uiSpnThreshold_p->setValue(m_speedAnalysis_p->getThreshold());

	// Assign layouts and show.
	setWindowTitle("Configure Speed Analysis Parameters");
	resize(480, 320);
} // CSpeedAnalysisConfig::setupMarkers


/**
 * @brief Get selected markers from the dialog when OK button is clicked.
 * 
 */
void CSpeedAnalysisConfig::onDialogAccepted()
{
	m_speedAnalysis_p->setMarkerIndexes(m_markerGroupFL.checkedId(), m_markerGroupFR.checkedId(), m_markerGroupBL.checkedId(), m_markerGroupBR.checkedId());
	m_speedAnalysis_p->setFrameSkip(m_uiSpnFrameSkip_p->value());
	m_speedAnalysis_p->setThreshold(m_uiSpnThreshold_p->value());
	m_speedAnalysis_p->setMarkerOption(static_cast<EMarkerOption>(m_markerGroupMO.checkedId()));

	qDebug() << m_markerGroupFL.checkedId() << ' ' << m_markerGroupFR.checkedId() << ' ' << m_markerGroupBL.checkedId() << ' ' << m_markerGroupBR.checkedId();
} // CSpeedAnalysisConfig::onDialogAccepted
