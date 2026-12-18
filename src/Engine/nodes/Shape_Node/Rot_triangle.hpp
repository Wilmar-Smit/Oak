#pragma once

#include "Engine/data_packet/Data_Packet.hpp"
#include "Engine/nodes/Inode.hpp"
#include "Renderer/Renderer.hpp"
#include <glm/ext/matrix_float4x4.hpp>
#include <memory>
namespace oak {

struct alignas(16) ObjectUBO {
    glm::mat4 model;
};

class Rotating_Triangle : public INode {
  private:
    Data_Packet<float> XY;
    Data_Packet<float> RGB;
    glm::mat4 model_mat{1};
    std::shared_ptr<Render_Id> r_id;
    std::shared_ptr<Pipeline_Id> p_id;
    std::shared_ptr<Render_Data> render_data;
    std::shared_ptr<Render_Data> uniform_data;
    float rotation_val = 5;

  public:
    Rotating_Triangle();
    virtual ~Rotating_Triangle();

    void setup(Engine_Context& ctx) override;

    /**
     * @brief rotate the co_ords and submit to renderer
     * @todo when engine communication exists
     */
    void update_self(Engine_Context& ctx) override;

  protected:
};
} // namespace oak
