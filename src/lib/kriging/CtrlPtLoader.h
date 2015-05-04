#ifndef CTRL_PT_LOADER
#define CTRL_PT_LOADER


#include <string>
#include <vector>

namespace piper {
namespace kriging {

class CtrlPtLoader {
public:
    CtrlPtLoader(std::string const& filename);

    std::vector<double>& getData();
private:
        std::vector<double> _datavec;
};

}
}

#endif
