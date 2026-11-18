#ifndef __MSG_TALENT_HPP__
#define __MSG_TALENT_HPP__

#include "gamedef.h"
#include "servercommon/userprotocal/msgheader.h"
#include "servercommon/talentdef.hpp"
#include "servercommon/greatesoldierdef.hpp"

#pragma pack(push) 
#pragma pack(4)

namespace Protocol
{
	/*
	请求所有天赋
	*/
	enum TALENT_OPERATE_TYPE
	{
		TALENT_OPERATE_TYPE_INFO = 0,
		TALENT_OPERATE_TYPE_CHOUJIANG_INFO,
		TALENT_OPERATE_TYPE_CHOUJIANG_REFRESH,			// param1:0刷新一次/1刷新全部
		TALENT_OPERATE_TYPE_AWAKE,						// param1:抽奖格子索引
		TALENT_OPERATE_TYPE_PUTON,						// param1:天赋类型, param2:天赋格子序号, param3:背包格子索引
		TALENT_OPERATE_TYPE_PUTOFF,						// param1:天赋类型, param2:天赋格子序号
		TALENT_OPERATE_TYPE_SKILL_UPGRADE_LEVEL,		// param1:天赋类型, param2:天赋格子序号
		TALENT_OPERATE_TYPE_SAVE_ATTENTION_SKILL,		// param1:技能ID 关注技能
		TALENT_OPERATE_TYPE_CANCEL_ATTENTION_SKILL,		// param1:技能ID 取消关注技能
	};

	class CSTalentOperaReqAll
	{
	public:
		CSTalentOperaReqAll();
		MessageHeader header;			// 
		int operate_type;
		int param1;
		int param2;
		int param3;
	};

	/*
	所有天赋
	*/
	class SCTalentAllInfo
	{
	public:
		SCTalentAllInfo();
		MessageHeader header;			// 

		int count;
		SCTalentSingle talent_array[GREATE_SOLDIER_MAX_COUNT];
	};

	/*
	单个天赋格更新
	*/
	class SCTalentUpdateSingleGrid
	{
	public:
		SCTalentUpdateSingleGrid();
		MessageHeader header;			// 

		short talent_type;				//天赋类型		0~6
		short talent_index;				//天赋格子序号	0~12
		SCTalentGrid single_info;
	};

	/*
	抽奖页所有数据
	*/
	class SCTalentChoujiangPage
	{
	public:
		SCTalentChoujiangPage();
		MessageHeader header;			// 

		int free_chou_count;
		short cur_count;					//当前抽奖次数
		ItemID choujiang_grid_skill_array[TALENT_CHOUJIANG_GRID_MAX_NUM];
	};

	/*
	保存的关注技能ID   
	*/
	class SCTalentAttentionSkillID
	{
	public:
		SCTalentAttentionSkillID();
		MessageHeader header;			// 

		int count;
		short save_skill_id[TALENT_ATTENTION_SKILL_MAX_SAVE_NUM];					//  TALENT_ATTENTION_SKILL_MAX_SAVE_NUM = 8
	};

}

#pragma pack(pop)

#endif //__MSG_TALENT_HPP__


