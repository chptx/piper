#include <iostream>
#include <unordered_map>
#include <vector>
#include "hbm/HumanBodyModel.h"
#include "hbm/Node.h"
#include "hbm/FEModel.h"
#include "vector_func.h"


using namespace std;
using namespace piper::hbm;
		

using namespace piper;
using namespace aditya;


		vectors::vectors(){
		}
		vectors::vectors(Node s,	Node t){
			a[0]=s.getCoordX()-t.getCoordX();
			a[1]=s.getCoordY()-t.getCoordY();
			a[2]=s.getCoordZ()-t.getCoordZ();
		}

	