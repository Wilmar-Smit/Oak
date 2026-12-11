#pragma once

#include "Renderer/Pipeline.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include <cstddef>
#include <memory>
#include <vector>
namespace oak {

const static size_t INVALID_INDEX = 0;
struct Render_Id {

    size_t pipeline_index = INVALID_INDEX;
    size_t buffer_index = INVALID_INDEX;

    bool isValid() const {
        return pipeline_index != INVALID_INDEX && buffer_index != INVALID_INDEX;
    }
    bool operator==(const Render_Id&) const = default;
};

struct Pipeline_Id {
    size_t id = 0;
    bool isValid() const { return id != INVALID_INDEX; }
    bool operator==(const Pipeline_Id&) const = default;
};

class Renderer {
  private:
    std::vector<std::unique_ptr<Pipeline>> pipelines;

  protected:
  public:
    Renderer() {};
    virtual ~Renderer() {};

    const Render_Id create_renderable(Pipeline_Id pipe, const void* data, size_t sizeBytes);
    void update_renderable(Render_Id& renderable, const void* data, size_t sizeBytes);
    const Pipeline_Id create_pipeline(Pipeline_dsc dsc);

    /**
     * @brief Does a simple draw to the app to test the api connection works
     */
    virtual void Draw_test() = 0;

    /**
     * @brief Draws the given resources converted to its preferred platform using pointer exchange
     *
     */
    virtual void Draw() = 0;

    /**
     * @brief Submits data to be put into new / existing pipelines by the renderer
     *
     * @description used for submitting data additions to the the renderer. Renderer will place into
     * lists it maintains. Initially everything is allocated its own VBO, VAO. planned additions are
     * Static mesh allocations where individual meshes that do not change are combined into one
     * larger mesh if they share a material dev must explictely state they will not move.
     *
     */
    virtual void Submit() = 0;
};
} // namespace oak
