/***************************************************************************
FileName: msgcsrank.h
Author: fyh
Description: 排行榜 客户端-服务器 相关协议 
Version: 1.0
History: 
<author>    <time>					<version >    <desc>
fyh		   2011/09/06/ 17:48:05     1.0           创建
**************************************************************************/

#ifndef __MSG_CS_RANK_HPP__
#define __MSG_CS_RANK_HPP__

#include "servercommon/userprotocal/msgheader.h"
#include "servercommon/serverdef.h"
#include "servercommon/struct/global/publicsaleparam.hpp"
#include "servercommon/rankdef.hpp"

#pragma pack(push) 
#pragma pack(4)

namespace Protocol
{
	class CSGetPersonRankList
	{
	public:
		CSGetPersonRankList();

		MessageHeader header;

		int rank_type;    
	};

	class CSGetPersonRankTopUser
	{
	public:
		CSGetPersonRankTopUser();

		MessageHeader header;

		int rank_type;
	};

	class CSGetWorldLevel
	{
	public:
		CSGetWorldLevel();

		MessageHeader header;
	};

	class CSGetGuildRankList
	{
	public:
		CSGetGuildRankList();

		MessageHeader header;

		int rank_type;
	};

	class CSGetTeamRankList
	{
	public:
		CSGetTeamRankList();

		MessageHeader header;

		int rank_type;    
	};

	class CSGetCoupleRankList		// 10054
	{
	public:
		CSGetCoupleRankList();
		MessageHeader header;

		int rank_type;
	};
}

#pragma pack(pop)

#endif // __MSG_CS_RANK_HPP__


