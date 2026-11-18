#include "npcconfig.h"
#include "servercommon/configcommon.h"
#include "npc/npc.h"
#include "task/taskpool.h"
#include "other/daycounter/daycounter.hpp"

bool ConfigSceneNpc::Load(const std::string &configname, std::string &err)
{
	TiXmlDocument m_document;
	char errinfo[1024];

	if (configname == "" || !m_document.LoadFile(configname) )
	{
		sprintf(errinfo,"Load npc config [%s] Error.%s", configname.c_str(),m_document.ErrorDesc());
		err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = m_document.RootElement( );

	if (0 == RootElement)
	{
		sprintf(errinfo,"Load npc config [%s] Error.cannot find root node.", configname.c_str());
		err = errinfo;
		return false;
	}

	int tmpnpcid;
	if (!GetSubNodeValue(RootElement, "id", tmpnpcid ))
	{
		err = configname + ": xml node error in node [npc->id] ";
		return false;
	}
	if (tmpnpcid!=id)
	{
		sprintf(errinfo,"npc id are not same in [%s] and scene config xml.", configname.c_str());
		err = errinfo;
		return false;
	}

	if (!GetSubNodeValue(RootElement, "default_dialog_id", default_dialog_id))
	{
		err = configname + ": xml node error in node [npc->default_dialog_id] ";
		return false;
	}

	if (NPC::MAX_FUNCTION_NUM < (int)functions.size())
	{
		err = configname + ": config error, too many npc functions.";
		return false;
	}

	return true;
}

