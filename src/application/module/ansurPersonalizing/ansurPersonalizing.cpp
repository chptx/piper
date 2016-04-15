#include "ansurPersonalizing.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>
#include <utility>
#include <functional>

#include <tinyxml/tinyxml2.h>

#include "common/message.h"
#include "common/logging.h"
#include "common/Context.h"
#include "common/XMLValidationProcess.h"


#include "hbm/Metadata.h"
#include "hbm/Landmark.h"
#include "hbm/Helper.h"

using namespace hbm;

namespace piper {
    using namespace hbm;

    namespace AnsurPersonalizing {

        AnsurPersonalizing::AnsurPersonalizing()
        {
            connect(&Context::instance(), &Context::modelChanged, this, &AnsurPersonalizing::computeSections);
            connect(this, &AnsurPersonalizing::modelChanged, &Context::instance(), &Context::modelChanged);
        }

        AnsurPersonalizing::~AnsurPersonalizing() {
        }



        void AnsurPersonalizing::computeSections()
        {
        }



        void AnsurPersonalizing::importAnsurSection(QUrl filename){
            //shortcut
            HumanBodyModel& hbmref = Context::instance().project().model();


            try {
                myANSURpersonalizer.readANSUR_section(filename.toLocalFile().toStdString());
                std::vector<std::string> listing = myANSURpersonalizer.getListANSURSection();
                std::string msg;
                msg = listing[0];
                for (size_t n = 1; n < listing.size(); ++n)
                    msg = msg + " - " + listing[n];
                pInfo() << START << "Determine ANSUR section : " << msg;
                myANSURpersonalizer.apply(hbmref);
                pInfo() << DONE;
            }
            catch (std::exception const& e) {
                pCritical() << e.what();
            }

        }


    }

}
