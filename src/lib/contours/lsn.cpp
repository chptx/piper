#include "lsn.h"
#include <iostream>
using namespace std;
namespace piper {
	namespace contours {

		// Initialize static variable
		unsigned LnReg::countInstances = 0;

		LnReg::LnReg(int nd)
		 {
		 countInstances++;
		 n=nd;
		 x=new long double[n];
		 y=new long double[n];
		 }
		LnReg::~LnReg()
		 {
		 countInstances--;
		 delete []x;
		 delete []y;
		 }
//		115
		void LnReg::SetData(int i, long double xd, long double yd)
		 {
		 x[i]=xd;
		 y[i]=yd;
		 }
		void LnReg::Solv(long double &a, long double &b)
		 {
		 long double sumx=0, sumy=0, sumx2=0, sumxy=0;
		 for(int i=0; i<n; i++)
		 {
		 sumx+=x[i];
		 sumy+=y[i];
		 sumx2+=x[i]*x[i];
		 sumxy+=x[i]*y[i];
		 }
		 long double D=n*sumx2-sumx*sumx;
		 a=(n*sumxy-sumy*sumx)/D;
		 b= (sumx2*sumy-sumx*sumxy)/D;
		 }

		unsigned LnReg::getCountInstances()
		{
			return countInstances;
		}

		//---------------------------------------------------------------------------

	
	}

}


