#include <QString>
#include <QProcess>

namespace piper {

/**
 * @brief The XMLValidationProcess class configure a QProcess ready to check a piper model
 *
 * @author Thomas Lemaire @date 2015
 */
class XMLValidationProcess : public QProcess
{
public:
    XMLValidationProcess(QString const& file);
    QString validationProgram() const {return "xmllint";}
    bool canBeStarted();
    bool isValid();
};

}
