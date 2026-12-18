#pragma once

#include <cstddef>
#include <cstring>
#include <expected>
#include <initializer_list>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace oak {

/**
 * @brief data used directly by the renderer
 */
struct Render_Data {
    std::shared_ptr<void> data;
    size_t size_bytes = 0;

    template <typename T>
    static Render_Data create(T value) {
        return {std::make_shared<T>(std::move(value)), sizeof(T)};
    }
};
/**
 * @brief data used to create render data with an O(n) method to combine sets of them based on their
 * stride
 */
template <class T>
class Data_Packet {
  private:
    std::vector<T> data;
    size_t stride = 0;

  public:
    size_t get_stride() const { return stride; }
    const std::vector<T>& get_data() const { return data; }

    Data_Packet(std::vector<T> data, size_t stride) : data(std::move(data)), stride(stride) {}

    Data_Packet(size_t stride) : stride(stride) {};
    /**
     * @brief O(n) method to combine different render datas
     */
    static std::expected<Render_Data, std::string>
    combine(std::initializer_list<const Data_Packet<T>*> packets) {
        if (packets.size() == 0) {
            return std::unexpected("No data packets provided");
        }

        if (check_strides(packets) == false) {
            return std::unexpected("Each data packet does not have the same number of strides");
        }

        size_t total_size = 0;
        size_t total_stride = 0;

        get_size(packets, total_size, total_stride);

        if (total_size == 0) {
            return std::unexpected("Data packets are empty");
        }

        size_t size_bytes = total_size * sizeof(T);
        auto buffer = std::make_shared<std::byte[]>(size_bytes);

        size_t offset = 0;

        for (const auto& packet : packets) {
            size_t packet_stride = packet->get_stride();
            size_t num_strides = packet->get_data().size() / packet_stride;

            for (size_t stride = 0; stride < num_strides; ++stride) {
                std::memcpy(buffer.get() + (stride * total_stride + offset) * sizeof(T),
                            packet->get_data().data() + stride * packet_stride,
                            packet_stride * sizeof(T));
            }

            offset += packet_stride;
        }

        return Render_Data{.data = buffer, .size_bytes = size_bytes};
    }

    static void get_size(std::initializer_list<const Data_Packet<T>*>& packets, size_t& size,
                         size_t& total_stride) {
        size = 0;
        total_stride = 0;
        for (const auto& packet : packets) {
            size += packet->get_data().size();
            total_stride += packet->get_stride();
        }
    }

    /**
     * @brief checks that all data packets have the same number of strides
     * @return true if valid, false if invalid
     */
    static bool check_strides(std::initializer_list<const Data_Packet<T>*>& packets) {
        if (packets.size() == 0) {
            return false;
        }

        size_t size = packets.begin()[0]->get_data().size();
        size_t stride = packets.begin()[0]->get_stride();

        if (stride == 0) {
            return false;
        }

        size_t expected_stride = size / stride;
        size_t actual_stride = 0;

        for (const auto& packet : packets) {
            size = packet->get_data().size();
            stride = packet->get_stride();

            if (stride == 0 || (size % stride) != 0) {
                return false;
            }

            actual_stride = size / stride;
            if (actual_stride != expected_stride) {
                return false;
            }
        }

        return true;
    }
};

} // namespace oak
