#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

#include <stdexcept>
#include <unordered_map>

#include "model.hpp"

void Model::load(const std::string& filename) {
    vertices.clear();
    indices.clear();

    tinyobj::attrib_t                   attrib;
    std::vector<tinyobj::shape_t>       shapes;
    std::vector<tinyobj::material_t>    materials;
    std::string                         warn, err;
    std::unordered_map<Vertex, uint32_t> uniqueVertices;

    if (!tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, filename.c_str())) {
        throw std::runtime_error(warn + err);
    }

    for (const auto& shape : shapes) {
        for (const auto& index : shape.mesh.indices) {
            Vertex vertex{};

            vertex.pos = {
                attrib.vertices[3 * index.vertex_index + 0],
                attrib.vertices[3 * index.vertex_index + 1],
                attrib.vertices[3 * index.vertex_index + 2]
            };

            vertex.texCoord = {
                attrib.texcoords[2 * index.texcoord_index + 0],
                1.0f - attrib.texcoords[2 * index.texcoord_index + 1]
            };

            vertex.color = {1.0f, 1.0f, 1.0f};

            // if vertex EXISTS in uniqueVertice, inserted returns false
            // and it returns the iterator to the existing vertex's pair
            auto [it, inserted] = uniqueVertices.insert({vertex, static_cast<uint32_t>(vertices.size())});
            if (inserted) {
                vertices.push_back(vertex);
            }

            indices.push_back(it->second);
        }
    }
}

const std::vector<Vertex>& Model::getVertices() const {
    return vertices;
}

const std::vector<uint32_t>& Model::getIndices() const {
    return indices;
}
