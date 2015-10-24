#ifndef PIPER_HBM_action_H
#define PIPER_HBM_action_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include <iostream>
#include <unordered_map>
#include <vector>
#include "Node.h"
#include "FEModel.h"
#include "vectors.h"
#include "repositioning.h"


using namespace std;


namespace piper {
	namespace hbm {

	class action
		{

		public:
			repositioning repo;
			//Hip Repositioning
//		void OnFlexionLeftHip(double angle,std::vector<Node*> vec_spline_new, set<Id> sidnodes , set<Id> tempselector , FEModel const& fem , FEModel& fem1 ){
			void OnFlexionLeftHip(double angle, std::vector<Node*> vec_spline_new, set<Id> sidnodes, FEModel const& fem, FEModel& fem1){

		float ratio=0;
		Node* mid;              // point on spline 
		Node* diff_mid;         // tangent on that spline


	    double max_y=0;

	// calculate the max_y
	typedef std::set<Id>::iterator it;
	it iter;
	for(iter = sidnodes.begin() ; iter != sidnodes.end() ; iter++){
		double cordZ = fem.get<Node>(*iter)->getCoordZ();
		if(sqrt(cordZ*cordZ)>sqrt(max_y*max_y))
			max_y=sqrt(cordZ*cordZ);
	}
	// calculte max_y
	int f =1 ,k = 1;  //hip







	/*

	
	

	
		std::vector<Node> pleft,pright;

		Node leg_node;
		
		double totallast = 0;
		
		leg_node.getCoordX() = -68.576805 ;
		leg_node.getCoordY() = -121.11000;
		leg_node.getCoordZ() = 113.40199;
		pleft.push_back(leg_node);

		leg_node.getCoordX() = -132.28099;
		leg_node.getCoordY() = -82.867203;
		leg_node.getCoordZ() = -85.281319;
		pleft.push_back(leg_node);

		leg_node.getCoordX() = -113.95000;
		leg_node.getCoordY() = -12.376300;
		leg_node.getCoordZ() = 45.900688;
		pleft.push_back(leg_node);



		leg_node.getCoordX() = -95.561104;
		leg_node.getCoordY() = 31.687700;
		leg_node.getCoordZ() = 94.370689;
		pright.push_back(leg_node);

		leg_node.getCoordX() = -129.58899;
		leg_node.getCoordY() = 95.573700;
		leg_node.getCoordZ() = -84.057014;
		pright.push_back(leg_node);

		leg_node.getCoordX() = -67.230209;
		leg_node.getCoordY() = 159.22900;
		leg_node.getCoordZ() = 95.372795;
		pright.push_back(leg_node);


			


		// tempselector collection of nodeids

		std::vector<Node*> lselector,rselector;

		for(auto it=tempselector.begin(); it!= tempselector.end(); it++)
		{
			if( fem1.get<Node>(*it)->getCoordY()<0)
				lselector.push_back(fem1.get<Node>(*it));
			else 
				rselector.push_back(fem1.get<Node>(*it));
		}
		std::vector<int> maprd,mapld;
		for(auto it=lselector.begin(); it!=lselector.end(); it++)
		{
			mapld.push_back(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot((  (vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0])) ).unit())));
			//mapld.push_back()   vector operation
			
		};
	
		for(auto it=rselector.begin(); it!=rselector.end(); it++)
		{
			maprd.push_back(abs((vectors(*it).operator-(vectors(&pright[0]))).dot((  (vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0])) ).unit())));

		};
	double rmin=100000000,rmax=-100000,lmin=100000000,lmax=-100000;
	for(int i=0;i< rselector.size();i++)
	{
		if(maprd[i]<rmin) rmin= maprd[i];
		if(maprd[i]>rmax) rmax= maprd[i];
	}
	for(int i=0;i< lselector.size();i++)
	{
		if(mapld[i]<lmin) lmin= mapld[i];
		if(mapld[i]>lmax) lmax= mapld[i];
	}
	
	set<Id> sidnodes2 = sidnodes;
		for(int i =0;i<lselector.size();i++)
		{
			double xcord,ycord,zcord;
			double dis = 1000000000;
			for(auto iter = sidnodes2.begin() ; iter != sidnodes2.end() ; iter++)
			{
							Node* m = fem1.get<Node>(*iter);
							double vx,vy,vz,vx1,vy1,vz1;
							vx = m->getCoordX();
							vy = m->getCoordY();
							vz = m->getCoordZ();
							vx1 = lselector[i]->getCoordX();
							vy1 = lselector[i]->getCoordY();
							vz1 = lselector[i]->getCoordZ();
					if(vectors(vx,vy,vz).operator-(vectors(vx1,vy1,vz1)).mod()<dis){
							dis=vectors(m).operator-(vectors(vx1,vy1,vz1)).mod();
							xcord = m->getCoordX();
							ycord = m->getCoordY();
							zcord = m->getCoordZ();
				}

			}

			
			ycord = 0;
			ratio = 0;
			mid = repo.tpointOnCubicBezier(vec_spline_new,ratio,1);
			diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new,ratio,1);
			float theta = -1*std::atan((zcord-mid->getCoordZ())/(xcord-mid->getCoordX())) + std::atan(diff_mid->getCoordZ()/diff_mid->getCoordX());
			ratio = 0.000625;
			float final = 0;


			while(ratio<1)
			{
				mid = repo.tpointOnCubicBezier(vec_spline_new,ratio,1);
				diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new,ratio,1);
				float temp = -1*std::atan((zcord-mid->getCoordZ())/(xcord-mid->getCoordX())) + std::atan(diff_mid->getCoordZ()/diff_mid->getCoordX());
				if((temp - 1.5708)*(temp - 1.5708) < (theta-1.5708)*(theta-1.5708))
				{
					theta = temp;
					final = ratio;
					totallast = std::max(totallast,double(final));

				}
				ratio = ratio + 0.000625;
			 } 


		lselector[i] = repo.perform_rotation(lselector[i],angle*final,vectors(25.86021,87.9648,-23.32712),vectors(25.8602,-87.9648,-23.32712));
			lselector[i] = repo.perform_rotation(lselector[i],(angle/3)*(1-(mapld[i]-lmin)/(lmax-mapld[0]))*final*(1+lselector[i]->getCoordY()/185)*(1+lselector[i]->getCoordY()/185)*(1+lselector[i]->getCoordY()/185), vectors(25.86021,-87.9648,-23.32712),vectors(25.8602,87.9648,-23.32712));
		}


		for(int i =0;i<rselector.size();i++)
		{
			double dis = 1000000000000000;
			double xcord,ycord,zcord;
			for(auto iter = sidnodes2.begin() ; iter != sidnodes2.end() ; iter++)
			{
						Node* n = fem1.get<Node>(*iter);
							double vx,vy,vz,vx1,vy1,vz1;
							vx = n->getCoordX();
							vy = n->getCoordY();
							vz = n->getCoordZ();
							vx1 = rselector[i]->getCoordX();
							vy1 = rselector[i]->getCoordY();
							vz1 = rselector[i]->getCoordZ();

						if(vectors(vx,vy,vz).operator-(vectors(vx1,vy1,vz1)).mod()<dis){
							dis=vectors(n).operator-(vectors(vx1,vy1,vz1)).mod();
							xcord = n->getCoordX();
							ycord = n->getCoordY();
							zcord = n->getCoordZ();

			}
			}
			ycord = 0;
			ratio = 0;
			mid = repo.tpointOnCubicBezier(vec_spline_new,ratio,1);
			diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new,ratio,1);
			float theta = -1*std::atan((zcord-mid->getCoordZ())/(xcord-mid->getCoordX())) + std::atan(diff_mid->getCoordZ()/diff_mid->getCoordX());
			ratio = 0.000625;
			float final = 0;
			

			while(ratio<1)
			{
				mid = repo.tpointOnCubicBezier(vec_spline_new,ratio,1);
				diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new,ratio,1);
				float temp = -1*std::atan((zcord-mid->getCoordZ())/(xcord-mid->getCoordX())) + std::atan(diff_mid->getCoordZ()/diff_mid->getCoordX());
				if((temp - 1.5708)*(temp - 1.5708) < (theta-1.5708)*(theta-1.5708))
				{
					theta = temp;
					final = ratio;
					totallast = std::max(totallast,double(final));

				}
				ratio = ratio + 0.000625;
			}

		
			rselector[i] = repo.perform_rotation(rselector[i],angle*final/3,vectors(25.86021,87.9648,-23.32712),vectors(25.8602,-87.9648,-23.32712));
			rselector[i] = repo.perform_rotation(rselector[i],(angle/3)*(1-(maprd[i]-rmin)/(rmax-maprd[0]))*final*(1-rselector[i]->getCoordY()/185)*(1-rselector[i]->getCoordY()/185)*(1-rselector[i]->getCoordY()/185), vectors(25.8602,87.9648,-23.32712),vectors(25.86021,-87.9648,-23.32712));
		}




		

		*/

		




	// hip rotation
	for(iter = sidnodes.begin() ; iter != sidnodes.end() ; iter++){
		mid = repo.tpointOnCubicBezier(vec_spline_new,ratio,f);
		diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new,ratio,k);
		double cordiZ = fem.get<Node>(*iter)->getCoordZ();
		double cordiX = fem.get<Node>(*iter)->getCoordX();
		double cordiY = fem.get<Node>(*iter)->getCoordY();

		float theta=-atan((cordiZ-mid->getCoordZ())/(cordiX-mid->getCoordX()))+atan(diff_mid->getCoordZ()/diff_mid->getCoordX());
	    
		

		ratio=0.000625;
        float final=0;



		        while(ratio<1){
				mid = repo.tpointOnCubicBezier(vec_spline_new,ratio,f);
				diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new,ratio,k);
				float temp=-atan((cordiZ-mid->getCoordZ())/(cordiX-mid->getCoordX()))+atan(diff_mid->getCoordZ()/diff_mid->getCoordX());
				if((temp-1.5708)*(temp-1.5708)<(theta-1.5708)*(theta-1.5708)){
				theta=temp;
				final=ratio;
		}
		
			ratio=ratio+0.000625;

		        
		}  

		Node* a = fem1.get<Node>(*iter);

		//	a =  perform_rotation(a,(angle)*final,vectors(25.86021,87.9648,-23.32712),vectors(25.8602,-87.9648,-23.32712));

				if( fem1.get<Node>(*iter)->getCoordY()>0 ){
								a =  repo.perform_rotation(a,(angle)*final/3,vectors(25.86021,87.9648,-23.32712),vectors(25.8602,-87.9648,-23.32712));

		
						a = repo.perform_rotation(a,(angle/3)*final*(1-a->getCoordY()/max_y)*(1-a->getCoordY()/max_y)*(1-a->getCoordY()/max_y),  vectors(25.8602,87.9648,-23.32712),vectors(25.86021,-87.9648,-23.32712));
				
				}
				else{
							a = repo.perform_rotation(a,(angle)*final,vectors(25.86021,87.9648,-23.32712),vectors(25.8602,-87.9648,-23.32712));
							a  = repo.perform_rotation(a,(angle/3)*final*(1+a->getCoordY()/max_y)*(1+a->getCoordY()/max_y)*(1+a->getCoordY()/max_y), vectors(25.86021,-87.9648,-23.32712),vectors(25.8602,87.9648,-23.32712));
				
				}

		





				
	



		/*old style
				Node* a = fem1.get<Node>(*iter);

	
		a =  perform_rotation1(a,(angle)*final);

						if( fem1.get<Node>(*iter)->getCoordY()>0 ){
								a =  perform_rotation1(a,(angle)*final);

		
						a = perform_rotation1(a,(angle/3)*final*(1-a->getCoordY()/max_y)*(1-a->getCoordY()/max_y)*(1-a->getCoordY()/max_y));
				
				}
				else{
							a = perform_rotation1(a,(angle/3)*final);
							a  = perform_rotation1(a,(angle/3)*final*(1+a->getCoordY()/max_y)*(1+a->getCoordY()/max_y)*(1+a->getCoordY()/max_y));
				
				}
	old style*/

		
	f++;
		k++;

	}	



	}
		};

	
	}

}
#endif

