/**
 * @file ResourceManager.h
 * @brief Declaration and definition of the ResourceManager class
 */

#pragma once

#include <map>
#include <memory>
#include <stdexcept>
#include <string>

namespace bb
{
   /**
    * @class ResourceManager
    * @brief Template class for managing resources.
    *
    * The ResourceManager template allows loading and retrieving resources identified by unique identifiers.
    */
   template <typename Identifier, typename Resource>
   class ResourceManager
   {
   public:
      void load(Identifier id, const char* filename);

      const Resource& get(Identifier id) const;

   private:
      void insertResource(Identifier id, std::unique_ptr<Resource>&& resource);

      std::map<Identifier, std::unique_ptr<Resource>> m_resource_map;
   };

   /**
    * @brief Loads a resource from a file into memory.
    *
    * Loads a resource with the specified identifier from a file into memory.
    *
    * @param id The resource identifier.
    * @param filename Path to the resource file.
    * @throws std::runtime_error if the resource could not be loaded.
    */
   template <typename Identifier, typename Resource>
   void ResourceManager<Identifier, Resource>::load(Identifier id, const char* filename)
   {
      std::unique_ptr<Resource> resource(new Resource());
      if (!resource->loadFromFile(filename))
      {
         throw std::runtime_error("ResourceManager::load -\
            Failed to load " + std::string(filename));
      }
      insertResource(id, std::move(resource));
   }

   /**
    * @brief Retrieves a resource with the specified identifier.
    *
    * Retrieves a resource with the given identifier from memory.
    *
    * @param id The resource identifier.
    * @return Reference to the resource with the given identifier.
    * @throws std::runtime_error if the resource with the given identifier does not exist.
    */
   template <typename Identifier, typename Resource>
   const Resource& ResourceManager<Identifier, Resource>::get(Identifier id) const
   {
      auto found = m_resource_map.find(id);
      if (found == m_resource_map.end())
      {
         throw std::runtime_error("ResourceManager::load -\
            Failed to get resource with id " + std::to_string((int)id));
      }
      return *found->second;
   }

   /**
    * @brief Inserts a resource into the resource map.
    *
    * Inserts a resource into the resource map, assigning it the specified identifier.
    *
    * @param id The resource identifier.
    * @param resource Unique pointer to the loaded resource.
    * @throws std::runtime_error if the resource could not be inserted into the map.
    */
   template <typename Identifier, typename Resource>
   void ResourceManager<Identifier, Resource>::insertResource(Identifier id,
      std::unique_ptr<Resource>&& resource)
   {
      auto inserted = m_resource_map.insert(std::make_pair(id, std::move(resource)));
      if (!inserted.second)
      {
         throw std::runtime_error("ResourceManager::insertResource -\
            Failed to insert resource with id " + std::to_string((int)id));
      }
   }
}
