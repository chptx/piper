#include "hbm/Node.h"
#include "matrix.h"

#ifndef _NO_NAMESPACE
using namespace std;
using namespace math;

#define STD std
#else
#define STD
#endif

#ifndef _NO_TEMPLATE
typedef matrix<double> Matrix;
#else
typedef matrix Matrix;
#endif

#pragma once

namespace piper {
	namespace hbm {

class spline
{
public:
	
	vector <Node*> IPs;		//input// 4 Interpolation points (points through with the curve should pass
	vector <double> ui;		//input// Assumed or computed Uis of the 4 interpolation points
	
	vector <Node*> CPs;		// Controls points in case of bezier curve // should be computed
	//Matrix b_mat(int, int);	 // B the control points matrix

	vector <Node*> Upd_CPs;		// Updated controls points in case of bezier curve // modify CPs according to the requirement and store in Upd_CPs


	vector <Node*> ini_points;
	vector <Node*> trans_points;


	spline(vector <Node*> points, vector <double> & u);

	//void compute_points_on_spline(spline s, int num);
	void compute_points_on_spline(int num);
	void compute_points_on_Upd_spline(int num);

	spline(void);
	~spline(void);
};
	}
}
