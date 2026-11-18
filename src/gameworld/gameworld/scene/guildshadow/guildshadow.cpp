#include "guildshadow.hpp"
#include "scene/guildkeyregister/guildkeyregister.hpp"
#include "global/guild/guild.hpp"
#include "global/guild/guildmanager.hpp"

GuildShadow & GuildShadow::Instance()
{
	static GuildShadow gs;
	return gs;
}

GuildShadow::GuildShadow()
{

}

GuildShadow::~GuildShadow()
{

}

void GuildShadow::GetGuildName(GuildID guild_id, GuildName guild_name)
{
	if (INVALID_GUILD_ID == guild_id) return;

	Guild *guild = GuildManager::Instance().GetGuild(guild_id);
	if (NULL != guild)
	{
		guild->GetGuildName(guild_name);
	}
}

int GuildShadow::GetGuildLevel(GuildID guild_id)
{
	if (INVALID_GUILD_ID == guild_id) return 0;

	Guild *guild = GuildManager::Instance().GetGuild(guild_id);
	if (NULL != guild)
	{
		return guild->GetGuildLevel();
	}

	return 0;
}

int GuildShadow::GetGuildMemberCount(GuildID guild_id)
{
	if (INVALID_GUILD_ID == guild_id) return 0;

	Guild *guild = GuildManager::Instance().GetGuild(guild_id);
	if (NULL != guild)
	{
		return guild->GetGuildMemberManager().GetMemberCount();
	}

	return 0;
}

int GuildShadow::GetGuildCamp(GuildID guild_id)
{
	if (INVALID_GUILD_ID == guild_id) return CAMP_TYPE_INVALID;

	Guild *guild = GuildManager::Instance().GetGuild(guild_id);
	if (NULL != guild)
	{
		return guild->GetCamp();
	}

	return CAMP_TYPE_INVALID;
}

