#ifndef __ROLE_QUERY_PARAM_HPP__
#define __ROLE_QUERY_PARAM_HPP__

#include "common/tlvprotocol.h"
#include "servercommon/mentalitydef.hpp"
#include "servercommon/frienddef.hpp"
#include "servercommon/struct/shizhuangparam.hpp"
#include "servercommon/titledef.hpp"	
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/struct/mountparam.hpp"
#include "servercommon/stonedef.hpp"
#include "servercommon/commondata.hpp"
#include "servercommon/wingdef.hpp"
#include "servercommon/halodef.hpp"
#include "servercommon/shengongdef.hpp"
#include "servercommon/shenyidef.hpp"
#include "servercommon/footprintdef.hpp"
#include "servercommon/cloakdef.hpp"
#include "servercommon/struct/roleinitparam.h"
#include "servercommon/qingyuandef.hpp"
#include "servercommon/petdef.hpp"
#include "servercommon/xiannvshouhudef.hpp"
#include "servercommon/jinglingfazhendef.hpp"
#include "servercommon/jinglingguanghuandef.hpp"
#include "servercommon/struct/fightmountparam.hpp"
#include "servercommon/struct/xiannvparam.hpp"
#include "servercommon/jinglingdef.hpp"
#include "servercommon/liemingdef.hpp"
#include "servercommon/shenzhuangdef.hpp"
#include "servercommon/struct/yaoshiparam.hpp"
#include "servercommon/struct/toushiparam.hpp"
#include "servercommon/struct/qilinbiparam.hpp"
#include "servercommon/struct/maskparam.hpp"
#include "servercommon/struct/lingzhuparam.hpp"
#include "servercommon/struct/xianbaoparam.hpp"
#include "servercommon/tianshenhutidef.hpp"
#include "servercommon/struct/lingchongparam.hpp"
#include "servercommon/struct/linggongparam.hpp"
#include "servercommon/struct/lingqiparam.hpp"

class RoleQueryParam
{
public:
	bool Serialize(TLVSerializer &outstream) const;
	bool Unserialize(TLVUnserializer &instream);

	int				role_id;								// ID
	GameName		role_name;								// 名字
	char			sex;									// 性别
	char			camp;									// 所属阵营
	char			prof;									// 职业
	char			vip_level;
	short			level;
	GuildID			guild_id;
	long long		avatar_timestamp;

	TitleParam title_param;
	CommonDataParam common_data_param;
	WingParam wing_param;
	RoleInitParam role_init_param;

	QingyuanParam qingyuan_param;
	ShizhuangParam shizhuang_param;

	MountParam mount_param;
	StoneParam stone_param;

	PetParam pet_param;
	EquipmentGridParam equipment_param;

	HaloParam halo_param;
	ShengongParam shengong_param;
	ShenyiParam shenyi_param;
	XiannvShouhuParam xiannv_shouhu_param;
	JinglingFazhenParam jingling_fazhen_param;
	JinglingGuanghuanParam jingling_guanghuan_param;

	FightMountParam fight_mount_param;

	XiannvParam xiannv_param;
	JingLingParam jingling_param;
	LieMingParam lieming_param;

	FootprintParam footprint_param;
	CloakParam cloak_param;
	ShenZhuangParam shenzhuang_param;

	YaoShiParam	yaoshi_param;
	TouShiParam	toushi_param;
	QiLinBiParam qilinbi_param;

	MaskParam mask_param;
	XianBaoParam xianbao_param;
	LingZhuParam lingzhu_param;

	TianshenhutiParam tianshenhuti_param;

	LingChongParam lingchong_param;
	LingGongParam linggong_param;
	LingQiParam lingqi_param;
};

#endif // __ROLE_QUERY_PARAM_HPP__