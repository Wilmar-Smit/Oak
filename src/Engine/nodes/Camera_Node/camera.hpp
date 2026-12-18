#pragma once

#include "Engine/data_packet/Data_Packet.hpp"
#include "Engine/nodes/Node.hpp"
#include <glm/ext/matrix_float4x4.hpp>

namespace oak {

struct alignas(16) CameraUBO {
    glm::mat4 view_proj;
};

class Camera : public Node {
  private:
    CameraUBO camera{0};
    std::shared_ptr<Render_Data> uniform_data;

  public:
    Camera();
    virtual ~Camera();

    void setup(Engine_Context& ctx) override;

    void update_self(Engine_Context& ctx) override;

  protected:
};
} // namespace oak
