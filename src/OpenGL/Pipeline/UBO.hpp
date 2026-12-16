#pragma once
#include "Engine/data_packet/Data_Packet.hpp"
#include <cstddef>
#include <glbinding/gl/types.h>
namespace oak::GL {

/**
 * @brief Uniform buffer one stored inside
 */
class UBO {
  private:
    gl::GLuint UBO_ID;
    size_t size_Bytes = -1;
    size_t bind_location = -1;

  public:
    UBO(const Render_Data& data, size_t bind_location);
    ~UBO();
    void update(const Render_Data& data);
    void bind();
};
} // namespace oak::GL
