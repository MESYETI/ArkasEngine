#ifndef AE_PROTOCOL_H
#define AE_PROTOCOL_H

enum {
	ENT_FLAG_X      = 1,
	ENT_FLAG_Y      = 2,
	ENT_FLAG_Z      = 4,
	ENT_FLAG_YAW    = 8,
	ENT_FLAG_PITCH  = 16,
	ENT_FLAG_SECTOR = 32
};

enum {
	PROTO_C2S_IDENT         = 0x00,
	PROTO_C2S_CHAT          = 0x02,
	PROTO_C2S_PING          = 0x03
};

enum {
	PROTO_C2S_UNREL_IDENT   = 0x00,
	PROTO_C2S_UNREL_ENT_POS = 0xFF00
};

enum {
	PROTO_S2C_IDENT           = 0x00,
	PROTO_S2C_SEND_FILE       = 0x01,
	PROTO_S2C_CHAT            = 0x02,
	PROTO_S2C_PING            = 0x03,
	PROTO_S2C_KICK            = 0x04,
	PROTO_S2C_NEW_ENT         = 0x05,
	PROTO_S2C_UPDATE_ENT_COMP = 0x06,
	PROTO_S2C_UPDATE_ENT_POS  = 0x07,
	PROTO_S2C_UPDATE_ENT_VEL  = 0x08,
	PROTO_S2C_GAME_PACKET     = 0xFF
};

enum {
	PROTO_S2C_UNREL_ENT_POS = 0xFF00
};

#endif
