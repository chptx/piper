#include <iostream>
#include <fstream>
#include <string>
#include <sstream> 

using namespace std;

int main(){

	ifstream flux("D:/pacquaut/Documents/octave_positionning_tool/mlab/kinematic/piper_zero.txt", ios::in);
	if (flux){
		string line;
		int n = 5; // si on veut recuperer la 6 eme ligne
		int i = 0;
		int limit;
		int nb_joints;
		int const tailleX(4);
		int const tailleY(4);
		string tableau[tailleX][tailleY];

		string word;
		string rx;
		string ry;
		string rz;

		while (!flux.eof()){

			getline(flux, line);

			if (i == 4)
			{
				cout << line << endl;
				stringstream(line) >> nb_joints;
			}
			limit = n + nb_joints;
			if (i >= n && i < limit)
			{
				cout << line << endl;
				stringstream(line) >> word >> rx >> ry >> rz;
				//for (int l = 0; l < 4; l++) {
				tableau[0][0] = word;
				tableau[0][1] = rx;
				tableau[0][2] = ry;
				tableau[0][3] = rz;
				cout << tableau[0][0] << endl;
				cout << tableau[0][1] << endl;
				cout << tableau[0][2] << endl;
				cout << tableau[0][3] << endl;
				//}
				//cout << word << endl;
				//cout << rx << endl;
				//cout << ry << endl;
				//cout << rz << endl;


			}
			i++;
		}
		flux.close();
	}
	else{
		cout << "ERROR: file impossible to open";
	}
	system("PAUSE");

	return 0;
}