#include "keyconfig.h"
#include "servercommon/configcommon.h"

namespace globalconfig
{
	KeyConfig::KeyConfig()
		: zone_matrix_x(0), zone_matrix_y(0), role_aoi_x(0), role_aoi_y(0),
		role_aoi_leave_more_then_enter(0), role_aoi_sensitive_distance(0), pet_aoi_sensitive_distance(0), role_save_time(60)
	{
	}

	bool KeyConfig::Init(const std::string& configname, std::string* err)
	{
		char errinfo[1024] = { 0 };
		int iRet = 0;

		TiXmlDocument m_document;

		if ( configname == "" || !m_document.LoadFile(configname) )
		{
			*err = configname + " Load fail: " +m_document.ErrorDesc();
			return false;
		}

		TiXmlElement *RootElement = m_document.RootElement( );
		std::string configpath;

		if (!RootElement)
		{
			*err = configname + ": xml node error in root";
			return false;
		}

		{
			// ÇøÓòÅäÖÃ
			TiXmlElement *zone_element = RootElement->FirstChildElement("zone_cfg");
			if (NULL == zone_element)
			{
				*err = configname + ": no [zone_cfg].";
				return false;
			}

			iRet = this->InitZoneCfg(zone_element);
			if (iRet)
			{
				sprintf(errinfo, "%s: InitZoneCfg failed %d", configname.c_str(), iRet);
				*err = errinfo;
				return false;
			}
		}

		return true;
	}

	const unsigned int KeyConfig::GetZoneMatrixX() const
	{
		return zone_matrix_x;
	}
	const unsigned int KeyConfig::GetZoneMatrixY() const
	{
		return zone_matrix_y;
	}

	const unsigned int KeyConfig::GetRoleAoiX() const
	{
		return role_aoi_x;
	}
	const unsigned int KeyConfig::GetRoleAoiY() const
	{
		return role_aoi_y;
	}
	const unsigned int KeyConfig::GetRoleAoiLeaveMoreThenEnter() const
	{
		return role_aoi_leave_more_then_enter;
	}

	const unsigned int KeyConfig::GetRoleAoiSensitiveDistance() const
	{
		return role_aoi_sensitive_distance;
	}

	const unsigned int KeyConfig::GetPetAoiSensitiveDistance() const
	{
		return pet_aoi_sensitive_distance;
	}

	const unsigned int KeyConfig::GetRoleSaveTime() const
	{
		return role_save_time;
	}

	int KeyConfig::InitZoneCfg(TiXmlElement *RootElement)
	{
		TiXmlElement *dataElement = RootElement->FirstChildElement("data");
		if (NULL == dataElement)
		{
			return -10000;
		}

		if (!GetSubNodeValue(dataElement, "zone_matrix_x", zone_matrix_x))
		{
			return -1;
		}
		if (!GetSubNodeValue(dataElement, "zone_matrix_y", zone_matrix_y))
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "role_aoi_x", role_aoi_x))
		{
			return -3;
		}
		if (!GetSubNodeValue(dataElement, "role_aoi_y", role_aoi_y))
		{
			return -4;
		}
		if (!GetSubNodeValue(dataElement, "role_aoi_leave_more_then_enter", role_aoi_leave_more_then_enter))
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "role_aoi_sensitive_distance", role_aoi_sensitive_distance))
		{
			return -6;
		}
		if (!GetSubNodeValue(dataElement, "pet_aoi_sensitive_distance", pet_aoi_sensitive_distance))
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "role_save_time", role_save_time))
		{
			return -8;
		}

		return 0;
	}

}
