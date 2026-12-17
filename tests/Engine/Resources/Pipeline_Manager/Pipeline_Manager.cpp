#include "Engine/Resources/Pipeline_Manager/Pipeline_Manager.hpp"
#include "Renderer/Renderer.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Testing a simple Pipeline Manager") {
    oak::Pipeline_Manager pipelines;

    SECTION("Empty pipeline fetches nothing") {
        auto pipe = pipelines.fetch("TC1");

        CHECK(pipe.has_value() == false);
    }
    SECTION("Filled pipeline fetches item stored") {

        auto val = pipelines.insert("TC2", new oak::Pipeline_Id{.index = 5});

        auto pipe = pipelines.fetch("TC2");

        CHECK(pipe.has_value() == true);
    }
}
