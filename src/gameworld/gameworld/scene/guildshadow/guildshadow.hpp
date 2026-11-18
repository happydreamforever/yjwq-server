#ifndef __GUILD_SHADOW_HPP__
#define __GUILD_SHADOW_HPP__

#include "servercommon/internalprotocal/gglobalprotocal.h"

class GuildShadow
{
public:
	static GuildShadow & Instance();

	void GetGuildName(GuildID guild_id, GuildName guild_name);
	int GetGuildLevel(GuildID guild_id);

	int GetGuildMemberCount(GuildID guild_id);
	int GetGuildCamp(GuildID guild_id);

private:
	GuildShadow();
	~GuildShadow();
};

#endif // __GUILD_SHADOW_HPP__

