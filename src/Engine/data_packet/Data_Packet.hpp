#pragma once

#include <cstddef>
#include <expected>
#include <initializer_list>
#include <string>
#include <vector>
namespace oak {

/**
 * @brief data used directly by the renderer
 */
struct Render_Data {

    void* data;
    size_t size_bytes;
};

/**
 * @brief data used to create render data with an O(n) method to combine sets of them based on their
 * stride
 *
 */
template <class T>
class Data_Packet {

  private:
    std::vector<T> data;
    size_t stride = 0;

  public:
    size_t get_stride() const { return stride; }
    const std::vector<T>& get_data() const { return data; }

    Data_Packet(std::vector<T> data, size_t stride) : data(data), stride(stride) {}

    /**
     * @brief O(n) method to combine different render datas
     */
    static std::expected<Render_Data, std::string>
    combine(std::initializer_list<Data_Packet<T>*> packets) {

        if (check_strides(packets) == false) {
            return std::unexpected("Each data packet does not have the same number of strides");
        }

        size_t total_size = 0;
        size_t total_stride = 0;

        get_size(packets, total_size, total_stride);

        T* data = new T[total_size];

        size_t offset = 0;

        for (const auto& packet : packets) {
            size_t packet_stride = packet->get_stride();
            size_t num_strides = packet->get_data().size() / packet_stride;

            for (size_t stride = 0; stride < num_strides; ++stride) {
                for (size_t index = 0; index < packet_stride; ++index) {
                    data[stride * total_stride + offset + index] =
                        packet->get_data()[stride * packet_stride + index];
                }
            }

            offset += packet_stride;
        }
        return Render_Data{.data = data, .size_bytes = total_size * sizeof(T)};
    }

    static void get_size(std::initializer_list<Data_Packet<T>*>& packets, size_t& size,
                         size_t& total_stride) {

        size = 0;
        total_stride = 0;
        for (auto& packet : packets) {
            size += packet->get_data().size();
            total_stride += packet->get_stride();
        }
    }

    /**
     * @brief checks that all data packets have the same number of strides
     * @return true if valid, false if invalid
     */
    static bool check_strides(std::initializer_list<Data_Packet<T>*>& packets) {

        size_t size = packets.begin()[0]->get_data().size();
        size_t stride = packets.begin()[0]->get_stride();

        int expected_stride = size / stride;
        int actual_stride = 0;

        for (auto& packet : packets) {
            size = packet->get_data().size();
            stride = packet->get_stride();

            actual_stride = size / stride;
            if (actual_stride != expected_stride) {
                return false;
            }
        }

        return true;
    }
};
} // namespace oak
