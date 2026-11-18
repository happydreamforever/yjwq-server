#include "servercommon/configbase.h"
#include "servercommon/struct/itemlistparam.h"
#include <string>
#include <vector>

class TiXmlElement;

struct CirculationChongzhiOtherCfg
{
	CirculationChongzhiOtherCfg() : need_chongzhi(0)
	{}

	int need_chongzhi;
};
struct CirculationChongzhiRewardCfg
{
	CirculationChongzhiRewardCfg() : level(0)
	{}

	int level;

	ItemConfigData reward_item;
};

class CirculationChongzhiConfig : public ConfigBase
{
public:
	CirculationChongzhiConfig();
	~CirculationChongzhiConfig();

	bool Init(const std::string &configname, std::string *err);

	const CirculationChongzhiOtherCfg & GetOtherCfg() { return m_other_cfg; }
	const ItemConfigData * GetRewardItem(int level);

private:
	int InitOtherConfig(TiXmlElement *RootElement);
	int InitRewardConfig(TiXmlElement *RootElement);

	CirculationChongzhiOtherCfg m_other_cfg;

	std::vector<CirculationChongzhiRewardCfg> m_reward_cfg_vec;
};
