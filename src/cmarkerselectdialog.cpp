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

#include "cmarkerselectdialog.h"


/**
 * @brief Default constructor.
 * 
 * @param a_analysis_p Pointer to analysis class
 * @param a_parent_p Pointer to parent object
 */
CMarkerSelectDialog::CMarkerSelectDialog(CGapAnalysis* a_analysis_p, QWidget* a_parent_p)
	:QDialog(a_parent_p), m_markerNames(a_analysis_p->getMarkerNames()), m_analysis_p(a_analysis_p)
{
	// Setup the UI.
	setupUi(this);
	setupMarkers();
	this->setModal(true);
	connect(m_uiBbxMarkerSelect_p, &QDialogButtonBox::accepted, this, &CMarkerSelectDialog::onDialogAccepted);
} // CMarkerSelectDialog::CMarkerSelectDialog


/**
 * @brief Default destructor.
 * 
 */
CMarkerSelectDialog::~CMarkerSelectDialog()
{
} // CMarkerSelectDialog::~CMarkerSelectDialog


/**
 * @brief Display marker names as radio buttons.
 * 
 */
void CMarkerSelectDialog::setupMarkers()
{
	// Setup 1st marker column.
	QGroupBox* markerGroup1_p = new QGroupBox;
	QVBoxLayout* group1VBox_p = new QVBoxLayout;

	for (int i = 0; i < m_markerNames.size(); i++) {
		QRadioButton* rb_p = new QRadioButton(m_markerNames[i]);
		group1VBox_p->addWidget(rb_p);
		m_markerGroup1.addButton(rb_p, i);

		if (i == 0)
			rb_p->setChecked(true);
	}// for

	group1VBox_p->addStretch(1);
	markerGroup1_p->setLayout(group1VBox_p);

	// Setup 2nd marker column.
	QGroupBox* markerGroup2_p = new QGroupBox;
	QVBoxLayout* group2VBox_p = new QVBoxLayout;

	for (int i = 0; i < m_markerNames.size(); i++) {
		QRadioButton* rb_p = new QRadioButton(m_markerNames[i]);
		group2VBox_p->addWidget(rb_p);
		m_markerGroup2.addButton(rb_p, i);

		if (i == 0)
			rb_p->setChecked(true);
	}// for

	group2VBox_p->addStretch(1);
	markerGroup2_p->setLayout(group2VBox_p);

	// Assign layouts and show.
	m_uiGrdMarkerList_p->addWidget(markerGroup1_p, 0, 0);
	m_uiGrdMarkerList_p->addWidget(markerGroup2_p, 0, 1);
	setWindowTitle("Select Markers");
	resize(480, 320);
} // CMarkerSelectDialog::setupMarkers


/**
 * @brief Get selected markers from the dialog when OK button is clicked.
 * 
 */
void CMarkerSelectDialog::onDialogAccepted()
{
	m_analysis_p->setMarkers(m_markerGroup1.checkedId(), m_markerGroup2.checkedId());

	qDebug() << m_markerGroup1.checkedId() << ' ' << m_markerGroup2.checkedId();
} // CMarkerSelectDialog::onDialogAccepted
