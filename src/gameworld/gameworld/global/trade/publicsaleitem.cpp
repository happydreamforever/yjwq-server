#include "publicsaleitem.hpp"

PublicSaleItem::PublicSaleItem()
{
	memset(m_seller_name, 0, sizeof(m_seller_name));
}

PublicSaleItem::~PublicSaleItem()
{
}

int PublicSaleItem::GetXianpinQualityCount()
{
	int count = 0;

	if (item_param.item_wrapper.has_param > 0 )
	{
		for (int idx = 0; idx < ItemNamespace::MAX_XIANPIN_NUM; ++idx)
		{
			if (item_param.item_wrapper.param_data.xianpin_type_list[idx] > 0)
			{
				count++;
			}
		}
	}

	return count;
}

