#include "SpinePredictor.h"

using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {

                SpinePredictor::SpinePredictor() {
		}

                SpinePredictor::~SpinePredictor()
		{
		}

				void SpinePredictor::cervicalLateralFlexion(std::vector<hbm::Node*> cstore, std::vector<std::vector<hbm::Node*> > all_nodes, double angle, vector<double> fracAngle){
					

					vector<vector<Node*> > all_nodes;
					
					//setting the y coordinate as zero
					for (int i = 0; i < cstore.size(); i++)
					{
						double y = 0;
						cstore[i]->setCoord(cstore[i]->getCoordX(), y, cstore[i]->getCoordZ());
					}

					// disfrac was just used for testing purposes
					double disfrac = 0;

					for (int i = 0; i<fracAngle.size(); i++)
					{
						disfrac += fracAngle[i];
					}
					// rel_rot is fraction of angle to be distributed to different rotation
					double rel_rotation = angle / disfrac;

					double rel_rotation = angle / disfrac;
					// rotation of bones
					for (int i = cstore.size() - 1; i>0; i--)
					{
						for (int j = i - 1; j >= 0; j--)
						{
							for (int k = 0; k<all_nodes[j].size(); k++)
							{
								all_nodes[j][k] = repo.perform_rotation(all_nodes[j][k], rel_rotation*fracAngle[i], vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0))); // comment here
								std::cout << j << "   " << i << std::endl;
							}
						}
					}

			}



	}
}
