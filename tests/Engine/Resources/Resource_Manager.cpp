
#include "Engine/Resources/Resource_Manager.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Resource Manager handles insertion and deletion correctly") {
    oak::Resource_Manager<float> float_manager;

    SECTION("fetch for un-inserted resource returns nothing") {
        auto no_num = float_manager.fetch("TC1");
        CHECK(no_num.has_value() == false);
    }
    SECTION("insert for un-inserted resource works") {
        auto no_num = float_manager.insert("TC2", new float(5));
        CHECK(no_num.has_value() == true);
    }
    SECTION("re-insert for un-inserted resource fails but doesnt leak") {
        auto num = float_manager.insert("TC3", new float(10));
        auto no_num = float_manager.insert("TC3", new float(5));
        CHECK(no_num.has_value() == false);

        CHECK(*float_manager.fetch("TC3").value() == 10);
    }
}
