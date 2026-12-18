#include "Engine/Render_Command/Pipeline/set_uniform.hpp"
#include <iostream>
namespace oak {
Set_Uniform::Set_Uniform(std::shared_ptr<Render_Id> r_id, std::shared_ptr<Render_Data> data)
    : r_id(r_id), p_id(nullptr), data(data) {}

Set_Uniform::Set_Uniform(std::shared_ptr<Pipeline_Id> p_id, std::shared_ptr<Render_Data> data)
    : r_id(nullptr), p_id(p_id), data(data) {};

void Set_Uniform::execute(Renderer& renderer) {

    if (r_id) {
        auto uniform_log = renderer.set_renderable_uniform(r_id, *data);

        if (!uniform_log) {
            std::cout << "Set_Uniform Renderable FAILED : " << uniform_log.error() << std::endl;
            return;
        }
    }

    if (p_id) {
        auto uniform_log = renderer.set_pipeline_uniform(p_id, *data);

        if (!uniform_log) {
            std::cout << "Set_Uniform Pipeline FAILED: " << uniform_log.error() << std::endl;
            return;
        }
    }
};

} // namespace oak
