#ifndef LSN_H
#define LSN_H

#ifdef WIN32
#	ifdef contours_EXPORTS
#		define CONTOURS_EXPORT __declspec( dllexport )
#	else
#		define CONTOURS_EXPORT __declspec( dllimport )
#	endif
#else
#	define CONTOURS_EXPORT
#endif


#include <iostream>
#include <conio.h>
#include <math.h>

//#define CONTOURS_EXPORT __declspec( dllexport )



namespace piper {
	namespace contours {

		class CONTOURS_EXPORT LnReg
		 {
		 private:
		 long double *x;
		 long double *y;
		 int n;
		 static unsigned countInstances; //static variable
		 public:
		 LnReg(int nd = 5); //Constructor
		 ~LnReg(); //Destructor
		 void SetData(int i, long double xd, long double yd);
		 void Solv(long double &a, long double &b);
		 static unsigned getCountInstances();
		 
		 };
	
	}

}
#endif

