#include <etugl/Buffers.hpp>
#include <etugl/VertexLayout.hpp>
#include <core/logging.hpp>
#include <core/common.hpp>
#include <etugl/VertexArray.hpp>
#include <cstddef>
#include <core/error.hpp>
#include <vector>

namespace etugl {

core::Result<VertexArray> VertexArray::create(const VertexBuffer& vbo,
                                              const IndexBuffer& ebo,
                                              const VertexLayout layout,
                                              const size_t num_elements)
{
    auto va = VertexArray();
    va.m_NumElements = num_elements;

    glGenVertexArrays(1, &va.m_ID);
    REQUIRE(va.m_ID != 0, "glGenVertexArrays: FAILED", -1);

    glBindVertexArray(va.m_ID);

    vbo.bind();
    layout.bind();
    ebo.bind();

    glBindVertexArray(0);
    core::logging::info("VertexArray create: SUCCESS", VAR(va.m_ID));
    return va;
}

core::Result<VertexArray> VertexArray::create(const std::vector<float>& vertices,
                                              const std::vector<u32>& indices,
                                              const VertexLayout layout)
{
    auto va = VertexArray();
    va.m_NumElements = indices.size();

    va.m_VBO = TRY(VertexBuffer::create(vertices));
    va.m_EBO = TRY(IndexBuffer::create(indices));

    glGenVertexArrays(1, &va.m_ID);
    REQUIRE(va.m_ID != 0, "glGenVertexArrays: FAILED", -1);

    glBindVertexArray(va.m_ID);

    va.m_VBO->bind();
    layout.bind();
    va.m_EBO->bind();

    glBindVertexArray(0);
    core::logging::info("VertexArray create: SUCCESS", VAR(va.m_ID));

    return va;
}

VertexArray::~VertexArray() {
    if (m_ID != 0) {
        u32 id = m_ID;
        glDeleteVertexArrays(1, &m_ID);
        core::logging::info("VertexArray destroy: SUCCESS", VAR(id));
    }
}

}
