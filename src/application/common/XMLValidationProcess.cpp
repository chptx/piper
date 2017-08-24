/*******************************************************************************
* Copyright (C) 2017 CEESAR, FITT, INRIA, UCBL-Ifsttar                         *
* This file is part of the PIPER Framework.                                    *
* Version: 1.0.0                                                               *
*                                                                              *
* The PIPER Framework is free software: you can redistribute it and/or modify  *
* it under the terms of the GNU General Public License as published by the     *
* Free Software Foundation, either version 2 of the License, or (at your       *
* option) any later version.                                                   *
*                                                                              *
* The PIPER Framework is distributed in the hope that it will be useful, but   *
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY   *
* or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License     *
* for more details. You should have received a copy of the GNU General Public  *
* License along with the PIPER Framework.                                      *
* If not, see <http://www.gnu.org/licenses/>.                                  *
*                                                                              *
* Contributors include Erwan Jolivet (CEESAR); Aditya Chhabra, Sachiv          *
* Paruchuri, Dhruv Kaushik, Sukhraj Singh, Kshitij Mishra, Anoop Chawla        *
* (FITT); Thomas Lemaire (INRIA); Tomas Janak, Thomas Dupeux, Matthieu Mear    *
* (UCBL-Ifsttar)                                                               *
*                                                                              *
* This work has received funding from the European Union Seventh Framework     *
* Program ([FP7/2007-2013]) under grant agreement 605544 [PIPER project]).     *
*                                                                              *
*******************************************************************************/
#include "XMLValidationProcess.h"

#include <QCoreApplication>
#include <QFileInfo>
#include <QDebug>

namespace piper {

XMLValidationProcess::XMLValidationProcess()
{
    setProcessChannelMode(QProcess::MergedChannels);
    if (QFileInfo(QCoreApplication::applicationDirPath() + "/" +validationProgram()).exists())
        setProgram(QCoreApplication::applicationDirPath() + "/" +validationProgram());
    else
        setProgram(validationProgram());
}

void XMLValidationProcess::setInput(QString const& file, QString const& fileDTD)
{
    QStringList args;
    args << "--noout" << "--huge";
    args << "--dtdvalid" << QCoreApplication::applicationDirPath() + "/" + fileDTD;
    args << file;
    setArguments(args);
}

bool XMLValidationProcess::canBeStarted()
{
    if (QProcess::Running != state())
        start();
    return waitForStarted();
}

bool XMLValidationProcess::isValid()
{
    if (QProcess::Running != state())
        start();
    if (waitForStarted()) {
        waitForFinished();
        return exitStatus()==QProcess::NormalExit && exitCode()==0;
    }
    else
        return false;

}

}
