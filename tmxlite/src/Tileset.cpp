/*********************************************************************
Matt Marchant 2016 - 2023
http://trederia.blogspot.com

tmxlite - Zlib license.

This software is provided 'as-is', without any express or
implied warranty. In no event will the authors be held
liable for any damages arising from the use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute
it freely, subject to the following restrictions:

1. The origin of this software must not be misrepresented;
you must not claim that you wrote the original software.
If you use this software in a product, an acknowledgment
in the product documentation would be appreciated but
is not required.

2. Altered source versions must be plainly marked as such,
and must not be misrepresented as being the original software.

3. This notice may not be removed or altered from any
source distribution.
*********************************************************************/

#ifdef USE_EXTLIBS
#include <pugixml.hpp>
#else
#include "detail/pugixml.hpp"
#endif
#include <tmxlite/Tileset.hpp>
#include <tmxlite/FreeFuncs.hpp>
#include <tmxlite/detail/Log.hpp>

#include <cmath>
#include <ctype.h>

using namespace tmx;

//public
Tileset::Tileset(const std::string& workingDir)
    : m_workingDir          (workingDir),
    m_firstGID              (0),
    m_spacing               (0),
    m_margin                (0),
    m_tileCount             (0),
    m_columnCount           (0),
    m_objectAlignment       (ObjectAlignment::Unspecified),
    m_transparencyColour    (0, 0, 0, 0),
    m_hasTransparency       (false)
{

}

bool Tileset::loadWithoutMap(const std::string& path)
{
    std::string resolved_path = tmx::resolveFilePath(path, m_workingDir);
    std::string contents;
    if (!readFileIntoString(resolved_path, &contents))
    {
        Logger::log("Failed to read file " + resolved_path, Logger::Type::Error);
        return reset();
    }

    m_workingDir = getFilePath(resolved_path);
    return loadWithoutMapFromString(contents);
}

bool Tileset::loadWithoutMapFromString(const std::string& xmlStr)
{
    pugi::xml_document doc;
    auto result = doc.load_string(xmlStr.c_str());
    if (!result)
    {
        Logger::log("Failed to parse tileset XML", Logger::Type::Error);
        Logger::log("Reason: " + std::string(result.description()), Logger::Type::Error);
        return false;
    }

    auto tilesetNode = doc.child("tileset");
    if (!tilesetNode)
    {
        Logger::log("Failed opening tileset: no tileset node found", Logger::Type::Error);
        return reset();
    }

    return parse(tilesetNode, nullptr);
}

bool Tileset::parse(pugi::xml_node node, Map* map)
{
    std::string attribString = node.name();

    //when parsing as part of a map, we may be looking at an inline node that
    //refers to another file
    if (map)
    {
        if (attribString != "tileset")
        {
            Logger::log(attribString + ": not a tileset node! Node will be skipped.", Logger::Type::Warning);
            return false;
        }

        m_firstGID = node.attribute("firstgid").as_int();
        if (m_firstGID == 0)
        {
            Logger::log("Invalid first GID in tileset. Tileset node skipped.", Logger::Type::Warning);
            return false;
        }

        if (node.attribute("source"))
        {
            std::string path = node.attribute("source").as_string();
            return loadWithoutMap(path);
        }
    }

    m_name = node.attribute("name").as_string();
    LOG("found tile set " + m_name, Logger::Type::Info);
    m_class = node.attribute("class").as_string();

    m_tileSize.x = node.attribute("tilewidth").as_int();
    m_tileSize.y = node.attribute("tileheight").as_int();
    if (m_tileSize.x == 0 || m_tileSize.y == 0)
    {
        Logger::log("Invalid tile size found in tile set node. Node will be skipped.", Logger::Type::Error);
        return reset();
    }

    m_spacing = node.attribute("spacing").as_int();
    m_margin = node.attribute("margin").as_int();
    m_tileCount = node.attribute("tilecount").as_int();
    m_columnCount = node.attribute("columns").as_int();

    m_tileIndex.reserve(m_tileCount);
    m_tiles.reserve(m_tileCount);

    std::string objectAlignment = node.attribute("objectalignment").as_string();
    if (!objectAlignment.empty())
    {
        if (objectAlignment == "unspecified")
        {
            m_objectAlignment = ObjectAlignment::Unspecified;
        }
        else if (objectAlignment == "topleft")
        {
            m_objectAlignment = ObjectAlignment::TopLeft;
        }
        else if (objectAlignment == "top")
        {
            m_objectAlignment = ObjectAlignment::Top;
        }
        else if (objectAlignment == "topright")
        {
            m_objectAlignment = ObjectAlignment::TopRight;
        }
        else if (objectAlignment == "left")
        {
            m_objectAlignment = ObjectAlignment::Left;
        }
        else if (objectAlignment == "center")
        {
            m_objectAlignment = ObjectAlignment::Center;
        }
        else if (objectAlignment == "right")
        {
            m_objectAlignment = ObjectAlignment::Right;
        }
        else if (objectAlignment == "bottomleft")
        {
            m_objectAlignment = ObjectAlignment::BottomLeft;
        }
        else if (objectAlignment == "bottom")
        {
            m_objectAlignment = ObjectAlignment::Bottom;
        }
        else if (objectAlignment == "bottomright")
        {
            m_objectAlignment = ObjectAlignment::BottomRight;
        }
    }

    const auto& children = node.children();
    for (const auto& childNode : children)
    {
        std::string name = childNode.name();
        if (name == "image")
        {
            //TODO this currently doesn't cover embedded images
            //mostly because I can't figure out how to export them
            //from the Tiled editor... but also resource handling
            //should be handled by the renderer, not the parser.
            attribString = childNode.attribute("source").as_string();
            if (attribString.empty())
            {
                Logger::log("Tileset image node has missing source property, tile set not loaded", Logger::Type::Error);
                return reset();
            }
            m_imagePath = resolveFilePath(attribString, m_workingDir);
            if (childNode.attribute("trans"))
            {
                attribString = childNode.attribute("trans").as_string();
                m_transparencyColour = colourFromString(attribString);
                m_hasTransparency = true;
            }
            if (childNode.attribute("width") && childNode.attribute("height"))
            {
                m_imageSize.x = childNode.attribute("width").as_int();
                m_imageSize.y = childNode.attribute("height").as_int();
            }

            //Tiled before 0.15 doesn't write the columns attribute,
            //so work it out from the image width the same way Tiled does
            if (!node.attribute("columns") && m_imageSize.x + m_spacing > m_margin)
            {
                m_columnCount = (m_imageSize.x - m_margin + m_spacing) / (m_tileSize.x + m_spacing);
            }
        }
        else if (name == "tileoffset")
        {
            parseOffsetNode(childNode);
        }
        else if (name == "properties")
        {
            parsePropertyNode(childNode);
        }
        else if (name == "terraintypes")
        {
            parseTerrainNode(childNode);
        }
        else if (name == "tile")
        {
            parseTileNode(childNode, map);
        }
    }

    //if the tsx file does not declare every tile, we create the missing ones
    if (m_tiles.size() != getTileCount())
    {
        for (std::uint32_t ID = 0; ID < getTileCount(); ID++)
        {
            createMissingTile(ID);
        }
    }

    return true;
}

std::uint32_t Tileset::getLastGID() const
{
    assert(!m_tileIndex.empty());
    return m_firstGID + static_cast<std::uint32_t>(m_tileIndex.size()) - 1;
}

const Tileset::Tile* Tileset::getTile(std::uint32_t id) const
{
    if (!hasTile(id))
    {
        return nullptr;
    }

    //corrects the ID. Indices and IDs are different.
    id -= m_firstGID;
    id = m_tileIndex[id];
    return id ? &m_tiles[id - 1] : nullptr;
}

//private
bool Tileset::reset()
{
    m_firstGID = 0;
    m_source = "";
    m_name = "";
    m_class = "";
    m_tileSize = { 0,0 };
    m_spacing = 0;
    m_margin = 0;
    m_tileCount = 0;
    m_columnCount = 0;
    m_objectAlignment = ObjectAlignment::Unspecified;
    m_tileOffset = { 0,0 };
    m_properties.clear();
    m_imagePath = "";
    m_transparencyColour = { 0, 0, 0, 0 };
    m_hasTransparency = false;
    m_terrainTypes.clear();
    m_tileIndex.clear();
    m_tiles.clear();
    return false;
}

void Tileset::parseOffsetNode(const pugi::xml_node& node)
{
    m_tileOffset.x = node.attribute("x").as_int();
    m_tileOffset.y = node.attribute("y").as_int();
}

void Tileset::parsePropertyNode(const pugi::xml_node& node)
{
    const auto& children = node.children();
    for (const auto& child : children)
    {
        m_properties.emplace_back();
        m_properties.back().parse(child);
    }
}

void Tileset::parseTerrainNode(const pugi::xml_node& node)
{
    const auto& children = node.children();
    for (const auto& child : children)
    {
        std::string name = child.name();
        if (name == "terrain")
        {
            m_terrainTypes.emplace_back();
            auto& terrain = m_terrainTypes.back();
            terrain.name = child.attribute("name").as_string();
            terrain.tileID = child.attribute("tile").as_int();
            auto properties = child.child("properties");
            if (properties)
            {
                for (const auto& p : properties)
                {
                    name = p.name();
                    if (name == "property")
                    {
                        terrain.properties.emplace_back();
                        terrain.properties.back().parse(p);
                    }
                }
            }
        }
    }
}

Tileset::Tile& Tileset::newTile(std::uint32_t ID)
{
    Tile& tile = (m_tiles.emplace_back(), m_tiles.back());
    if (m_tileIndex.size() <= ID)
    {
        m_tileIndex.resize(ID + 1, 0);
    }

    m_tileIndex[ID] = static_cast<std::uint32_t>(m_tiles.size());
    tile.ID = ID;
    return tile;
}

void Tileset::parseTileNode(const pugi::xml_node& node, Map* map)
{
    Tile& tile = newTile(node.attribute("id").as_int());
    if (node.attribute("terrain"))
    {
        //Tiled writes the terrain of the four corners separated by
        //commas and leaves a corner without terrain empty, eg ",,0,"
        std::string data = node.attribute("terrain").as_string();
        std::size_t start = 0u;
        for (auto& corner : tile.terrainIndices)
        {
            corner = -1;
            if (start > data.size())
            {
                continue;
            }

            auto end = data.find(',', start);
            if (end == std::string::npos)
            {
                end = data.size();
            }

            if (end > start)
            {
                corner = std::atoi(data.c_str() + start);
            }
            start = end + 1;
        }
    }

    //Tiled writes the probability as a relative weight and leaves
    //it out when it is 1, so store it as a percentage of that
    const auto probability = node.attribute("probability").as_float(1.f);
    tile.probability = probability > 0.f ? static_cast<std::uint32_t>(std::lround(probability * 100.f)) : 0;

    tile.className = node.attribute("type").as_string();
    if (tile.className.empty())
    {
        tile.className = node.attribute("class").as_string();
    }

    //by default we set the tile's values as in an Image tileset
    tile.imagePath = m_imagePath;
    tile.imageSize = m_tileSize;

    if (m_columnCount != 0)
    {
        std::uint32_t rowIndex = tile.ID % m_columnCount;
        std::uint32_t columnIndex = tile.ID / m_columnCount;
        tile.imagePosition.x = m_margin + rowIndex * (m_tileSize.x + m_spacing);
        tile.imagePosition.y = m_margin + columnIndex * (m_tileSize.y + m_spacing);
    }

    const auto& children = node.children();
    for (const auto& child : children)
    {
        std::string name = child.name();
        if (name == "properties")
        {
            for (const auto& prop : child.children())
            {
                tile.properties.emplace_back();
                tile.properties.back().parse(prop);
            }
        }
        else if (name == "objectgroup")
        {
            tile.objectGroup.parse(child, map);
        }
        else if (name == "image")
        {
            std::string attribString = child.attribute("source").as_string();
            if (attribString.empty())
            {
                Logger::log("Tile image path missing", Logger::Type::Warning);
                continue;
            }
            tile.imagePath = resolveFilePath(attribString, m_workingDir);

            tile.imagePosition = tmx::Vector2u(0, 0);

            if (child.attribute("trans"))
            {
                attribString = child.attribute("trans").as_string();
                m_transparencyColour = colourFromString(attribString);
                m_hasTransparency = true;
            }
            if (child.attribute("width"))
            {
                tile.imageSize.x = child.attribute("width").as_uint();
            }
            if (child.attribute("height"))
            {
                tile.imageSize.y = child.attribute("height").as_uint();
            }

            //since Tiled 1.9 a tile in an image collection can use part
            //of its image, written as x, y, width and height on the tile
            const auto width = node.attribute("width").as_uint();
            const auto height = node.attribute("height").as_uint();
            if (width != 0 && height != 0)
            {
                tile.imagePosition = tmx::Vector2u(node.attribute("x").as_uint(), node.attribute("y").as_uint());
                tile.imageSize = tmx::Vector2u(width, height);
            }
        }
        else if (name == "animation")
        {
            for (const auto& frameNode : child.children())
            {
                Tile::Animation::Frame frame;
                frame.duration = frameNode.attribute("duration").as_int();
                frame.tileID = frameNode.attribute("tileid").as_int() + m_firstGID;
                tile.animation.frames.push_back(frame);
            }
        }
    }
}

void Tileset::createMissingTile(std::uint32_t ID)
{
    //first, we check if the tile does not yet exist
    if (m_tileIndex.size() > ID && m_tileIndex[ID])
    {
        return;
    }

    Tile& tile = newTile(ID);
    tile.imagePath = m_imagePath;
    tile.imageSize = m_tileSize;

    if (m_columnCount != 0)
    {
        std::uint32_t rowIndex = ID % m_columnCount;
        std::uint32_t columnIndex = ID / m_columnCount;
        tile.imagePosition.x = m_margin + rowIndex * (m_tileSize.x + m_spacing);
        tile.imagePosition.y = m_margin + columnIndex * (m_tileSize.y + m_spacing);
    }
}
