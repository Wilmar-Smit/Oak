#pragma once

namespace oak {
class Renderer {
  private:
  protected:
  public:
    Renderer() {};
    virtual ~Renderer() {};
    /**
     * @brief Does a simple draw to the app to test the api connection works
     */
    virtual void Draw_test() = 0;

    /**
     * @brief Draws the given resources converted to its preferred platform using pointer exchange
     *
     * @Description It will convert oak data descriptions into renderer specific objects
     * This will be oak pipelines (roots if you will ;) ) that explicitely format the data similarly
     * as to how vulkan and webgpu set strict pipelines. In doing so the engine can generate the
     * formats needed to render the objects using nodes where .
     */
    virtual void Draw(/* Engine resources TDB */) = 0;
};
} // namespace oak
