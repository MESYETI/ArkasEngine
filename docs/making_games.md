# Making Games
This document provides some knowledge for making games with Arkas Engine that can't easily be
found in source code

## Compile time options
- `AE_NO_BASIC_PLAYER_ENT`
	- Removes the basic player entity built into the engine, requiring that the game creates its
	  own
	- The game must provide a function for creating a player entity, which is stored in
	  `server.createPlayerEntity`. See `server.h`
- `AE_NO_BASIC_GAME_SCENE`
	- By default, the engine will create a basic game scene when the map has finished sending
	- To disable this behaviour, compile Arkas Engine with the macro above. Make sure the game
	  creates an event handler for `AE_EVENT_CLIENT_MAP_LOADED`
