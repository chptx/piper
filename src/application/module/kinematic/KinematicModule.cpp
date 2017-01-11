#include "KinematicModule.h"

#include <QStringList>
#include <QFile>
#include <QTextStream>

#include <common/helper.h>
#include <common/logging.h>
#include <common/Context.h>
#include <common/OctaveProcess.h>
#include <iostream>
namespace piper {

KinematicModule::KinematicModule()
    : m_testOctaveComputeResult(0)
{}

void KinematicModule::InverseKinematicOctaveCompute()
{
    pInfo() << START << "testOctaveCompute";
    OctaveProcess & op = Context::instance().octaveProcess();
    op.setMatlabCompatibleMode(false);
	op.setScriptPath("kinematic/octave_positionning_tool/mlab/RepositionSkeletonByIK.m");
    QString outputFilePath = QString::fromStdString(tempDirectoryPath("kinematic", true))+"/testOctaveCompute.dat";
	op.setScriptArguments(QStringList() << outputFilePath);
    try {
		op.setOutput();
        op.executeScript();
    }
    catch (std::exception const& e) {
        pCritical() << e.what();
        return;
    }
    QFile outputFile(outputFilePath);
    outputFile.open(QIODevice::ReadWrite | QIODevice::Text);
    QTextStream(&outputFile) >> m_testOctaveComputeResult;
    emit testOctaveComputeResultChanged(m_testOctaveComputeResult);
    pInfo() << DONE;
}

void KinematicModule::DirectKinematicOctaveCompute()
{
	pInfo() << START << "testOctaveCompute";
	OctaveProcess & op = Context::instance().octaveProcess();
	op.setMatlabCompatibleMode(false);
	op.setScriptPath("kinematic/octave_positionning_tool/mlab/RepositionSkeletonByDK.m");
	QString outputFilePath = QString::fromStdString(tempDirectoryPath("kinematic", true)) + "/testOctaveCompute.dat";
	op.setScriptArguments(QStringList() << outputFilePath);
	try {
		op.setOutput();
		op.executeScript();
	}
	catch (std::exception const& e) {
		pCritical() << e.what();
		return;
	}
	QFile outputFile(outputFilePath);
	outputFile.open(QIODevice::ReadWrite | QIODevice::Text);
	QTextStream(&outputFile) >> m_testOctaveComputeResult;
	emit testOctaveComputeResultChanged(m_testOctaveComputeResult);
	pInfo() << DONE;
}

void KinematicModule::OctaveCompute(QString octaveScriptFileText, QUrl inputScriptPath)
{
	pInfo() << START << "testOctaveCompute";
	OctaveProcess & op = Context::instance().octaveProcess();
	op.setMatlabCompatibleMode(false);


	std::cout << "path absolute1 :" << piper::octaveScriptDirectoryPath().toStdString() << std::endl;
	//QFile input(inputScriptPath.toLocalFile());
	
	QFile input("/kinematic/octave_positionning_tool/mlab/CreateReconstitutionListXmlFiles.m");

	std::cout << "path :" << input.fileName().toStdString() << std::endl;
	//op.setWorkingDirectory("D:\pacquaut\Piper\build\bin\share\octave\test\octave_positionning_tool\mlab");
	//op.setWorkingDirectory("D:\pacquaut\Piper\piper\share\octave\test\octave_positionning_tool\mlab");
	std::cout << "path1.5 :" << input.fileName().toStdString() << std::endl;
	op.setScriptPath(input.fileName());


	std::cout << "path2 :" << op.scriptPath().toStdString() << std::endl;

	QString outputFilePath = QString::fromStdString(tempDirectoryPath("kinematic", true)) + "/testOctaveCompute.dat";
	op.setScriptArguments(QStringList() << outputFilePath);
	try {
		op.setOutput();
		op.executeScript();
	}
	catch (std::exception const& e) {
		pCritical() << e.what();
		return;
	}
	QFile outputFile(outputFilePath);
	outputFile.open(QIODevice::ReadWrite | QIODevice::Text);
	QTextStream(&outputFile) >> m_testOctaveComputeResult;
	emit testOctaveComputeResultChanged(m_testOctaveComputeResult);
	pInfo() << DONE;
}

}
