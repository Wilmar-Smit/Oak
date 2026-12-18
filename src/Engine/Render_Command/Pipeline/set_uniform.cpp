#include "Engine/Render_Command/Pipeline/set_uniform.hpp"
#include <iostream>
namespace oak {
Set_Uniform::Set_Uniform(std::shared_ptr<Render_Id> r_id, std::shared_ptr<Render_Data> data)
    : r_id(r_id), data(data) {}
void Set_Uniform::execute(Renderer& renderer) {

    auto uniform_log = renderer.set_renderable_uniform(r_id, *data);

    if (!uniform_log) {
        std::cout << "Set_Uniform FAILED: " << uniform_log.error() << std::endl;
        return;
    }
};

} // namespace oak
