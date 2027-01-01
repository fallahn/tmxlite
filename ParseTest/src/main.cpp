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

#include <tmxlite/FreeFuncs.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/ObjectGroup.hpp>
#include <tmxlite/LayerGroup.hpp>
#include <tmxlite/TileLayer.hpp>
#include <tmxlite/Tileset.hpp>

#include <iostream>
#include <array>
#include <string>

namespace
{

const std::array<std::string, 4u> LayerStrings =
{
    std::string("Tile"),
    std::string("Object"),
    std::string("Image"),
    std::string("Group"),
};

void testLoadMap()
{
    tmx::Map map;

    if (map.load("maps/platform.tmx"))
    {
        std::cout << "Loaded Map version: " << map.getVersion().upper << ", " << map.getVersion().lower << std::endl;
        if (map.isInfinite())
        {
            std::cout << "Map is infinite.\n";
        }
        else
        {
            std::cout << "Map Dimensions: " << map.getBounds() << std::endl;
        }

        const auto& mapProperties = map.getProperties();
        std::cout << "Map class: " << map.getClass() << std::endl;

        std::cout << "Map tileset has " << map.getTilesets().size() << " tilesets" << std::endl;
        for (const auto& tileset : map.getTilesets()) 
        {
            std::cout << "Tileset: " << tileset.getName() << std::endl;
            std::cout << "Tileset class: " << tileset.getClass() << std::endl;
            std::cout << "Tileset first GID: " << tileset.getFirstGID() << std::endl;
        }

        std::cout << "Map has " << mapProperties.size() << " properties" << std::endl;
        for (const auto& prop : mapProperties)
        {
            std::cout << "Found property: " << prop.getName() << std::endl;
            std::cout << "Type: " << int(prop.getType()) << std::endl;
        }

        std::cout << std::endl;

        const auto& layers = map.getLayers();
        std::cout << "Map has " << layers.size() << " layers" <<  std::endl;
        for (const auto& layer : layers)
        {
            std::cout << "Found Layer: " << layer->getName() << std::endl;
            std::cout << "Layer Type: " << LayerStrings[static_cast<std::int32_t>(layer->getType())] << std::endl;
            std::cout << "Layer Dimensions: " << layer->getSize() << std::endl;
            std::cout << "Layer Tint: " << layer->getTintColour() << std::endl;

            if (layer->getType() == tmx::Layer::Type::Group)
            {
                std::cout << "Checking sublayers" << std::endl;
                const auto& sublayers = layer->getLayerAs<tmx::LayerGroup>().getLayers();
                std::cout << "LayerGroup has " << sublayers.size() << " layers" << std::endl;
                for (const auto& sublayer : sublayers)
                {
                    std::cout << "Found Layer: " << sublayer->getName() << std::endl;
                    std::cout << "Sub-layer Type: " << LayerStrings[static_cast<std::int32_t>(sublayer->getType())] << std::endl;
                    std::cout << "Sub-layer Class: " << sublayer->getClass() << std::endl;
                    std::cout << "Sub-layer Dimensions: " << sublayer->getSize() << std::endl;
                    std::cout << "Sub-layer Tint: " << sublayer->getTintColour() << std::endl;

                    if (sublayer->getType() == tmx::Layer::Type::Object)
                    {
                        std::cout << sublayer->getName() << " has " << sublayer->getLayerAs<tmx::ObjectGroup>().getObjects().size() << " objects" << std::endl;
                    }
                    else if (sublayer->getType() == tmx::Layer::Type::Tile)
                    {
                        std::cout << sublayer->getName() << " has " << sublayer->getLayerAs<tmx::TileLayer>().getTiles().size() << " tiles" << std::endl;
                    }
                }
            }

            if(layer->getType() == tmx::Layer::Type::Object)
            {
                const auto& objects = layer->getLayerAs<tmx::ObjectGroup>().getObjects();
                std::cout << "Found " << objects.size() << " objects in layer" << std::endl;
                for(const auto& object : objects)
                {
                    std::cout << "Object " << object.getUID() << ", " << object.getName() <<  std::endl;
                    const auto& properties = object.getProperties();
                    std::cout << "Object has " << properties.size() << " properties" << std::endl;
                    for(const auto& prop : properties)
                    {
                        std::cout << "Found property: " << prop.getName() << std::endl;
                        std::cout << "Type: " << int(prop.getType()) << std::endl;
                    }

                    if (!object.getTilesetName().empty())
                    {
                        std::cout << "Object uses template tile set " << object.getTilesetName() << "\n";
                    }
                }
            }

            if (layer->getType() == tmx::Layer::Type::Tile)
            {
                const auto& tiles = layer->getLayerAs<tmx::TileLayer>().getTiles();
                if (tiles.empty())
                {
                    const auto& chunks = layer->getLayerAs<tmx::TileLayer>().getChunks();
                    if (chunks.empty())
                    {
                        std::cout << "Layer has missing tile data\n";
                    }
                    else
                    {
                        std::cout << "Layer has " << chunks.size() << " tile chunks.\n";
                    }
                }
                else
                {
                    std::cout << "Layer has " << tiles.size() << " tiles.\n";
                }
            }

            const auto& properties = layer->getProperties();
            std::cout << properties.size() << " Layer Properties:" << std::endl;
            for (const auto& prop : properties)
            {
                std::cout << "Found property: " << prop.getName() << std::endl;
                std::cout << "Type: " << int(prop.getType()) << std::endl;
            }
        }
    }
    else
    {
        std::cout << "Failed loading map" << std::endl;
    }
}

void testLoadTilesetWithoutMap()
{
    tmx::Tileset ts;
    if (!ts.loadWithoutMap("images/tilemap/platform.tsx"))
    {
        std::cout << "Failed to load tileset" << std::endl;
        return;
    }

    std::cout << "Loaded tileset without map: " << ts.getName() << std::endl;
    std::cout << "Tileset class: " << ts.getClass() << std::endl;
    std::cout << "Tileset image: " << ts.getImagePath() << std::endl;
    std::cout << "Tileset first GID: " << ts.getFirstGID() << std::endl;
    if (ts.getColumnCount() > 0)
    {
        std::cout << "Tiles in tileset: " << ts.getTileCount() << std::endl;
    }
}

class TestFailure {};

template <typename T1, typename T2>
void checkEqImpl(const char* expr1, T1&& v1, const char* expr2, T2&& v2, const char* file, ssize_t line)
{
    if (v1 != v2)
    {
        std::cout << "FAIL: " << expr1 << " = " << expr2
            << "\n  Left:  " << v1 << "\n  Right: " << v2
            << "\nat " << file << ":" << line
            << std::endl;
        throw TestFailure();
    }
    else
    {
        std::cout << "OK: " << expr1 << " = " << expr2 << " = " << v1 << std::endl;
    }
}

#define CHECK_EQ(a, b) checkEqImpl(#a, (a), #b, (b), __FILE__, __LINE__)

struct RevertWindowsPathHandling
{
    bool oldValue = tmx::enableWindowsPathHandling;
    ~RevertWindowsPathHandling()
    {
        tmx::enableWindowsPathHandling = oldValue;
    }
};

void testResolvingPaths()
{
    RevertWindowsPathHandling revertWindowsPathHandling;
    tmx::enableWindowsPathHandling = true;

    CHECK_EQ(tmx::resolveFilePath("a/b/c", "A/B/C"), "A/B/C/a/b/c");
    CHECK_EQ(tmx::resolveFilePath("a/b/c/", "A/B/C"), "A/B/C/a/b/c");
    CHECK_EQ(tmx::resolveFilePath("a/b/c", "A/B/C/"), "A/B/C/a/b/c");

    CHECK_EQ(tmx::resolveFilePath("a/b/c", ""), "a/b/c");
    CHECK_EQ(tmx::resolveFilePath("", "A/B/C"), "A/B/C");

    CHECK_EQ(tmx::resolveFilePath("a///b//c", "A//B///C"), "A/B/C/a/b/c");

    CHECK_EQ(tmx::resolveFilePath("/a/b/c", "A/B/C"), "/a/b/c");
    CHECK_EQ(tmx::resolveFilePath("a/b/c", "/A/B/C"), "/A/B/C/a/b/c");

    CHECK_EQ(tmx::resolveFilePath("./a/b/c", "A/B/C"), "A/B/C/a/b/c");
    CHECK_EQ(tmx::resolveFilePath("../a/b/c", "A/B/C"), "A/B/a/b/c");
    CHECK_EQ(tmx::resolveFilePath("../../a/b/c", "A/B/C"), "A/a/b/c");
    CHECK_EQ(tmx::resolveFilePath("../../../a/b/c", "A/B/C"), "a/b/c");
    CHECK_EQ(tmx::resolveFilePath("../../../../a/b/c", "A/B/C"), "../a/b/c");
    CHECK_EQ(tmx::resolveFilePath("../../../../../a/b/c", "A/B/C"), "../../a/b/c");

    CHECK_EQ(tmx::resolveFilePath("a/b/c", "./A/B/C"), "A/B/C/a/b/c");
    CHECK_EQ(tmx::resolveFilePath("a/b/c", "../A/B/C"), "../A/B/C/a/b/c");
    CHECK_EQ(tmx::resolveFilePath("a/b/c", "../../A/B/C"), "../../A/B/C/a/b/c");

    CHECK_EQ(tmx::resolveFilePath("a/../b/c", "A/B/C"), "A/B/C/b/c");
    CHECK_EQ(tmx::resolveFilePath("a/b/c", "A/../B/C"), "B/C/a/b/c");
    CHECK_EQ(tmx::resolveFilePath("a/../b/../c", "A/B/C"), "A/B/C/c");
    CHECK_EQ(tmx::resolveFilePath("a/b/c", "A/../B/../C"), "C/a/b/c");
    CHECK_EQ(tmx::resolveFilePath("a/../b/../c", "A/../B/../C"), "C/c");

    CHECK_EQ(tmx::resolveFilePath("a/b/c/../..", "A/B/C"), "A/B/C/a");
    CHECK_EQ(tmx::resolveFilePath("a/b/c/../../..", "A/B/C"), "A/B/C");
    CHECK_EQ(tmx::resolveFilePath("a/b/c/../../../..", "A/B/C"), "A/B");

    CHECK_EQ(tmx::resolveFilePath("/a/../b/c", "A/B/C"), "/b/c");
    CHECK_EQ(tmx::resolveFilePath("/a/../../b/c", "A/B/C"), "/../b/c");  // "/b/c" would also be valid but not worth handling this weird case IMO

    CHECK_EQ(tmx::resolveFilePath("C:/a/../b/c", "A/B/C"), "C:/b/c");
    CHECK_EQ(tmx::resolveFilePath("a/../b/c", "C:/A/B/C"), "C:/A/B/C/b/c");
    CHECK_EQ(tmx::resolveFilePath("C:/a/../b/c", "C:/A/B/C"), "C:/b/c");

    CHECK_EQ(tmx::resolveFilePath("a\\..\\b\\c", "C:\\A\\B\\..\\C"), "C:/A/C/b/c");
}

void testGettingFilePath()
{
    RevertWindowsPathHandling revertWindowsPathHandling;
    tmx::enableWindowsPathHandling = true;

    CHECK_EQ(tmx::getFilePath("a/b/c.tmx"), "a/b/");
    CHECK_EQ(tmx::getFilePath("a\\b\\c.tmx"), "a\\b\\");
    CHECK_EQ(tmx::getFilePath("c.tmx"), "");

    //the last separator counts, whichever kind it is
    CHECK_EQ(tmx::getFilePath("C:\\a\\b/c/d.tmx"), "C:\\a\\b/c/");
    CHECK_EQ(tmx::getFilePath("a/b\\c/d.tmx"), "a/b\\c/");
    CHECK_EQ(tmx::getFilePath("a/b\\c.tmx"), "a/b\\");

    //a backslash is part of the file name on other platforms
    tmx::enableWindowsPathHandling = false;
    CHECK_EQ(tmx::getFilePath("a/b\\c.tmx"), "a/");
    CHECK_EQ(tmx::getFilePath("a\\b.tmx"), "");
}

void testTextObjects()
{
    tmx::Map map;
    if (!map.load("maps/text.tmx"))
    {
        std::cout << "FAIL: could not load maps/text.tmx" << std::endl;
        throw TestFailure();
    }

    const auto& objects = map.getLayers()[0]->getLayerAs<tmx::ObjectGroup>().getObjects();
    CHECK_EQ(objects.size(), 5u);

    //Tiled omits the color attribute when the text is black
    CHECK_EQ(objects[0].getText().colour, tmx::Colour(0, 0, 0, 255));
    CHECK_EQ(objects[1].getText().colour, tmx::Colour(255, 0, 0, 255));
    CHECK_EQ(objects[2].getText().colour, tmx::Colour(0, 255, 0, 128));

    CHECK_EQ(objects[0].getText().hAlign == tmx::Text::HAlign::Left, true);
    CHECK_EQ(objects[3].getText().hAlign == tmx::Text::HAlign::Justify, true);

    //Tiled omits the fontfamily attribute when the font is sans-serif
    CHECK_EQ(objects[0].getText().fontFamily, std::string("sans-serif"));
    CHECK_EQ(objects[4].getText().fontFamily, std::string("DejaVu Serif"));
}

void testColourProperties()
{
    tmx::Map map;
    if (!map.load("maps/colour_properties.tmx"))
    {
        std::cout << "FAIL: could not load maps/colour_properties.tmx" << std::endl;
        throw TestFailure();
    }

    const auto& properties = map.getProperties();
    CHECK_EQ(properties.size(), 3u);
    CHECK_EQ(properties[0].getColourValue(), tmx::Colour(0x11, 0x22, 0x33, 0xff));
    CHECK_EQ(properties[1].getColourValue(), tmx::Colour(0xff, 0, 0, 0x80));

    //Tiled writes an empty value for a colour property with no colour picked
    CHECK_EQ(properties[2].getType() == tmx::Property::Type::Colour, true);
    CHECK_EQ(properties[2].getColourValue(), tmx::Colour(0, 0, 0, 0));
}

void testObjectPoints()
{
    tmx::Map map;
    if (!map.load("maps/points.tmx"))
    {
        std::cout << "FAIL: could not load maps/points.tmx" << std::endl;
        throw TestFailure();
    }

    const auto& objects = map.getLayers()[0]->getLayerAs<tmx::ObjectGroup>().getObjects();
    CHECK_EQ(objects.size(), 3u);

    //repeated spaces between points are skipped
    const auto& polygon = objects[0].getPoints();
    CHECK_EQ(objects[0].getShape() == tmx::Object::Shape::Polygon, true);
    CHECK_EQ(polygon.size(), 3u);
    CHECK_EQ(polygon[1].x, 32.f);
    CHECK_EQ(polygon[2].y, 32.f);

    //so are leading and trailing spaces
    const auto& polyline = objects[1].getPoints();
    CHECK_EQ(polyline.size(), 2u);
    CHECK_EQ(polyline[1].x, 16.f);
    CHECK_EQ(polyline[1].y, 16.f);

    //a point without a y coordinate is skipped
    const auto& unpaired = objects[2].getPoints();
    CHECK_EQ(unpaired.size(), 2u);
    CHECK_EQ(unpaired[1].x, 32.f);
    CHECK_EQ(unpaired[1].y, 32.f);
}

void testImageCollectionTiles()
{
    tmx::Map map;
    if (!map.load("maps/collection.tmx"))
    {
        std::cout << "FAIL: could not load maps/collection.tmx" << std::endl;
        throw TestFailure();
    }

    const auto& tileset = map.getTilesets()[0];

    //Tiled writes the part of the image that the tile uses on the tile
    const auto* tile = tileset.getTile(1);
    CHECK_EQ(tile != nullptr, true);
    CHECK_EQ(tile->imagePosition.x, 64u);
    CHECK_EQ(tile->imagePosition.y, 128u);
    CHECK_EQ(tile->imageSize.x, 128u);
    CHECK_EQ(tile->imageSize.y, 192u);

    //and leaves it out when the tile uses the whole image
    tile = tileset.getTile(2);
    CHECK_EQ(tile != nullptr, true);
    CHECK_EQ(tile->imagePosition.x, 0u);
    CHECK_EQ(tile->imagePosition.y, 0u);
    CHECK_EQ(tile->imageSize.x, 192u);
    CHECK_EQ(tile->imageSize.y, 128u);
}

void testTerrainCorners()
{
    tmx::Map map;
    if (!map.load("maps/terrain.tmx"))
    {
        std::cout << "FAIL: could not load maps/terrain.tmx" << std::endl;
        throw TestFailure();
    }

    const auto& tileset = map.getTilesets()[0];

    //Tiled writes the four corners separated by commas
    //and leaves a corner without terrain empty
    const std::array<std::array<std::int32_t, 4u>, 7u> expected =
    {{
        {{ 0, -1, -1, -1 }},
        {{ -1, 0, -1, -1 }},
        {{ -1, -1, 0, -1 }},
        {{ -1, -1, -1, 0 }},
        {{ 10, 10, 11, 11 }},
        {{ -1, 11, -1, 10 }},
        {{ 1, 1, 1, 1 }},
    }};

    for (auto i = 0u; i < expected.size(); ++i)
    {
        const auto* tile = tileset.getTile(i + 1);
        CHECK_EQ(tile != nullptr, true);
        for (auto j = 0u; j < 4u; ++j)
        {
            CHECK_EQ(tile->terrainIndices[j], expected[i][j]);
        }
    }
}

void testUnencodedChunks()
{
    tmx::Map map;
    if (!map.load("maps/infinite_xml.tmx"))
    {
        std::cout << "FAIL: could not load maps/infinite_xml.tmx" << std::endl;
        throw TestFailure();
    }

    //Tiled writes the chunks of an infinite map with <tile> elements
    //when the layer format is XML
    const auto& layer = map.getLayers()[0]->getLayerAs<tmx::TileLayer>();
    CHECK_EQ(layer.getTiles().size(), 0u);

    const auto& chunks = layer.getChunks();
    CHECK_EQ(chunks.size(), 2u);

    CHECK_EQ(chunks[0].position.x, -4);
    CHECK_EQ(chunks[0].position.y, 0);
    CHECK_EQ(chunks[0].size.x, 4);
    CHECK_EQ(chunks[0].size.y, 4);
    CHECK_EQ(chunks[0].tiles.size(), 16u);
    CHECK_EQ(chunks[0].tiles[0].ID, 1u);
    CHECK_EQ(chunks[0].tiles[1].ID, 0u);
    CHECK_EQ(chunks[0].tiles[15].ID, 2u);
    CHECK_EQ(int(chunks[0].tiles[15].flipFlags), int(tmx::TileLayer::FlipFlag::Horizontal));

    CHECK_EQ(chunks[1].position.x, 0);
    CHECK_EQ(chunks[1].position.y, 4);
    CHECK_EQ(chunks[1].tiles.size(), 16u);
    CHECK_EQ(chunks[1].tiles[2].ID, 4u);
    CHECK_EQ(int(chunks[1].tiles[2].flipFlags), int(tmx::TileLayer::FlipFlag::Vertical));
    CHECK_EQ(chunks[1].tiles[9].ID, 3u);
}

void testTilesetWithoutColumns()
{
    tmx::Map map;
    if (!map.load("maps/no_columns.tmx"))
    {
        std::cout << "FAIL: could not load maps/no_columns.tmx" << std::endl;
        throw TestFailure();
    }

    //Tiled before 0.15 writes tilecount but not columns,
    //so the columns come from the image width
    const auto& tilesets = map.getTilesets();
    CHECK_EQ(tilesets.size(), 2u);
    CHECK_EQ(tilesets[0].getColumnCount(), 24u);
    CHECK_EQ(tilesets[1].getColumnCount(), 21u);

    const auto* tile = tilesets[0].getTile(26);
    CHECK_EQ(tile != nullptr, true);
    CHECK_EQ(tile->imagePosition.x, 16u);
    CHECK_EQ(tile->imagePosition.y, 16u);

    //a tile with properties is parsed before the missing tiles are created
    tile = tilesets[1].getTile(695);
    CHECK_EQ(tile != nullptr, true);
    CHECK_EQ(tile->properties.size(), 1u);
    CHECK_EQ(tile->imagePosition.x, 19u);
    CHECK_EQ(tile->imagePosition.y, 19u);

    tile = tilesets[1].getTile(696);
    CHECK_EQ(tile != nullptr, true);
    CHECK_EQ(tile->imagePosition.x, 37u);
    CHECK_EQ(tile->imagePosition.y, 19u);
}

void testReloadingMap()
{
    tmx::Map map;
    CHECK_EQ(map.load("maps/infinite_xml.tmx"), true);
    CHECK_EQ(map.isInfinite(), true);

    //maps saved before Tiled 1.1 have no infinite attribute
    CHECK_EQ(map.load("maps/platform.tmx"), true);
    CHECK_EQ(map.isInfinite(), false);
    CHECK_EQ(map.getClass(), std::string("TestMapClass"));

    //a failed load leaves nothing from the previous map
    CHECK_EQ(map.load("maps/infinite_xml.tmx"), true);
    CHECK_EQ(map.load("maps/does_not_exist.tmx"), false);
    CHECK_EQ(map.isInfinite(), false);
    CHECK_EQ(map.getVersion().upper, 0);
    CHECK_EQ(map.getVersion().lower, 0);

    CHECK_EQ(map.load("maps/platform.tmx"), true);
    CHECK_EQ(map.load("maps/does_not_exist.tmx"), false);
    CHECK_EQ(map.getClass(), std::string());
}

}  // namespace

int main()
{
    testLoadMap();
    std::cout << std::endl << "------------------------------" << std::endl << std::endl;
    testLoadTilesetWithoutMap();
    std::cout << std::endl << "------------------------------" << std::endl << std::endl;
    testResolvingPaths();
    std::cout << std::endl << "------------------------------" << std::endl << std::endl;
    testGettingFilePath();
    std::cout << std::endl << "------------------------------" << std::endl << std::endl;
    testTextObjects();
    std::cout << std::endl << "------------------------------" << std::endl << std::endl;
    testColourProperties();
    std::cout << std::endl << "------------------------------" << std::endl << std::endl;
    testObjectPoints();
    std::cout << std::endl << "------------------------------" << std::endl << std::endl;
    testImageCollectionTiles();
    std::cout << std::endl << "------------------------------" << std::endl << std::endl;
    testTerrainCorners();
    std::cout << std::endl << "------------------------------" << std::endl << std::endl;
    testUnencodedChunks();
    std::cout << std::endl << "------------------------------" << std::endl << std::endl;
    testTilesetWithoutColumns();
    std::cout << std::endl << "------------------------------" << std::endl << std::endl;
    testReloadingMap();
    std::cout << std::endl << "------------------------------" << std::endl << std::endl;

#if defined(PAUSE_AT_END)
    std::cout << std::endl << "Press return to quit..." <<std::endl;
    std::cin.get();
#endif

    std::cout << "Test complete" << std::endl;
    return 0;
}
