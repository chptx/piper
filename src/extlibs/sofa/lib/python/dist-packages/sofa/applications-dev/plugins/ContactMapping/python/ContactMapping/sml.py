import StructuralAPI

def insertContact(contactModel, rigids, param):
    # TODO: convert units. compliances on distances are in s^2/kg
    # todo: contacts between deformables
    return StructuralAPI.Contact(rigids[contactModel.surfaces[0].solid.id].collision, contactModel.surfaces[0].mesh.group[contactModel.surfaces[0].group].index, rigids[contactModel.surfaces[1].solid.id].collision, contactModel.surfaces[1].mesh.group[contactModel.surfaces[1].group].index, contactModel.name, param.contactCompliance)
    
