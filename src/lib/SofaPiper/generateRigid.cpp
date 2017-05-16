/*******************************************************************************
* Copyright (C) 2017 INRIA                                                     *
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
* Contributors include Thomas Lemaire (INRIA)                                  *
*                                                                              *
* This work has received funding from the European Union Seventh Framework     *
* Program ([FP7/2007-2013]) under grant agreement 605544 [PIPER project]).     *
*                                                                              *
*******************************************************************************/
#include "generateRigid.h"

#pragma warning(push, 0)
#include <sofa/defaulttype/Vec.h>
#include <sofa/helper/GenerateRigid.h>
#pragma warning(pop)

#include "MeshPiper.h"

namespace sofaPiper {

std::vector<double> generateRigid(piper::hbm::HumanBodyModel const& model, std::string const& entityName, double density)
{
    sofa::helper::io::MeshPiper mesh(model, entityName);
    sofa::helper::GenerateRigidInfo rigid;
    sofa::helper::generateRigid(rigid, &mesh, entityName, density);

    std::vector<double> result;

    result.push_back(rigid.mass);
    int i,j;
    for (i=0;i<3;++i)
        result.push_back(rigid.com[i]);
    for (i=0;i<3;++i)
        result.push_back(rigid.inertia_diagonal[i]);
    for (i=0;i<4;++i)
        result.push_back(rigid.inertia_rotation[i]);
    for (i=0;i<3;++i)
        for (j=i;j<3;++j)
            result.push_back(rigid.inertia(i,j));

    return result;
}

}
