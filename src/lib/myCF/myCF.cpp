#include "myCF.h"

#include <redland.h>

namespace mycf {

librdf_world* world;
raptor_world* raptor_world_ptr;
librdf_uri *uri;
librdf_storage* storage;
librdf_model* model;
librdf_parser* parser;

bool init()
{
    world = librdf_new_world();
    librdf_world_open(world);
    raptor_world_ptr = librdf_world_get_raptor(world);
    uri=librdf_new_uri(world, (const unsigned char*)"file:/local/usr/src/piper/src/lib/myCF/MyCF2Sat.rdf");
    if(!uri)
        return false;

    storage=librdf_new_storage(world, "memory", "test", NULL);
    if(!storage)
        return false;

    model=librdf_new_model(world, storage, NULL);
    if(!model)
        return false;

    parser=librdf_new_parser(world, NULL, NULL, NULL);
    if(!parser)
        return false;

    if(librdf_parser_parse_into_model(parser, uri, uri, model))
        return false;
    librdf_free_parser(parser);

    return true;
}

}

