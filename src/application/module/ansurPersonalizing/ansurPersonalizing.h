#include <QObject>
#include <QString>
#include <QUrl>

#include "hbm/HumanBodyModel.h"
#include "ANSURpersonalizer/ANSURpersonalizer.h"

namespace piper {

    namespace AnsurPersonalizing {



        /** @brief AnsurPersonalizing module.
         *
         * @author Erwan Jolivet @date 2016
         */
        class AnsurPersonalizing : public QObject
        {
            Q_OBJECT

        public:
            AnsurPersonalizing();
            ~AnsurPersonalizing();


            Q_INVOKABLE void importAnsurSection(QUrl filename);


        public slots:
            void computeSections();

        signals:
            void modelChanged();


        private:
            ANSURpersonalizer myANSURpersonalizer;



        };

    }

} // namespace piper
