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


				
				std::vector<double> SpinePredictor::cervicalTwist(std::vector<double> fracAngle, double angle){

					//setting the y coordinate as zero

					double disfrac = 0;

					for (int i = 0; i<fracAngle.size(); i++)
					{
						disfrac += fracAngle[i];
					}


					double rel_rotation = angle / disfrac;

					std::vector<double> twistAngle;

					for (int i = 0; i < fracAngle.size(); i++){
						twistAngle.push_back(rel_rotation*fracAngle.at(i));
					}

					return twistAngle;


				}

				void SpinePredictor::cervicalLateralFlexion(std::vector<hbm::Node*> cstore, double angle,  Id FrameId, Metadata& c_meta, hbm::FEModel& c_fem){
					

					
					Frame* axis = new Frame();
					axis = c_fem.get<Frame>(FrameId);

					Coord axisa = c_fem.get<Node>(axis->getOriginId())->get();
//					framein << std::endl << "frame2 origin " << klm[0] << "  " << klm[1] << "  " << klm[2] << std::endl;
					vectors rotaxis(axisa[0], axisa[1], axisa[2]);

					Coord axisb = c_fem.get<Node>(axis->getFirstDirectionId())->get();
//					framein << std::endl << "frame2 1st dir " << klm1[0] << "  " << klm1[1] << "  " << klm1[2] << std::endl;

	

					//setting the y coordinate as zero
					for (int i = 0; i < cstore.size(); i++)
					{
						double y = 0;
						cstore[i]->setCoord(cstore[i]->getCoordX(), y, cstore[i]->getCoordZ());
					}

					// disfrac was just used for testing purposes
					double disfrac = 0;

					for (int i = 0; i<c_meta.apriorinfo.neckLateralAngle.size(); i++)
					{
						disfrac += c_meta.apriorinfo.neckLateralAngle[i];
					}
					// rel_rot is fraction of angle to be distributed to different rotation
					double rel_rotation = angle / disfrac;
					
					std::ofstream spinepredict("spinepredict.k");

					spinepredict << "*NODE";
				

					int knum = 0;
					//original
					for (int i = cstore.size() - 1; i>0; i--)
					{
						spinepredict << endl << setw(8) << knum++ << setw(16) << cstore.at(i)->getCoordX() << setw(16) << cstore.at(i)->getCoordY() << setw(16) << cstore.at(i)->getCoordZ();
					}
					// rotation of centroids
					for (int i = cstore.size() - 1; i>0; i--)
					{
						cstore.at(i) = repo.perform_rotation(cstore.at(i), rel_rotation*c_meta.apriorinfo.neckLateralAngle[i], vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(rotaxis)); // comment here
								spinepredict << endl << setw(8) << knum++ << setw(16) << cstore.at(i)->getCoordX() << setw(16) << cstore.at(i)->getCoordY() << setw(16) << cstore.at(i)->getCoordZ();
					}
					spinepredict << std::endl << "*End";
			}



				std::pair<std::vector<Eigen::MatrixXd>, std::vector<double>> SpinePredictor::cervicalLateralFlexionBasic(std::vector<Eigen::MatrixXd> cstore, double angle, std::vector<double> fracAngle[3], Eigen::MatrixXd axis){

					//setting the y coordinate as zero
					for (int i = 0; i < cstore.size(); i++)
					{
						double y = 0;
						cstore.at(i)(1,0) = 0.0;
					}


					std::vector<Eigen::MatrixXd> modcstore;
					modcstore = cstore;

					double disfrac = 0;

					for (int i = 0; i<fracAngle[0].size(); i++)
					{
						disfrac += fracAngle[0][i];
					}


					double rel_rotation = angle / disfrac;

					std::ofstream spinepredict("spinepredict.k");

					spinepredict << "*NODE";


					int knum = 0;
					//original
					for (int i = cstore.size() - 1; i>0; i--)
					{
						spinepredict << endl << setw(8) << knum++ << setw(16) << cstore.at(i)(0,0) << setw(16) << cstore.at(i)(1,0) << setw(16) << cstore.at(i)(2,0);
					}
					// rotation of centroids
					for (int i = cstore.size() - 1; i>0; i--)
					{
						Eigen::Vector3d ApplyRotation3d(Eigen::Vector3d coordinate, double angle, Eigen::MatrixXd axis);
						Eigen::Vector3d centcord = cstore.at(i);

						modcstore.at(i) = trans.ApplyRotation3d(cstore.at(i),rel_rotation, axis);
						spinepredict << endl << setw(8) << knum++ << setw(16) << cstore.at(i)(0, 0) << setw(16) << cstore.at(i)(1, 0) << setw(16) << cstore.at(i)(2, 0);
					}
					spinepredict << std::endl << "*End";


					std::vector<double> twistAngle;
					twistAngle = cervicalTwist(fracAngle[2], angle);

					std::pair<std::vector<Eigen::MatrixXd>, std::vector<double>> spineop;
					spineop = make_pair(modcstore, twistAngle);

					return spineop;
					
				}


				


	}
}
