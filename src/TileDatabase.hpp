#pragma once

#include <SFML/Graphics.hpp>

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "AssetManager.hpp"
#include "nlohmann/json.hpp"

using json = nlohmann::json;

class TileDatabase
{
    private:
        std::unordered_map<int, std::string> texturePaths;

    public:
        bool load(const std::string& path)
        {
            namespace fs = std::filesystem;

            texturePaths.clear();
            std::ifstream file(path);
            if(!file)
            {
                std::cerr << "Could not open tile list: " << path << "\n";
                return false;
            }

            json data;
            try
            {
                file >> data;
                if(!data.is_object() || !data.contains("tiles") ||
                   !data["tiles"].is_array())
                {
                    throw std::runtime_error("expected a tiles array");
                }
            }
            catch(const std::exception& error)
            {
                std::cerr << "Invalid tile list " << path << ": "
                          << error.what() << "\n";
                return false;
            }

            fs::path assetRoot = fs::path(path).parent_path();
            if(assetRoot.empty())
                assetRoot = ".";

            const std::vector<fs::path> tileDirectories = {
                assetRoot / "assets/textures/tiles",
                assetRoot / "assets/textures/environment"
            };

            int highestID = 0;
            std::unordered_set<std::string> knownFilenames;
            for(const auto& tile : data["tiles"])
            {
                try
                {
                    highestID = std::max(highestID, tile.at("id").get<int>());
                    knownFilenames.insert(tile.at("texture").get<std::string>());
                }
                catch(const std::exception& error)
                {
                    std::cerr << "Invalid tile entry in " << path << ": "
                              << error.what() << "\n";
                    return false;
                }
            }

            if(highestID == std::numeric_limits<int>::max())
            {
                std::cerr << "No tile IDs remain for newly discovered images\n";
                return false;
            }

            bool addedTiles = false;
            int nextID = highestID + 1;
            const std::vector<std::string> supportedExtensions = {
                ".png", ".jpg", ".jpeg", ".bmp", ".tga"
            };

            for(const auto& directory : tileDirectories)
            {
                if(!fs::is_directory(directory))
                    continue;

                std::vector<fs::path> images;
                for(const auto& entry : fs::directory_iterator(directory))
                {
                    if(!entry.is_regular_file())
                        continue;

                    std::string extension = entry.path().extension().string();
                    std::transform(extension.begin(), extension.end(), extension.begin(),
                        [](unsigned char character) { return static_cast<char>(std::tolower(character)); });
                    if(std::find(supportedExtensions.begin(), supportedExtensions.end(), extension) !=
                       supportedExtensions.end())
                    {
                        images.push_back(entry.path());
                    }
                }
                std::sort(images.begin(), images.end());

                for(const auto& image : images)
                {
                    const std::string filename = image.filename().string();
                    if(!knownFilenames.insert(filename).second)
                        continue;

                    data["tiles"].push_back({
                        {"id", nextID},
                        {"texture", filename}
                    });
                    std::cout << "Added tile " << nextID << ": " << filename << "\n";
                    ++nextID;
                    addedTiles = true;
                }
            }

            if(addedTiles)
            {
                std::ofstream output(path);
                if(!output)
                {
                    std::cerr << "Could not update tile list: " << path << "\n";
                    return false;
                }
                output << data.dump(4) << std::endl;
                if(!output)
                {
                    std::cerr << "Could not finish writing tile list: " << path << "\n";
                    return false;
                }
            }

            for(const auto& tile : data["tiles"])
            {
                const int id = tile.at("id").get<int>();
                const std::string filename = tile.at("texture").get<std::string>();
                const std::string tilePath =
                    (tileDirectories[0] / filename).string();
                const std::string environmentPath =
                    (tileDirectories[1] / filename).string();

                std::string resolvedPath;
                if(fs::exists(tilePath))
                    resolvedPath = tilePath;
                else if(fs::exists(environmentPath))
                    resolvedPath = environmentPath;
                else
                {
                    std::cerr << "Tile image not found: " << filename << "\n";
                    continue;
                }

                sf::Texture& texture = Assets::getTexture(resolvedPath);
                if(texture.getSize().x == 0 || texture.getSize().y == 0)
                {
                    std::cerr << "Could not load tile image: " << resolvedPath << "\n";
                    continue;
                }
                texturePaths[id] = resolvedPath;
            }

            return true;
        }

        sf::Texture& getTexture(int id)
        {
            return Assets::getTexture(texturePaths.at(id));
        }
};
