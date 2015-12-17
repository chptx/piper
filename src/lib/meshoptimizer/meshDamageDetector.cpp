#include "meshDamageDetector.h"


meshDamageDetector::meshDamageDetector()
{
}

meshDamageDetector::meshDamageDetector(vtkPolyData *original, vtkPolyData *deformed, double dihedralAngleDifThreshold, double damagedClusterSizeDef)
{
	this->original = original;
	this->deformed = deformed;
	this->dihedralAngleDifThreshold = dihedralAngleDifThreshold;
	this->damagedClusterSizeDef = damagedClusterSizeDef;
}


meshDamageDetector::~meshDamageDetector()
{
}


void meshDamageDetector::setOriginalModel(vtkPolyData *original) { this->original = original; }
void meshDamageDetector::setDeformedModel(vtkPolyData *deformed) { this->deformed = deformed; }
vtkPolyData *meshDamageDetector::getOriginalModel() { return this->original; }
vtkPolyData *meshDamageDetector::getDeformedModel() { return this->deformed; }

void meshDamageDetector::setDihedralAngleDifThreshold(double threshold) { this->dihedralAngleDifThreshold = threshold; }
void meshDamageDetector::setDamageSizeDef(double damagedClusterSizeDef) { this->damagedClusterSizeDef = damagedClusterSizeDef; }
