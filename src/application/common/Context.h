#ifndef PIPER_CONTEXT_H
#define PIPER_CONTEXT_H

#include <memory>

#include <QObject>
#include <QUrl>

#include <hbm/HumanBodyModel.h>

namespace piper {

/** @brief Context of the application
 *
 * @author Thomas Lemaire @date 2014
 */
class Context : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QUrl modelFile READ modelFile NOTIFY modelFileChanged)

public:
    /// @return the unique context
    static Context& instance();

    QUrl modelFile() const;

    hbm::HumanBodyModel& model();

public slots:
    void newModel(hbm::FE_FORMAT sourceFormat, const QUrl& sourceModelFile);
    void openModel(const QUrl& modelFile);

signals:
    void modelFileChanged();

private:
    // singleton design pattern
    Context();
    Context(Context const&) { }
    Context& operator=(Context const&) { }

    QUrl m_modelFile; ///< current model
    std::unique_ptr<hbm::HumanBodyModel> m_model;

};

} // namespace piper

#endif
