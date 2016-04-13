#include <QObject>
#include <QString>
#include <QUrl>

#include "hbm/HumanBodyModel.h"

namespace piper {
namespace kriging {
/** @brief Kriging module.
 *
 * @author Thomas Dupeux @date 2015
 */
class Kriging : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString info READ info NOTIFY infoChanged)

public:
    Kriging();
    ~Kriging();

    QString info() const;
    void setResultinHistory(std::string const& name);

    Q_INVOKABLE bool doKriging();
    Q_INVOKABLE void loadCtrlPtSrc(QUrl filename);
    Q_INVOKABLE void loadCtrlPtDest(QUrl filename);
    Q_INVOKABLE void loadCtrlPtNugget(QUrl filename);
    Q_INVOKABLE void setResultinHistory(QString const& name);

    Q_INVOKABLE void doANSUR_controlpoint();



public slots:
    void kriging();

signals:
    void infoChanged();
    void modelChanged();


private:
    QString m_info;
    piper::hbm::Nodes m_nodes;

    void definePlaneSection(piper::hbm::HumanBodyModel& model, std::string const& entityname, std::string const& entityframename, std::string const& proxlandmark, std::string const& distlandmark, std::string const& skin, double const position);

};

}
} // namespace piper
