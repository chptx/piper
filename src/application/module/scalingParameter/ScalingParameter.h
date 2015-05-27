#include <QObject>
#include <QString>
#include <QUrl>

#include "common/Context.h"

namespace piper {
namespace scalingparameter {

class ScalingParameter : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString info READ info NOTIFY infoChanged)

public:
    ScalingParameter();

    QString info() const;
    
    Q_INVOKABLE void doScaling();
    Q_INVOKABLE void loadScaling( QUrl filename);

public slots:
    void scaling();

signals:
    void infoChanged();
    void modelChanged();


private:
    QString m_info;

	std::map<std::string, double> m_scalingvalues;

	void applyscaling( piper::hbm::HumanBodyModel& hbm, std::string& name, piper::hbm::SId& sid, double scalefactor);

};

}
}