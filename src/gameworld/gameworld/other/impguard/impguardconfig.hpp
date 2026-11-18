#ifndef __IMP_GUARD_CONFIG_HPP__
#define __IMP_GUARD_CONFIG_HPP__

#include "servercommon/struct/itemlistparam.h"
#include "servercommon/struct/lingzhuparam.hpp"
#include "servercommon/configbase.h"
#include "item/itembase.h"

#define IMP_GUARD_CFG() LOGIC_CONFIG->GetImpGuardConfig()

class TiXmlElement;

static const int IMP_GUARD_MAX_IMP_TYPE = 2;

// 小天使小恶魔 其他配置
struct ImpGuardOtherCfg
{
	ImpGuardOtherCfg() : free_imp_type(-1), free_imp_item_id(0)
	{
	}

	int free_imp_type;
	int free_imp_item_id;
};

// 小天使小恶魔 详细配置
struct ImpConfig
{
	ImpConfig() : imp_type(0), item_id(0), add_per_exp(0), per_mianshang(0), fangyu(0),gongji(0),maxhp(0), is_auto_pick(0), use_day(0),
		gold_price(0), bind_gold_price(0), appe_image_id(0), is_bind_gold(0)
	{
	}

	int imp_type;
	ItemID item_id;
	int add_per_exp;	// 基础经验加成
	int per_mianshang;
	int fangyu;
	int gongji;
	int maxhp;
	int is_auto_pick;	// 自动拾取
	int use_day;		// 使用天数
	int gold_price;		// 元宝价格
	int bind_gold_price;// 绑元价格
	int appe_image_id;	// 形象id
	int is_bind_gold;	// 是否绑元续费
};

class ImpGuardConfig : public ConfigBase
{
public:
	ImpGuardConfig();
	~ImpGuardConfig();

	bool Init(const std::string &configname, std::string *err);

	ImpGuardOtherCfg *GetOtherCfg() { return &m_other_cfg; }
	const ImpConfig *GetImpCfgByImpType(int imp_type) const;
	const ImpConfig *GetImpCfgByItemId(ItemID item_id) const;

	bool IsImpGuardId(ItemID item_id)
	{
		for (int i = 1; i <= IMP_GUARD_MAX_IMP_TYPE; i++)
		{
			if (m_imp_cfg_list[i].item_id == item_id)
			{
				return true;
			}
		}
		return false;
	}

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitImpCfg(TiXmlElement *RootElement);

	ImpGuardOtherCfg m_other_cfg;
	ImpConfig m_imp_cfg_list[IMP_GUARD_MAX_IMP_TYPE + 1];
};
#endif