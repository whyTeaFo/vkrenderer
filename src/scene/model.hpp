#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "vertex.hpp"

class Model {
    public:
        void load(const std::string& filename);

        const std::vector<Vertex>&   getVertices() const;
        const std::vector<uint32_t>& getIndices() const;

    private:
        std::vector<Vertex>   vertices;
        std::vector<uint32_t> indices;
};
