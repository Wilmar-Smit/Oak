#pragma once

#include <expected>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
namespace oak {

/**
 * @brief a templatized resource manager uses string keys to store the template data in a shared
 * pointer
 */

template <class Resource_Type>
class Resource_Manager {
    using Resource = std::shared_ptr<Resource_Type>;

  public:
    Resource_Manager();
    /**
     * @brief fetches a resource does not create and entry if it does not exist
     */
    std::optional<Resource> fetch(std::string key) {

        auto it = resource_list.find(key);
        if (it == resource_list.end()) {
            return std::nullopt;
        } else {
            return it->second;
        }
    }

    /**
     * @brief fetches a resource if it exisits, creates empty slot if it does not exist
     *
     * @returns Existing resource or a nullpointer resource that will be stored within the resource
     * manager
     */
    std::expected<Resource, Resource> fetch_or_insert(std::string key) {
        auto it = resource_list.find(key);

        if (it == resource_list.end()) {
            resource_list.insert(key, nullptr);
            return std::unexpected(resource_list[key]);
        } else {
            return it->second;
        }
    }

  protected:
  private:
    std::unordered_map<std::string, Resource> resource_list;
};
} // namespace oak
