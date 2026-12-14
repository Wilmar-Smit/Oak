#pragma once

#include <cstddef>
#include <initializer_list>
#include <vector>
namespace oak {

template <class T>
struct Render_data {

    T* data;
    size_t size_bytes;
};

template <class T>
class Data_Packet {

  private:
    std::vector<T> data;
    size_t stride = 0;

  public:
    size_t get_stride() const { return stride; }
    const std::vector<T>& get_data() const { return data; }

    Data_Packet(std::vector<T>& data, size_t stride) : data(data), stride(stride) {}

    static Render_data<T> combine(std::initializer_list<Data_Packet<T>> packets) {

        size_t total_size = 0;
        size_t total_stride = 0;

        get_size(packets, total_size, total_stride);

        std::vector<T> data(total_size);

        size_t offset = 0;

        for (const auto& packet : packets) {
            size_t packet_stride = packet.get_stride();
            size_t num_strides = packet.get_data().size() / packet_stride;

            for (size_t stride = 0; stride < num_strides; ++stride) {
                for (size_t index = 0; index < packet_stride; ++index) {
                    data[stride * total_stride + offset + index] =
                        packet.get_data()[stride * packet_stride + index];
                }
            }

            offset += packet_stride;
        }
        return {data.data(), total_size * sizeof(T)};
    };

    static void get_size(std::initializer_list<Data_Packet<T>>& packets, size_t& size,
                         size_t& total_stride) {

        size = 0;
        total_stride = 0;
        for (auto& packet : packets) {
            size += packet.get_data().size();
            total_stride += packet.get_stride();
        }
    }
};
} // namespace oak
