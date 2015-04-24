#ifndef CTRL_PT_LOADER
#define CTRL_PT_LOADER


#include <string>
#include <vector>

class CtrlPtLoader {
public:
    CtrlPtLoader(std::string &filename);

    std::vector<double>& getData();
private:
        std::vector<double> _datavec;
};

#endif