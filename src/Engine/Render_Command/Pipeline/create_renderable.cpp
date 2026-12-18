#include "create_renderable.hpp"
#include "Engine/data_packet/Data_Packet.hpp"
#include "Renderer/Renderer.hpp"
#include <iostream>
#include <memory>
namespace oak {

Create_Renderable::Create_Renderable(std::shared_ptr<Pipeline_Id> pipe_id,
                                     std::shared_ptr<Render_Id> r_id,
                                     std::shared_ptr<Render_Data> data)
    : pipe_id(pipe_id), r_id(r_id), data(data) {}

void Create_Renderable::execute(Renderer& renderer) {
    auto render_log = renderer.create_renderable(*pipe_id, *data);
    if (!render_log) {
        std::cout << "Create_Renderable FAILED: " << render_log.error() << std::endl;
        return;
    }

    *this->r_id = *render_log.value();
    std::cout << "Create_Renderable OK: p_id=" << pipe_id->index << " r_id=" << r_id->buffer_index
              << " bytes=" << data->size_bytes << std::endl;
}
} // namespace oak
