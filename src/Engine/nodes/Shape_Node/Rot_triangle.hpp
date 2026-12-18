#pragma once

#include "Engine/data_packet/Data_Packet.hpp"
#include "Engine/nodes/Inode.hpp"
#include "Renderer/Renderer.hpp"
#include <memory>
namespace oak {

class Rotating_Triangle : public INode {
  private:
    Data_Packet<float> XY;
    Data_Packet<float> RGB;
    std::shared_ptr<Render_Id> r_id{};
    std::shared_ptr<Pipeline_Id> p_id{};

  public:
    Rotating_Triangle();
    virtual ~Rotating_Triangle();

    void pre_run(Engine_Context& ctx) override;

    /**
     * @brief rotate the co_ords and submit to renderer
     * @todo when engine communication exists
     */
    void run(Engine_Context& ctx) override;

  protected:
};
} // namespace oak
