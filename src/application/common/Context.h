#ifndef PIPER_CONTEXT_H
#define PIPER_CONTEXT_H

#include <QObject>
#include <QUrl>

namespace piper {

/** @brief Context of the application
 *
 * @author Thomas Lemaire @date 2014
 */
class Context : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QUrl modelFile READ modelFile WRITE setModelFile NOTIFY modelFileChanged)

public:
    /// @return the unique context
    static Context& instance();

    void setModelFile(const QUrl& m);
    QUrl modelFile() const;

signals:
    void modelFileChanged();

private:
    // singleton design pattern
    Context();
    Context(Context const&) { }
    Context& operator=(Context const&) { }

    QUrl m_modelFile; ///< current model directory

};

} // namespace piper

#endif
