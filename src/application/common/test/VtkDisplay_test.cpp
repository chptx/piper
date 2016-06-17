#include "gtest/gtest.h"
#include "common/logging.h"
#include "hbm/HumanBodyModel.h"

#include "common/VtkDisplay.h"

#include <QCoreApplication>
#include <qquickitem.h>
#include <QQuickWindow>
#include <QApplication>

using namespace piper;

class VtkDisplay_test : public ::testing::Test {

protected:
    
    virtual void SetUp() {
        hbm.setSource("../formatrules/Formatrules_LSDyna_Fixed.pfr", "meshoptimizer_optim_quality_3.pmr", "meshoptimizer_optim_quality_3.dyn", piper::units::Length::mm);
    }

    void loadScene()
    {
        hbm.fem().getFEModelVTK()->setMeshAsEntities(hbm.metadata().entities(), hbm.fem(), true);
        auto map = hbm.fem().getFEModelVTK()->getVTKEntityMesh();
        for (auto it = map->begin(); it != map->end(); it++)
        {
            display.AddVtkPointSet(it->second, it->first, DISPLAY_MODE::ENTITIES); // if at least one adding fails, stop the process
            display.SetObjectColor(it->first, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.8);
        }
    }

    void renderScene() 
    {

    }

    hbm::HumanBodyModel hbm;
    VtkDisplay display;
    QQuickItem *parentRect;
    QVTKFrameBufferObjectItem *framebuffer;
    QQmlApplicationEngine engine;
};

TEST_F(VtkDisplay_test, loadingData) {
    loadScene();
    auto map = hbm.fem().getFEModelVTK()->getVTKEntityMesh();
    EXPECT_TRUE(display.HasActor("Entity_1"));
    EXPECT_TRUE(display.HasActor("LSHELL5"));
    EXPECT_TRUE(display.HasActor("Entity_3"));
    EXPECT_TRUE(display.HasActor("Skin"));

    char **argv;
    int argc = 0;
    QApplication app(argc, argv);
    engine.load(QUrl(QStringLiteral("qrc:/VtkDisplay_test_window.qml")));
    display.qmlEngine = &engine;

    display.RegisterToQmlContextAs("test_display");
    //const QString framebufferName(std::string("framebuffer").c_str());
    //display.setFrameBuffer(engine.findChild<QVTKFrameBufferObjectItem *>(framebufferName));
    app.processEvents();

    display.HighlightPoints("Entity_1");
    EXPECT_TRUE(display.HasActor("Entity_1_pointHighlights_"));
}