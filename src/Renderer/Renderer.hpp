#pragma once

#include "Engine/data_packet/Data_Packet.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include <cstddef>
#include <expected>
#include <memory>
#include <string>

namespace oak {

struct Render_Id {

    size_t pipeline_index = -1;
    size_t buffer_index = -1;
    bool operator==(const Render_Id&) const = default;
};

struct Pipeline_Id {
    size_t index = -1;
    bool operator==(const Pipeline_Id&) const = default;
};

/**
 * @brief general interface for renderers (future switch to vulkan maybe :) )
 * @details the interface the engine can interact with since no rendering details are exposed.
 * Layouts etc are described and loosely updated by engine
 */
class Renderer {
  private:
  protected:
  public:
    Renderer() {};
    virtual ~Renderer() {};

    /**
     * @brief creates a render object to create a vbo
     */
    virtual std::expected<const std::shared_ptr<Render_Id>, std::string>
    create_renderable(const Pipeline_Id& pipe, Render_Data& data) = 0;

    /**
     * @brief updates a render object to for a vbo
     */
    virtual void update_renderable(const std::shared_ptr<Render_Id>& renderable,
                                   Render_Data& data) = 0;

    /**
     * @brief delete a render object using the id
     */
    virtual void delete_renderable(std::shared_ptr<Render_Id>& renderable) = 0;

    /**
     * @brief create a pipeline (need to create a builder that can create Pipeline descriptor)
     */
    virtual std::expected<const Pipeline_Id, std::string>
    create_pipeline(const Pipeline_dsc& dsc) = 0;

    virtual std::expected<bool, std::string> set_renderable_uniform(std::shared_ptr<Render_Id> r_id,
                                                                    Render_Data& data) = 0;

    virtual std::expected<bool, std::string> set_pipeline_uniform(std::shared_ptr<Pipeline_Id> r_id,
                                                                  Render_Data& data) = 0;

    /**
     * @brief Draws each pipelines data
     *
     */
    virtual void render() = 0;

    /**
     * @brief submits a test pipeline
     */
    virtual void submit_test() = 0;
};
} // namespace oak
