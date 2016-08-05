#include <QObject>
#include <QString>
#include <QStringList>

namespace piper {

class SpinePredictor : public QObject {
    Q_OBJECT

public:

    Q_INVOKABLE QStringList postureNames() const;

    Q_INVOKABLE void compute(QString sourcePosture, QString targetPosture, double postureValue);

};

}
