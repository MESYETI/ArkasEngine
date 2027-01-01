#include <stdio.h>
#include "map.h"
#include "util.h"
#include "mem.h"
#include "engine.h"
#include "entity.h"
#include "camera.h"
#include "stream.h"
#include "skybox.h"
#include "player.h"
#include "backend.h"

#include "entity.h"

Map map = {
	false,
	NULL,
	NULL, 0, // points
	NULL, 0, // walls
	NULL, 0, // sectors
	{0x66, 0x66, 0xFF, 0xFF}, // fog colour
	100.0f, // fog distance
};

// static Resource* texture; // temp

void Map_Init(void) {
	Map_Free();

	map.active      = false;
	map.name        = NULL;
	map.points      = NULL;
	map.pointsLen   = 0;
	map.walls       = NULL;
	map.wallsLen    = 0;
	map.sectors     = NULL;
	map.sectorsLen  = 0;
	map.fogColour   = (Colour) {0x66, 0x66, 0xFF, 0xFF};
	map.fogDistance = 100.0f;
}

void Map_Free(void) {
	map.active = false;

	if (map.name) {
		free(map.name);
		map.name = NULL;
	}

	for (size_t i = 0; i < map.sectorsLen; ++ i) {
		if (map.sectors[i].floorTexture) {
			Resources_FreeRes(map.sectors[i].floorTexture);
		}
		if (map.sectors[i].ceilingTexture) {
			Resources_FreeRes(map.sectors[i].ceilingTexture);
		}
	}

	for (size_t i = 0; i < map.wallsLen; ++ i) {
		if (map.walls[i].texture) {
			Resources_FreeRes(map.walls[i].texture);
		}
	}

	if (map.points != NULL) {
		free(map.points);
		map.points = NULL;
	}
	if (map.walls != NULL) {
		free(map.walls);
		map.walls = NULL;
	}
	if (map.sectors != NULL) {
		free(map.sectors);
		map.sectors = NULL;
	}

	map.pointsLen  = 0;
	map.wallsLen   = 0;
	map.sectorsLen = 0;

	if (!engine.server) {
		Backend_OnMapFree();
	}
}

void Map_LoadTest(void) {
	Map_Init();

	map.active    = true;
	map.name      = NewString("ae_test");
	map.points    = SafeMalloc(12 * sizeof(MapPoint));
	map.pointsLen = 12;

	// sector 0
	map.points[0] = (MapPoint) {{-7,  4}};
	map.points[1] = (MapPoint) {{-2,  4}};
	map.points[2] = (MapPoint) {{ 2,  4}};
	map.points[3] = (MapPoint) {{ 7,  4}};
	map.points[4] = (MapPoint) {{ 7, -6}};
	map.points[5] = (MapPoint) {{-7, -6}};

	// sector 1
	map.points[6]  = (MapPoint) {{-5,  9}};
	map.points[7]  = (MapPoint) {{ 6,  9}};
	map.points[8]  = (MapPoint) {{ 6,  4}};
	map.points[9]  = (MapPoint) {{ 2,  4}};
	map.points[10] = (MapPoint) {{-2,  4}};
	map.points[11] = (MapPoint) {{-5,  4}};

	// testing relative stuff
	for (size_t i = 6; i < 12; ++ i) {
		map.points[i].pos.y -= 4;
	}

	map.walls     = SafeMalloc(12 * sizeof(Wall));
	map.wallsLen  = 12;
	map.walls[0]  = (Wall) {false, false, 0, NULL, {0.0, 0.0}};
	map.walls[1]  = (Wall) {false, true,  1, NULL, {0.0, 4.0}};
	map.walls[2]  = (Wall) {false, false, 0, NULL, {0.0, 0.0}};
	map.walls[3]  = (Wall) {false, false, 0, NULL, {0.0, 0.0}};
	map.walls[4]  = (Wall) {false, false, 0, NULL, {0.0, 0.0}};
	map.walls[5]  = (Wall) {false, false, 0, NULL, {0.0, 0.0}};
	map.walls[6]  = (Wall) {false, false, 0, NULL, {0.0, 0.0}};
	map.walls[7]  = (Wall) {false, false, 0, NULL, {0.0, 0.0}};
	map.walls[8]  = (Wall) {false, false, 0, NULL, {0.0, 0.0}};
	map.walls[9]  = (Wall) {false, true,  0, NULL, {0.0, -4.0}};
	map.walls[10] = (Wall) {false, false, 0, NULL, {0.0, 0.0}};
	map.walls[11] = (Wall) {false, false, 0, NULL, {0.0, 0.0}};

	for (size_t i = 0; i < map.wallsLen; ++ i) {
		map.walls[i].texture = Resources_GetRes(
			"base:3p_textures/rock1.png", RESOURCE_IS_WORLD_TEX
		);

		if (!map.walls[i].texture) {
			map.walls[i].texture = Resources_GetRes(
				"builtin:no_texture.png", RESOURCE_IS_WORLD_TEX
			);
		}
	}

	map.sectors    = SafeMalloc(2 * sizeof(Sector));
	map.sectorsLen = 2;

	map.sectors[0] = (Sector) {
		0, 6, 50, -0.5, (FVec2) {0, 0}, (FVec2) {0, 0}, false, false, NULL, NULL,
		SECTOR_NO_ENTITIES
	};
	map.sectors[1] = (Sector) {
		6, 6, 10, -0.3, (FVec2) {0, 0}, (FVec2) {0, 0}, false, false, NULL, NULL,
		SECTOR_NO_ENTITIES
	};

	for (size_t i = 0; i < map.sectorsLen; ++ i) {
		map.sectors[i].floorTexture =
			Resources_GetRes("base:3p_textures/grass3.png", RESOURCE_IS_WORLD_TEX);
		map.sectors[i].ceilingTexture =
			Resources_GetRes("base:3p_textures/rock2.png", RESOURCE_IS_WORLD_TEX);

		if (!map.sectors[i].floorTexture) {
			map.sectors[i].floorTexture = Resources_GetRes(
				"builtin:no_texture.png", RESOURCE_IS_WORLD_TEX
			);
		}
		if (!map.sectors[i].ceilingTexture) {
			map.sectors[i].ceilingTexture = Resources_GetRes(
				"builtin:no_texture.png", RESOURCE_IS_WORLD_TEX
			);
		}
	}

	Entity* playerEnt = Player_GetEntity();

	camera.sector = &map.sectors[0];

	if (playerEnt) {
		playerEnt->sector = &map.sectors[0];
	}

	Skybox_Load("base:skyboxes/04");
	Backend_OnMapLoad();
}

void Map_LoadTest2(void) {
	Map_Init();

	map.active    = true;
	map.name      = NewString("ae_test2");
	map.points    = SafeMalloc(4 * sizeof(MapPoint));
	map.pointsLen = 4;

	map.points[0] = (MapPoint) {{-1000, -1000}};
	map.points[1] = (MapPoint) {{-1000,  1000}};
	map.points[2] = (MapPoint) {{ 1000,  1000}};
	map.points[3] = (MapPoint) {{ 1000, -1000}};

	map.walls    = SafeMalloc(4 * sizeof(Wall));
	map.wallsLen = 4;
	map.walls[0] = (Wall) {true, false, 0, NULL, {0.0, 0.0}};
	map.walls[1] = (Wall) {true, false, 0, NULL, {0.0, 0.0}};
	map.walls[2] = (Wall) {true, false, 0, NULL, {0.0, 0.0}};
	map.walls[3] = (Wall) {true, false, 0, NULL, {0.0, 0.0}};

	map.sectors    = SafeMalloc(sizeof(Sector));
	map.sectorsLen = 1;
	map.sectors[0] = (Sector) {
		0, 4, 50.0, -0.5, (FVec2) {0, 0}, (FVec2) {0, 0}, false, true,
		Resources_GetRes("base:3p_textures/grass1.png", RESOURCE_IS_WORLD_TEX), NULL,
		SECTOR_NO_ENTITIES
	};

	Entity* playerEnt = Player_GetEntity();

	camera.sector     = &map.sectors[0];

	if (playerEnt) {
		playerEnt->sector = &map.sectors[0];
	}

	Skybox_Load("base:skyboxes/14");
	Backend_OnMapLoad();
}

bool Map_LoadFile(Stream* file, const char* path, bool loadResources) {
	Map_Init();

	const char* baseName = strrchr(path, '/');
	if (baseName == NULL) {
		map.name = NewString(path);
	}
	else {
		map.name = NewString(baseName + 1);
	}

	char* ext = strrchr(map.name, '.');
	if (ext != NULL) {
		*ext = 0;
		map.name = SafeRealloc(map.name, strlen(map.name) + 1);
	}

	Log("Loading '%s'", map.name);

	map.pointsLen  = Stream_Read32(file);
	map.wallsLen   = Stream_Read32(file);
	map.sectorsLen = Stream_Read32(file);

	Log("points:  %d (limit = 16384)", map.pointsLen);
	Log("walls:   %d (limit = 16384)", map.wallsLen);
	Log("sectors: %d (limit = 2048)", map.sectorsLen);

	if (
		(map.pointsLen > 16384) || (map.wallsLen > 16384) || (map.sectorsLen > 2048)
	) {
		Log("Map is too big");
		Log("points:  %d (limit = 16384)", map.pointsLen);
		Log("walls:   %d (limit = 16384)", map.wallsLen);
		Log("sectors: %d (limit = 2048)", map.sectorsLen);
		Map_Free();
		return false;
	}

	map.points  = SafeMalloc(map.pointsLen  * sizeof(MapPoint));
	map.walls   = SafeMalloc(map.wallsLen   * sizeof(Wall));
	map.sectors = SafeMalloc(map.sectorsLen * sizeof(Sector));

	size_t stringsLen  = Stream_Read32(file);
	char** stringTable = SafeMalloc((stringsLen + 1) * sizeof(char*));

	stringTable[stringsLen] = NULL;

	// read strings
	for (size_t i = 0; i < stringsLen; ++ i) {
		stringTable[i] = Stream_ReadString(file);
	}

	// read points
	for (size_t i = 0; i < map.pointsLen; ++ i) {
		map.points[i].pos.x = Stream_ReadFloat(file);
		map.points[i].pos.y = Stream_ReadFloat(file);
	}

	// read walls
	for (size_t i = 0; i < map.wallsLen; ++ i) {
		map.walls[i].blank        = false;
		map.walls[i].isPortal     = Stream_Read8(file) != 0;

		size_t texture = Stream_Read32(file);
		if (texture >= stringsLen) {
			Error("Out of bounds string table offset");
		}

		if (map.walls[i].isPortal) {
			map.walls[i].portalSector = Stream_Read32(file);

			if (map.walls[i].portalSector >= map.sectorsLen) {
				Error("Out of bounds wall portal offset");
			}

			map.walls[i].portalOff.x = Stream_ReadFloat(file);
			map.walls[i].portalOff.y = Stream_ReadFloat(file);
		}

		if (loadResources) {
			map.walls[i].texture = Resources_GetRes(stringTable[texture], RESOURCE_IS_WORLD_TEX);

			if (!map.walls[i].texture) {
				map.walls[i].texture = Resources_GetRes(
					"builtin:no_texture.png", RESOURCE_IS_WORLD_TEX
				);
			}
		}
	}

	// read sectors
	for (size_t i = 0; i < map.sectorsLen; ++ i) {
		map.sectors[i].start   = Stream_Read32(file);
		map.sectors[i].length  = Stream_Read32(file);
		map.sectors[i].ceiling = Stream_ReadFloat(file);
		map.sectors[i].floor   = Stream_ReadFloat(file);
		// map.sectors[i].texture = texture;

		map.sectors[i].floorTexOff   = (FVec2) {0.0, 0.0};
		map.sectors[i].ceilingTexOff = (FVec2) {0.0, 0.0};
		map.sectors[i].floorBlank    = false;
		map.sectors[i].ceilingBlank  = false;
		map.sectors[i].entityLink    = SECTOR_NO_ENTITIES;

		uint32_t floorTexture = Stream_Read32(file);
		uint32_t ceilTexture  = Stream_Read32(file);

		if ((floorTexture >= stringsLen) || (ceilTexture >= stringsLen)) {
			Error("Out of bounds string table offset");
		}

		if (!loadResources) {
			continue;
		}

		map.sectors[i].floorTexture = Resources_GetRes(
			stringTable[floorTexture], RESOURCE_IS_WORLD_TEX
		);
		map.sectors[i].ceilingTexture = Resources_GetRes(
			stringTable[ceilTexture], RESOURCE_IS_WORLD_TEX
		);

		if (!map.sectors[i].floorTexture) {
			map.sectors[i].floorTexture = Resources_GetRes(
				"builtin:no_texture.png", RESOURCE_IS_WORLD_TEX
			);
		}
		if (!map.sectors[i].ceilingTexture) {
			map.sectors[i].ceilingTexture = Resources_GetRes(
				"builtin:no_texture.png", RESOURCE_IS_WORLD_TEX
			);
		}
	}

	Log("Loaded map");

	Entity* playerEnt = Player_GetEntity();

	camera.sector = &map.sectors[0];
	map.active    = true;

	if (playerEnt) {
		playerEnt->sector = &map.sectors[0];
	}

	FreeStrArray(stringTable);
	return true;
}

bool Map_SaveFile(Stream* file) {
	char** stringTable = SafeMalloc(sizeof(char*));
	*stringTable       = NULL;

	for (size_t i = 0; i < map.wallsLen; ++ i) {
		if (!StrArrayContains(stringTable, map.walls[i].texture->name)) {
			stringTable = AppendStrArray(stringTable, map.walls[i].texture->name);
		}
	}

	for (size_t i = 0; i < map.sectorsLen; ++ i) {
		Sector* sector = &map.sectors[i];

		if (!StrArrayContains(stringTable, sector->floorTexture->name)) {
			stringTable = AppendStrArray(stringTable, sector->floorTexture->name);
		}
		if (!StrArrayContains(stringTable, sector->ceilingTexture->name)) {
			stringTable = AppendStrArray(stringTable, sector->ceilingTexture->name);
		}
	}

	Stream_Write32(file, (uint32_t) map.pointsLen);
	Stream_Write32(file, (uint32_t) map.wallsLen);
	Stream_Write32(file, (uint32_t) map.sectorsLen);
	Stream_Write32(file, StrArrayLength(stringTable));

	// write strings
	for (size_t i = 0; stringTable[i]; ++ i) {
		Stream_WriteString(file, stringTable[i]);
	}

	// write points
	for (size_t i = 0; i < map.pointsLen; ++ i) {
		Stream_WriteFloat(file, map.points[i].pos.x);
		Stream_WriteFloat(file, map.points[i].pos.y);
	}

	// write walls
	for (size_t i = 0; i < map.wallsLen; ++ i) {
		Stream_Write8(file, map.walls[i].isPortal? 1 : 0);
		Stream_Write32(
			file, (uint32_t) StrArrayFind(stringTable, map.walls[i].texture->name)
		);

		if (map.walls[i].isPortal) {
			Stream_Write32(file, map.walls[i].portalSector);
			Stream_WriteFloat(file, map.walls[i].portalOff.x);
			Stream_WriteFloat(file, map.walls[i].portalOff.y);
		}
	}

	// write sectors
	for (size_t i = 0; i < map.sectorsLen; ++ i) {
		Stream_Write32(file, map.sectors[i].start);
		Stream_Write32(file, map.sectors[i].length);
		Stream_WriteFloat(file, map.sectors[i].ceiling);
		Stream_WriteFloat(file, map.sectors[i].floor);
		Stream_Write32(
			file,
			(uint32_t) StrArrayFind(stringTable, map.sectors[i].floorTexture->name)
		);
		Stream_Write32(
			file,
			(uint32_t) StrArrayFind(stringTable, map.sectors[i].ceilingTexture->name)
		);
	}

	FreeStrArray(stringTable);

	Stream_Close(file);

	Log("Saved map '%s'", map.name);

	return true;
}

void Map_AddEntity(size_t entityIdx) {
	Entity* entity = Entities_Get(entityIdx);
	Sector* sector = entity->sector;

	size_t  sectEntIdx = sector->entityLink;
	Entity* sectEnt    = Entities_Get(sectEntIdx);

	if (sectEnt) {
		entity->nextSect  = sectEntIdx;
		sectEnt->prevSect = entityIdx;
	}

	sector->entityLink = entityIdx;
}

void Map_DetachEntity(size_t entityIdx) {
	Entity* entity = Entities_Get(entityIdx);
	Sector* sector = entity->sector;
	Entity* prev   = Entities_Get(entity->prevSect);
	Entity* next   = Entities_Get(entity->nextSect);

	if (prev) {
		prev->nextSect = entity->nextSect;
	}
	if (next) {
		next->prevSect = entity->prevSect;
	}

	if (sector->entityLink == entityIdx) {
		if (prev) {
			sector->entityLink = entity->prevSect;
		}
		else if (next) {
			sector->entityLink = entity->nextSect;
		}
		else {
			sector->entityLink = SECTOR_NO_ENTITIES;
		}
	}
}

void Map_DeleteEntity(size_t entityIdx) {
	Map_DetachEntity(entityIdx);
	Entities_FreeEntity(entityIdx);
}
