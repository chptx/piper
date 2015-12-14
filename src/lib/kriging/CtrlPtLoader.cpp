#include "CtrlPtLoader.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace piper {
namespace kriging {

CtrlPtLoader::CtrlPtLoader(const std::string &filename){
    _datavec.clear();

    std::ifstream myFile;
    myFile.open(filename);
    if(!myFile.is_open()){
        std::cerr<<" unable to open "<<filename<<std::endl;
        return;
    }
    std::cerr<<" open "<<filename<<std::endl;
  

    double data;
    std::string myString;
    while(!myFile.eof())
    {
        getline(myFile, myString);
        std::stringstream elem(myString.c_str());
        while(elem >> data){
            _datavec.push_back(data);
        }
    }

    myFile.close();
    std::size_t toto = _datavec.size();
    std::cerr<<" got "<<_datavec.size()<<std::endl;


}

std::vector<double>& CtrlPtLoader::getData(){
    return _datavec;
}

}
}
