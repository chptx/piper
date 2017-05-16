/*******************************************************************************
* Copyright (C) 2017 CEESAR, UCBL-Ifsttar                                      *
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
* Contributors to the mesh quality optimization module include: Mesquite       *
* based: Erwan Jolivet (CEESAR); VTK, surface and kriging based: Tomas Janak   *
* (UCBL-Ifsttar)                                                               *
*                                                                              *
* This work has received funding from the European Union Seventh Framework     *
* Program ([FP7/2007-2013]) under grant agreement 605544 [PIPER project]).     *
*                                                                              *
*******************************************************************************/
#include "MeshMesquiteTag.h"

#include <assert.h>
#include <stdlib.h>

using namespace Mesquite2;
namespace piper {
    namespace meshoptimizer {


        MeshMesquiteTag::TagData::~TagData()
        {
            if (elementData)
                free(elementData);
            if (vertexData)
                free(vertexData);
            if (defaultValue)
                free(defaultValue);
        }


        void MeshMesquiteTag::clear()
        {
            for (std::vector<TagData*>::iterator iter = tagList.begin();
                iter != tagList.end(); ++iter)
                if (*iter)
                    delete *iter;

            tagList.clear();
        }

        size_t MeshMesquiteTag::size_from_tag_type(Mesh::TagType type)
        {
            switch (type) {
            case Mesh::BYTE:   return 1;
            case Mesh::BOOL:   return sizeof(bool);
            case Mesh::DOUBLE: return sizeof(double);
            case Mesh::INT:    return sizeof(int);
            case Mesh::HANDLE: return sizeof(void*);
            default: assert(0); return 0;
            }
        }

        size_t MeshMesquiteTag::create(const std::string& name,
            Mesh::TagType type,
            unsigned length,
            const void* defval,
            MsqError& err)
        {
            size_t h = handle(name, err);
            if (h)
            {
                MSQ_SETERR(err)(name, MsqError::TAG_ALREADY_EXISTS);
                return 0;
            }

            if (length == 0 || size_from_tag_type(type) == 0)
            {
                MSQ_SETERR(err)(MsqError::INVALID_ARG);
                return 0;
            }

            TagData* tag = new TagData(name, type, length);
            h = tagList.size();
            tagList.push_back(tag);

            if (defval)
            {
                tag->defaultValue = malloc(tag->desc.size);
                memcpy(tag->defaultValue, defval, tag->desc.size);
            }

            return h + 1;
        }

        size_t MeshMesquiteTag::create(const TagDescription& desc,
            const void* defval,
            MsqError& err)
        {
            size_t h = handle(desc.name.c_str(), err);
            if (h)
            {
                MSQ_SETERR(err)(desc.name.c_str(), MsqError::TAG_ALREADY_EXISTS);
                return 0;
            }

            err.clear();
            if (desc.size == 0 || (desc.size % size_from_tag_type(desc.type)) != 0)
            {
                MSQ_SETERR(err)(MsqError::INVALID_ARG);
                return 0;
            }

            TagData* tag = new TagData(desc);
            h = tagList.size();
            tagList.push_back(tag);

            if (defval)
            {
                tag->defaultValue = malloc(tag->desc.size);
                memcpy(tag->defaultValue, defval, tag->desc.size);
            }

            return h + 1;
        }

        void MeshMesquiteTag::destroy(size_t tag_index, MsqError& err)
        {
            --tag_index;
            if (tag_index >= tagList.size() || 0 == tagList[tag_index])
            {
                MSQ_SETERR(err)(MsqError::TAG_NOT_FOUND);
                return;
            }

            delete tagList[tag_index];
            tagList[tag_index] = 0;
        }

        size_t MeshMesquiteTag::handle(const std::string& name, MsqError& err) const
        {
            for (size_t i = 0; i < tagList.size(); ++i)
                if (tagList[i] && tagList[i]->desc.name == name)
                    return i + 1;

            return 0;
        }

        const TagDescription& MeshMesquiteTag::properties(size_t tag_index, MsqError& err) const
        {
            static TagDescription dummy_desc;
            --tag_index;

            if (tag_index >= tagList.size() || !tagList[tag_index])
            {
                MSQ_SETERR(err)("Invalid tag handle", MsqError::INVALID_ARG);
                return dummy_desc;
            }

            return tagList[tag_index]->desc;
        }


        void MeshMesquiteTag::set_element_data(size_t tag_index,
            size_t num_indices,
            const size_t* index_array,
            const void* values,
            MsqError& err)
        {
            size_t i;
            char* data;
            --tag_index;
            if (tag_index >= tagList.size() || !tagList[tag_index])
            {
                MSQ_SETERR(err)("Invalid tag handle", MsqError::INVALID_ARG);
                return;
            }

            TagData* tag = tagList[tag_index];

            // Get highest element index
            size_t total = tag->elementCount;
            for (i = 0; i < num_indices; ++i)
                if (index_array[i] >= total)
                    total = index_array[i] + 1;

            // If need more space
            if (total > tag->elementCount)
            {
                // allocate more space
                tag->elementData = realloc(tag->elementData, tag->desc.size * total);
                // if a default value, initialize new space with it
                if (tag->defaultValue)
                {
                    data = ((char*)tag->elementData) + tag->elementCount * tag->desc.size;
                    for (i = tag->elementCount; i < total; ++i)
                    {
                        memcpy(data, tag->defaultValue, tag->desc.size);
                        data += tag->desc.size;
                    }
                }
                else
                {
                    memset((char*)tag->elementData + tag->elementCount * tag->desc.size, 0,
                        (total - tag->elementCount) * tag->desc.size);
                }
                tag->elementCount = total;
            }

            // Store passed tag values
            data = (char*)tag->elementData;
            const char* iter = (const char*)values;
            for (i = 0; i < num_indices; ++i)
            {
                memcpy(data + index_array[i] * tag->desc.size, iter, tag->desc.size);
                iter += tag->desc.size;
            }
        }

        void MeshMesquiteTag::get_element_data(size_t tag_index,
            size_t num_indices,
            const size_t* index_array,
            void* values,
            MsqError& err) const
        {
            --tag_index;
            if (tag_index >= tagList.size() || !tagList[tag_index])
            {
                MSQ_SETERR(err)("Invalid tag handle", MsqError::INVALID_ARG);
                return;
            }

            TagData* tag = tagList[tag_index];

            char* iter = (char*)values;
            const char* data = (const char*)tag->elementData;

            for (size_t i = 0; i < num_indices; ++i)
            {
                const void* ptr;
                size_t index = index_array[i];
                if (index >= tag->elementCount)
                {
                    ptr = tag->defaultValue;
                    if (!ptr)
                    {
                        MSQ_SETERR(err)(MsqError::TAG_NOT_FOUND);
                        return;
                    }
                }
                else
                {
                    ptr = data + index * tag->desc.size;
                }

                memcpy(iter, ptr, tag->desc.size);
                iter += tag->desc.size;
            }
        }

        void MeshMesquiteTag::set_vertex_data(size_t tag_index,
            size_t num_indices,
            const size_t* index_array,
            const void* values,
            MsqError& err)
        {
            size_t i;
            char* data;
            --tag_index;
            if (tag_index >= tagList.size() || !tagList[tag_index])
            {
                MSQ_SETERR(err)("Invalid tag handle", MsqError::INVALID_ARG);
                return;
            }

            TagData* tag = tagList[tag_index];

            // Get highest element index
            size_t total = tag->vertexCount;
            for (i = 0; i < num_indices; ++i)
                if (index_array[i] >= total)
                    total = index_array[i] + 1;

            // If need more space
            if (total > tag->vertexCount)
            {
                // allocate more space
                tag->vertexData = realloc(tag->vertexData, tag->desc.size * total);
                // if a default value, initialize new space with it
                if (tag->defaultValue)
                {
                    data = ((char*)tag->vertexData) + tag->vertexCount * tag->desc.size;
                    for (i = tag->vertexCount; i < total; ++i)
                    {
                        memcpy(data, tag->defaultValue, tag->desc.size);
                        data += tag->desc.size;
                    }
                }
                else
                {
                    memset((char*)tag->vertexData + tag->vertexCount * tag->desc.size, 0,
                        (total - tag->vertexCount) * tag->desc.size);
                }
                tag->vertexCount = total;
            }

            // Store passed tag values
            data = (char*)tag->vertexData;
            const char* iter = (const char*)values;
            for (i = 0; i < num_indices; ++i)
            {
                memcpy(data + index_array[i] * tag->desc.size, iter, tag->desc.size);
                iter += tag->desc.size;
            }
        }

        void MeshMesquiteTag::get_vertex_data(size_t tag_index,
            size_t num_indices,
            const size_t* index_array,
            void* values,
            MsqError& err) const
        {
            --tag_index;
            if (tag_index >= tagList.size() || !tagList[tag_index])
            {
                MSQ_SETERR(err)("Invalid tag handle", MsqError::INVALID_ARG);
                return;
            }

            TagData* tag = tagList[tag_index];

            char* iter = (char*)values;
            const char* data = (const char*)tag->vertexData;

            for (size_t i = 0; i < num_indices; ++i)
            {
                const void* ptr;
                size_t index = index_array[i];
                if (index >= tag->vertexCount)
                {
                    ptr = tag->defaultValue;
                    if (!ptr)
                    {
                        MSQ_SETERR(err)(MsqError::TAG_NOT_FOUND);
                        return;
                    }
                }
                else
                {
                    ptr = data + index * tag->desc.size;
                }

                memcpy(iter, ptr, tag->desc.size);
                iter += tag->desc.size;
            }
        }

        bool MeshMesquiteTag::find_vertex_data(size_t& index,
            size_t tag_index,
            size_t num_indices,
            void* values,
            Mesquite2::MsqError& err) const {
            --tag_index;
            if (tag_index >= tagList.size() || !tagList[tag_index])
            {
                MSQ_SETERR(err)("Invalid tag handle", MsqError::INVALID_ARG);
                return false;
            }

            TagData* tag = tagList[tag_index];

            char* iter = (char*)values;
            const char* data = (const char*)tag->vertexData;

            for (size_t i = 0; i < num_indices; ++i)
            {
                const void* ptr;
                ptr = data + i * tag->desc.size;
                if (strcmp((char*)ptr, iter) == 0) {
                    index = i;
                    return true;
                }
            }
            return false;
        }
        
        bool MeshMesquiteTag::find_element_data(size_t& index,
            size_t tag_index,
            size_t num_indices,
            void* values,
            Mesquite2::MsqError& err) const {
            --tag_index;
            if (tag_index >= tagList.size() || !tagList[tag_index])
            {
                MSQ_SETERR(err)("Invalid tag handle", MsqError::INVALID_ARG);
                return false;
            }

            TagData* tag = tagList[tag_index];

            char* iter = (char*)values;
            const char* data = (const char*)tag->elementData;

            for (size_t i = 0; i < num_indices; ++i)
            {
                const void* ptr;
                ptr = data + i * tag->desc.size;
                if (strcmp((char*)ptr, iter) == 0) {
                    index = i;
                    return true;
                }
            }
            return false;
        }
        
        
        bool MeshMesquiteTag::tag_has_vertex_data(size_t tag_index, MsqError& err)
        {
            --tag_index;
            if (tag_index >= tagList.size() || !tagList[tag_index])
            {
                MSQ_SETERR(err)("Invalid tag handle", MsqError::INVALID_ARG);
                return false;
            }

            TagData* tag = tagList[tag_index];
            return 0 != tag->vertexData || tag->defaultValue;
        }

        bool MeshMesquiteTag::tag_has_element_data(size_t tag_index, MsqError& err)
        {
            --tag_index;
            if (tag_index >= tagList.size() || !tagList[tag_index])
            {
                MSQ_SETERR(err)("Invalid tag handle", MsqError::INVALID_ARG);
                return false;
            }

            TagData* tag = tagList[tag_index];
            return 0 != tag->elementData || tag->defaultValue;
        }

        MeshMesquiteTag::TagIterator MeshMesquiteTag::tag_begin()
        {
            size_t index = 0;
            while (index < tagList.size() && tagList[index] == NULL)
                ++index;
            return TagIterator(this, index);
        }

        MeshMesquiteTag::TagIterator MeshMesquiteTag::TagIterator::operator++()
        {
            ++index;
            while (index < tags->tagList.size() && NULL == tags->tagList[index])
                ++index;
            return TagIterator(tags, index);
        }

        MeshMesquiteTag::TagIterator MeshMesquiteTag::TagIterator::operator--()
        {
            --index;
            while (index < tags->tagList.size() && NULL == tags->tagList[index])
                --index;
            return TagIterator(tags, index);
        }

        MeshMesquiteTag::TagIterator MeshMesquiteTag::TagIterator::operator++(int)
        {
            size_t old = index;
            ++index;
            while (index < tags->tagList.size() && NULL == tags->tagList[index])
                ++index;
            return TagIterator(tags, old);
        }

        MeshMesquiteTag::TagIterator MeshMesquiteTag::TagIterator::operator--(int)
        {
            size_t old = index;
            --index;
            while (index < tags->tagList.size() && NULL == tags->tagList[index])
                --index;
            return TagIterator(tags, old);
        }


    }
}
