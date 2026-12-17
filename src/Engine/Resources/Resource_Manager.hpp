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
 *
 * @warning always look for a resource first before inserting inserting deletes the allocated
 * resource
 *
 * @todo check if rather having the insert return the raw pointer if it already exists as the error
 */

template <class Resource_Type>
class Resource_Manager {
    using Resource = std::shared_ptr<Resource_Type>;

  public:
    Resource_Manager() {};
    /**
     * @brief fetches a resource does not create and entry if it does not exist
     */
    std::optional<Resource> fetch(const std::string key) {

        auto it = resource_list.find(key);
        if (it == resource_list.end()) {
            return std::nullopt;
        } else {
            return it->second;
        }
    }

    /**
     * @brief Fetches a resource if it exists; otherwise inserts the provided resource.
     *
     * @returns The existing resource (expected) or the newly inserted resource (unexpected).
     */
    std::expected<Resource, std::string> insert(const std::string& key, Resource_Type* resource) {
        auto it = resource_list.find(key);
        if (it == resource_list.end()) {
            auto [it, inserted] = resource_list.try_emplace(key, Resource(resource));
            return it->second;
        } else {
            delete resource;
            return std::unexpected("Resource already existed and was thus deleted ");
        }
    }

  protected:
  private:
    std::unordered_map<std::string, Resource> resource_list;
};
} // namespace oak
