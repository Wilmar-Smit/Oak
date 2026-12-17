#pragma once

#include "Engine/data_packet/Data_Packet.hpp"
#include "Engine/nodes/Inode.hpp"
#include "Renderer/Renderer.hpp"
namespace oak {

class Rotating_Triangle : public INode {
  private:
    Data_Packet<float> XYZ;
    Data_Packet<float> RGB;
    Render_Id r_id;
    /**
     * @note the engine will be made to store pipelines itself to collect items of the same
     * pipelines probably based on some desciptor that allows same objects to be grouped into one
     * pipeline
     */
    Pipeline_Id p_id;

  public:
    Rotating_Triangle();
    virtual ~Rotating_Triangle();
    /**
     * @brief submit triangle data to the renderer
     * @todo when engine communication exists
     */
    void pre_run() override;

    /**
     * @brief rotate the co_ords and submit to renderer
     * @todo when engine communication exists
     */
    void run(const Engine_Context& ctx) override;

  protected:
};
} // namespace oak
