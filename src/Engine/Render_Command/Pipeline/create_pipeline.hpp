#pragma once
#include "Engine/Render_Command/Render_Command.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include "Renderer/Renderer.hpp"
#include <memory>
namespace oak {

class Create_Pipeline : public Render_Command {
  public:
    Create_Pipeline(std::shared_ptr<Pipeline_Id> pipe_id, Pipeline_dsc dsc);
    void execute(Renderer& renderer) override;

  private:
    std::shared_ptr<Pipeline_Id> pipe_id;
    Pipeline_dsc dsc;

  protected:
};
} // namespace oak
