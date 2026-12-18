#pragma once
#include "Engine/Render_Command/Render_Command.hpp"
#include "Engine/data_packet/Data_Packet.hpp"
#include "Renderer/Renderer.hpp"
#include <memory>
namespace oak {

class Create_Renderable : public Render_Command {
  public:
    Create_Renderable(std::shared_ptr<Pipeline_Id> pipe_id, std::shared_ptr<Render_Id> r_id,
                      std::shared_ptr<Render_Data> data);
    void execute(Renderer& renderer) override;

  private:
    std::shared_ptr<Pipeline_Id> pipe_id;
    std::shared_ptr<Render_Id> r_id;
    std::shared_ptr<Render_Data> data;

  protected:
};
} // namespace oak
