#include <QCoreApplication>

#include <gtest/gtest.h>

#include <common/logging.h>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    piper::LoggingParameter::instance().addMessageHandler(piper::consoleMessageHandler);
    piper::LoggingParameter::instance().addMessageHandler(piper::gtestMessageHandler);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
