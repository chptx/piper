#include "batch.h"
#include "logging.h"

#include "contours/ParseContourCL.h"

namespace piper {

    void readContourCL(hbm::FEModel& c_fem, hbm::Metadata& c_meta) {
        pInfo() << INFO << "Parse ContourCL" ;
        piper::contours::ParseContourCL contour_obj;
        contour_obj.readContourCLxml(c_fem,c_meta);
    }

}



















