#include <QObject>
#include <QUrl>

namespace piper {

/** Context of the application
 *
 * @author Thomas Lemaire @date 2014
 */
class Context : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QUrl modelDir READ modelDir WRITE setModelDir NOTIFY modelDirChanged)

public:
    /// @return the unique context
    static Context& instance();

    void setModelDir(const QUrl& m);
    QUrl modelDir() const;

signals:
    void modelDirChanged();

private:
    // singleton design pattern
    Context();
    Context(Context const&) { }
    Context& operator=(Context const&) { }

    QUrl m_modelDir; ///< current model directory

};

} // namespace piper
