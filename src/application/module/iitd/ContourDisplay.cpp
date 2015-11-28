#include "ContourDisplay.h"
#include "common/message.h"

#include <tinyxml/tinyxml2.h>

#include "hbm/Contour.h"


namespace piper {
    namespace Contour {
using namespace hbm;


 

TableContourDisplayModel::TableContourDisplayModel( std::set<int> listnames, QObject *parent): QAbstractListModel (parent) {
	construct(listnames);
}


int TableContourDisplayModel::columnCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return 2;
}


int TableContourDisplayModel::rowCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
	return items.count();
}


QVariant TableContourDisplayModel::data(const QModelIndex &index, int role) const {
    switch (role) {
        case NameRole: return items[index.row()]->m_contourID;
        case ValueRole: return items[index.row()]->m_contourOriginID;
    }
}


QHash<int, QByteArray> TableContourDisplayModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[NameRole] = "NameRole";
    roles[ValueRole] = "ValueRole";

    return roles;
}

bool TableContourDisplayModel::setData(const QModelIndex &index, const QVariant &value, int role) {
    switch (role) {
        case NameRole: items[index.row()]->m_contourID = value.toInt(); break;
        case ValueRole: items[index.row()]->m_contourOriginID = value.toInt(); break;
    }
    emit dataChanged(index, index);
    return true;
}

void TableContourDisplayModel::construct( const std::set<int>& listnames) {
	items.clear();
	int i = 0;
	for (auto it=listnames.begin(); it!=listnames.end(); ++it) {
		items.append( new ModelParameterItem(i++, QString::number(*it)));
	}
	this->beginResetModel();
	this->endResetModel();
}


void TableContourDisplayModel::construct( std::map<int, double> mapvalues) {
	for (auto it=mapvalues.begin(); it!=mapvalues.end(); ++it) {
		QString frmnam = QString::number(it->first);
		// change value for this name
		for (auto itt = this->items.begin() ; itt != this->items.end() ; ++itt ) {
				(*itt)->m_contourOriginID = it->second;
		}
	}
	this->beginResetModel();
	this->endResetModel();
}

Qt::ItemFlags TableContourDisplayModel::flags(const QModelIndex &index) const {
    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    if (index.column() > 0)
        flags |= Qt::ItemIsEditable;
    return flags;
}

void TableContourDisplayModel::clear() {
	items.clear();
	this->beginResetModel();
	this->endResetModel();
}


ContourDisplay::ContourDisplay(): m_tablemodel( new TableContourDisplayModel( ))
{
    connect(&Context::instance(), &Context::modelChanged, this, &ContourDisplay::ContourDisplayContours);
    ContourDisplayContours(); 
}


QString ContourDisplay::info() const
{
    return m_info;
}

void ContourDisplay::ContourDisplayContours(void){
	m_info.clear();
	m_tablemodel->clear();
 }

 void ContourDisplay::setBodyRegion(int bodyRegion){
	body_region = bodyRegion;
	m_info.clear();
	m_tablemodel->clear();
	if (!Context::instance().model().empty()) {		 

        std::vector<Node*> vec_node;
		std::vector<Node*> vec_node_new;
		std::vector<Node*> vec_spline_new;
        std::map<int,Plane*> contour_plane;
		std::map<int,Plane*> contour_plane_new;
		std::map<int,piper::hbm::Contour*> contour_map;
		std::vector<piper::hbm::Contour*> vec_circle_cont;
		std::vector<piper::hbm::Contour*> vec_spline_cont;
		std::vector<piper::hbm::Contour*> vec_poly_cont;
		
		Metadata& m_meta = Context::instance().model().metadata();
		m_meta.m_hbm_contours.sort_all();
		m_listparamnames.clear();
		int i = 0;

		std::vector<piper::hbm::Contour*> bodyRegion;
		switch(body_region){
			case 1:		bodyRegion = m_meta.m_hbm_contours.Right_Foot;	break;
			case 2:		bodyRegion = m_meta.m_hbm_contours.Left_Foot;	break;
			case 3:		bodyRegion = m_meta.m_hbm_contours.Right_Ankle_to_Calf;	break;
			case 4:		bodyRegion = m_meta.m_hbm_contours.Left_Ankle_to_Calf;	break;
			case 5:		bodyRegion = m_meta.m_hbm_contours.Right_Knee_lower;	break;
			case 6:		bodyRegion = m_meta.m_hbm_contours.Left_Knee_lower;	break;
			case 7:		bodyRegion = m_meta.m_hbm_contours.Right_Knee_upper;	break;
			case 8:		bodyRegion = m_meta.m_hbm_contours.Left_Knee_upper;	break;
			case 9:		bodyRegion = m_meta.m_hbm_contours.Right_Thigh;	break;
			case 10:	bodyRegion = m_meta.m_hbm_contours.Left_Thigh;	break;
			case 11:	bodyRegion = m_meta.m_hbm_contours.Hip;	break;
			case 12:	bodyRegion = m_meta.m_hbm_contours.Abdomen;	break;
			case 13:	bodyRegion = m_meta.m_hbm_contours.Thorax;	break;
			case 14:	bodyRegion = m_meta.m_hbm_contours.Neck;	break;
			case 15:	bodyRegion = m_meta.m_hbm_contours.Head;	break;
			case 16:	bodyRegion = m_meta.m_hbm_contours.Right_Palm;	break;
			case 17:	bodyRegion = m_meta.m_hbm_contours.Left_Palm;	break;
			case 18:	bodyRegion = m_meta.m_hbm_contours.Right_Forearm;	break;
			case 19:	bodyRegion = m_meta.m_hbm_contours.Left_Forearm;	break;
			case 20:	bodyRegion = m_meta.m_hbm_contours.Right_Elbow_lower;	break;
			case 21:	bodyRegion = m_meta.m_hbm_contours.Left_Elbow_lower;	break;
			case 22:	bodyRegion = m_meta.m_hbm_contours.Right_Elbow_upper;	break;
			case 23:	bodyRegion = m_meta.m_hbm_contours.Left_Elbow_upper;	break;
			case 24:	bodyRegion = m_meta.m_hbm_contours.Right_Biceps;	break;
			case 25:	bodyRegion = m_meta.m_hbm_contours.Left_Biceps;	break;
			case 26:	bodyRegion = m_meta.m_hbm_contours.Right_biceps_to_shoulder;	break;
			case 27:	bodyRegion = m_meta.m_hbm_contours.Left_biceps_to_shoulder;	break;
			case 28:	bodyRegion = m_meta.m_hbm_contours.Hip_right;	break;
			case 29:	bodyRegion = m_meta.m_hbm_contours.Hip_left;	break;
			case 30:	bodyRegion = m_meta.m_hbm_contours.Keypoints;	break;
			case 31:	bodyRegion = m_meta.m_hbm_contours.Right_Abdomen;	break;
			case 32:	bodyRegion = m_meta.m_hbm_contours.Left_Abdomen;	break;
			case 33:	bodyRegion = m_meta.m_hbm_contours.Right_Thorax;	break;
			case 34:	bodyRegion = m_meta.m_hbm_contours.Left_Thorax;	break;
		}
		for(std::vector<piper::hbm::Contour*>::iterator it =bodyRegion.begin(); it!=bodyRegion.end();++it){
			int contouroriginstr = bodyRegion.at(i)->contid;
			Context::log() << INFO << bodyRegion.at(i)->contour_points.size() << lendl;
			m_listparamnames.insert(contouroriginstr);
			i++;
		}
   }

	m_tablemodel->construct( m_listparamnames);
    emit infoChanged();
	Context::log() << INFO << bodyRegion << lendl;
 }

TableContourDisplayModel* ContourDisplay::getModel()  {
	return m_tablemodel;
} 

//CONTOUR POINTS ===============================================================

TableContourPointsDisplayModel::TableContourPointsDisplayModel(std::set<int> listnames, QObject *parent) : QAbstractListModel(parent) {
	construct(listnames);
}


int TableContourPointsDisplayModel::columnCount(const QModelIndex &parent) const {
	Q_UNUSED(parent);
	return 2;
}


int TableContourPointsDisplayModel::rowCount(const QModelIndex &parent) const {
	Q_UNUSED(parent);
	return items.count();
}


QVariant TableContourPointsDisplayModel::data(const QModelIndex &index, int role) const {
	switch (role) {
	case NameRole: return items[index.row()]->m_contourID;
	case ValueRole: return items[index.row()]->m_contourOriginID;
	}
}


QHash<int, QByteArray> TableContourPointsDisplayModel::roleNames() const {
	QHash<int, QByteArray> roles;
	roles[NameRole] = "NameRole";
	roles[ValueRole] = "ValueRole";

	return roles;
}

bool TableContourPointsDisplayModel::setData(const QModelIndex &index, const QVariant &value, int role) {
	switch (role) {
	case NameRole: items[index.row()]->m_contourID = value.toInt(); break;
	case ValueRole: items[index.row()]->m_contourOriginID = value.toInt(); break;
	}
	emit dataChanged(index, index);
	return true;
}

void TableContourPointsDisplayModel::construct(const std::set<int>& listnames) {
	items.clear();
	int i = 0;
	for (auto it = listnames.begin(); it != listnames.end(); ++it) {
		items.append(new ModelParameterItem(i++, QString::number(*it)));
	}
	this->beginResetModel();
	this->endResetModel();
}


void TableContourPointsDisplayModel::construct(std::map<int, double> mapvalues) {
	for (auto it = mapvalues.begin(); it != mapvalues.end(); ++it) {
		QString frmnam = QString::number(it->first);
		// change value for this name
		for (auto itt = this->items.begin(); itt != this->items.end(); ++itt) {
			(*itt)->m_contourOriginID = it->second;
		}
	}
	this->beginResetModel();
	this->endResetModel();
}

Qt::ItemFlags TableContourPointsDisplayModel::flags(const QModelIndex &index) const {
	Qt::ItemFlags flags = QAbstractItemModel::flags(index);
	if (index.column() > 0)
		flags |= Qt::ItemIsEditable;
	return flags;
}

void TableContourPointsDisplayModel::clear() {
	items.clear();
	this->beginResetModel();
	this->endResetModel();
}


ContourPointsDisplay::ContourPointsDisplay() : m_tablemodel(new TableContourPointsDisplayModel())
{
	connect(&Context::instance(), &Context::modelChanged, this, &ContourPointsDisplay::ContourDisplayContourPoints);
	ContourDisplayContourPoints();
}


QString ContourPointsDisplay::info() const
{
	return m_info;
}

void ContourPointsDisplay::ContourDisplayContourPoints(void){
	m_info.clear();
	m_tablemodel->clear();
}

void ContourPointsDisplay::listContourPoints(int bodyRegion, int contourNo){
	body_region = bodyRegion;
	contour_no = contourNo;
	m_info.clear();
	m_tablemodel->clear();
	m_listparamnames.clear();
	if (!Context::instance().model().empty()) {

		Metadata& m_meta = Context::instance().model().metadata();
		m_meta.m_hbm_contours.sort_all();
		m_listparamnames.clear();
		int i = 0;

		std::vector<piper::hbm::Contour*> bodyRegion;
		switch (body_region){
			case 1:		bodyRegion = m_meta.m_hbm_contours.Right_Foot;	break;
			case 2:		bodyRegion = m_meta.m_hbm_contours.Left_Foot;	break;
			case 3:		bodyRegion = m_meta.m_hbm_contours.Right_Ankle_to_Calf;	break;
			case 4:		bodyRegion = m_meta.m_hbm_contours.Left_Ankle_to_Calf;	break;
			case 5:		bodyRegion = m_meta.m_hbm_contours.Right_Knee_lower;	break;
			case 6:		bodyRegion = m_meta.m_hbm_contours.Left_Knee_lower;	break;
			case 7:		bodyRegion = m_meta.m_hbm_contours.Right_Knee_upper;	break;
			case 8:		bodyRegion = m_meta.m_hbm_contours.Left_Knee_upper;	break;
			case 9:		bodyRegion = m_meta.m_hbm_contours.Right_Thigh;	break;
			case 10:	bodyRegion = m_meta.m_hbm_contours.Left_Thigh;	break;
			case 11:	bodyRegion = m_meta.m_hbm_contours.Hip;	break;
			case 12:	bodyRegion = m_meta.m_hbm_contours.Abdomen;	break;
			case 13:	bodyRegion = m_meta.m_hbm_contours.Thorax;	break;
			case 14:	bodyRegion = m_meta.m_hbm_contours.Neck;	break;
			case 15:	bodyRegion = m_meta.m_hbm_contours.Head;	break;
			case 16:	bodyRegion = m_meta.m_hbm_contours.Right_Palm;	break;
			case 17:	bodyRegion = m_meta.m_hbm_contours.Left_Palm;	break;
			case 18:	bodyRegion = m_meta.m_hbm_contours.Right_Forearm;	break;
			case 19:	bodyRegion = m_meta.m_hbm_contours.Left_Forearm;	break;
			case 20:	bodyRegion = m_meta.m_hbm_contours.Right_Elbow_lower;	break;
			case 21:	bodyRegion = m_meta.m_hbm_contours.Left_Elbow_lower;	break;
			case 22:	bodyRegion = m_meta.m_hbm_contours.Right_Elbow_upper;	break;
			case 23:	bodyRegion = m_meta.m_hbm_contours.Left_Elbow_upper;	break;
			case 24:	bodyRegion = m_meta.m_hbm_contours.Right_Biceps;	break;
			case 25:	bodyRegion = m_meta.m_hbm_contours.Left_Biceps;	break;
			case 26:	bodyRegion = m_meta.m_hbm_contours.Right_biceps_to_shoulder;	break;
			case 27:	bodyRegion = m_meta.m_hbm_contours.Left_biceps_to_shoulder;	break;
			case 28:	bodyRegion = m_meta.m_hbm_contours.Hip_right;	break;
			case 29:	bodyRegion = m_meta.m_hbm_contours.Hip_left;	break;
			case 30:	bodyRegion = m_meta.m_hbm_contours.Keypoints;	break;
			case 31:	bodyRegion = m_meta.m_hbm_contours.Right_Abdomen;	break;
			case 32:	bodyRegion = m_meta.m_hbm_contours.Left_Abdomen;	break;
			case 33:	bodyRegion = m_meta.m_hbm_contours.Right_Thorax;	break;
			case 34:	bodyRegion = m_meta.m_hbm_contours.Left_Thorax;	break;
		}
		for (std::vector<piper::hbm::Contour*>::iterator it = bodyRegion.begin(); it != bodyRegion.end(); ++it){
			if (bodyRegion.at(contour_no)->contour_points.size()){
				int j = 0;
				for (std::vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(contour_no)->contour_points.begin(); itt != bodyRegion.at(contour_no)->contour_points.end(); ++itt){
					int contNo = j;
					m_listparamnames.insert(contNo);
					j++;
				}
			}
			i++;
		}
	}

	m_tablemodel->construct(m_listparamnames);
	emit infoChanged();
}

TableContourPointsDisplayModel* ContourPointsDisplay::getModel()  {
	return m_tablemodel;
}

}

}