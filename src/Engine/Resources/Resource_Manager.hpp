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
     * @warning does not delete the resource provided as a pointer
     */
    std::expected<Resource, std::string> insert(const std::string& key, Resource_Type* resource) {
        if (!resource) {
            return std::unexpected("Cannot insert a null resource pointer");
        }

        if (resource_list.find(key) != resource_list.end()) {
            return std::unexpected("Resource already existed; caller still owns raw pointer");
        }

        auto [it, inserted] = resource_list.emplace(key, Resource(resource));
        return it->second;
    }

    /**
     * @brief Inserts and moves the existing resource.
     *
     * @warning overwrites existing resource not safe to change mid execution others will have
     * outdated resources
     */
    Resource insert_overwrite(const std::string& key, Resource resource) {
        auto [new_it, inserted] = resource_list.insert_or_assign(key, std::move(resource));
        return new_it->second;
    }

    // Non-const iterators (allows modifying values if needed)
    auto begin() { return resource_list.begin(); }
    auto end() { return resource_list.end(); }

    // Const iterators (for read-only access / const Resource_Manager)
    auto begin() const { return resource_list.begin(); }
    auto end() const { return resource_list.end(); }
    auto cbegin() const { return resource_list.cbegin(); }
    auto cend() const { return resource_list.cend(); }

  protected:
  private:
    std::unordered_map<std::string, Resource> resource_list;
};
} // namespace oak
