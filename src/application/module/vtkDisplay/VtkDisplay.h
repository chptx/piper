#include <QObject>
#include <QString>
#include <QQmlApplicationEngine>

namespace piper {

/** @brief Info module.
 *
 * @author Thomas Lemaire @date 2014
 */
class VtkDisplay : public QObject
{
    Q_OBJECT

public:
    VtkDisplay();

    static QObject* qmlRootObjectPtr;

public slots:
    void display();
    void displayfromHBM();
	void displayEntity();
	void displayEntitybasedHBM();

};


} // namespace piper
