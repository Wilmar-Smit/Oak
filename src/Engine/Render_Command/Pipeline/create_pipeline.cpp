#include "create_pipeline.hpp"
#include "Renderer/Renderer.hpp"
#include <iostream>
#include <memory>
namespace oak {

Create_Pipeline::Create_Pipeline(std::shared_ptr<Pipeline_Id> pipe, Pipeline_dsc dsc)
    : pipe_id(pipe), dsc(dsc) {}

void Create_Pipeline::execute(Renderer& renderer) {
    auto pipeline_log = renderer.create_pipeline(dsc);
    if (!pipeline_log) {
        std::cout << "Create_Pipeline FAILED: " << pipeline_log.error() << std::endl;
        return;
    }

    *this->pipe_id = pipeline_log.value();
    std::cout << "Create_Pipeline OK: p_id=" << this->pipe_id->index << std::endl;
}
} // namespace oak
