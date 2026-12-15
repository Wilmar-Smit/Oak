#include "Engine/data_packet/Data_Packet.hpp"
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <utility>

TEST_CASE("Data_Packet combines float packets into contiguous memory", "[core][data_packet]") {
    std::vector<float> xyz = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};

    std::vector<float> rgb = {0.1f, 0.2f, 0.3f, 0.7f, 0.8f, 0.9f};

    oak::Data_Packet<float> pos_packet(xyz, 3);
    oak::Data_Packet<float> col_packet(rgb, 3);

    SECTION("interleaves xyz and rgb correctly") {
        auto combination = oak::Data_Packet<float>::combine({&pos_packet, &col_packet});
        REQUIRE(combination.has_value());
        auto result = std::move(*combination);

        int* test = new int(5);

        REQUIRE(result.size_bytes == 12 * sizeof(float));
        REQUIRE(result.data != nullptr);

        auto* actual = reinterpret_cast<float*>(result.data.get());
        std::vector<float> expected = {1.0f, 2.0f, 3.0f, 0.1f, 0.2f, 0.3f,
                                       4.0f, 5.0f, 6.0f, 0.7f, 0.8f, 0.9f};

        for (size_t i = 0; i < expected.size(); ++i) {
            CHECK_THAT(actual[i], Catch::Matchers::WithinRel(expected[i]));
        }
    }

    SECTION("handles different strides per packet") {
        std::vector<float> uv = {0.0f, 1.0f, 1.0f, 0.0f};
        oak::Data_Packet<float> uv_packet(uv, 2);

        auto combination = oak::Data_Packet<float>::combine({&pos_packet, &uv_packet});
        REQUIRE(combination.has_value());
        auto result = std::move(*combination);

        REQUIRE(result.size_bytes == 10 * sizeof(float));
        REQUIRE(result.data != nullptr);

        auto* actual = reinterpret_cast<float*>(result.data.get());
        std::vector<float> expected = {1.0f, 2.0f, 3.0f, 0.0f, 1.0f, 4.0f, 5.0f, 6.0f, 1.0f, 0.0f};

        for (size_t i = 0; i < expected.size(); ++i) {
            CHECK_THAT(actual[i], Catch::Matchers::WithinRel(expected[i]));
        }
    }

    SECTION("Checks different sized strides caught correctly exact stride division") {
        std::vector<float> uv = {0.0f, 1.0f};
        oak::Data_Packet<float> uv_packet(uv, 2);

        auto combination = oak::Data_Packet<float>::combine({&pos_packet, &uv_packet});

        REQUIRE(!combination.has_value());
    }

    SECTION("Checks different sized strides caught correctly not perfect division") {
        std::vector<float> uv = {0.0f, 1.0f, 1.0f};
        oak::Data_Packet<float> uv_packet(uv, 2);

        auto combination = oak::Data_Packet<float>::combine({&pos_packet, &uv_packet});

        REQUIRE(!combination.has_value());
    }
}
