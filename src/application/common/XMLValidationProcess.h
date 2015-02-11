#include <QString>
#include <QProcess>

namespace piper {

class XMLValidationProcess : public QProcess
{
public:
    XMLValidationProcess(QString const& file);
    QString validationProgram() const {return "xmllint";}
    bool canBeStarted();
    bool isValid();
};

}
